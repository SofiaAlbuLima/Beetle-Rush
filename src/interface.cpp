#include "interface.hpp"

#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <ncurses.h>
#include <unistd.h>

namespace {

int paciencia_inicial(Dificuldade dificuldade) {
    switch (dificuldade) {
        case Dificuldade::FACIL:
            return 25;
        case Dificuldade::MEDIO:
            return 18;
        case Dificuldade::DIFICIL:
            return 12;
    }

    return 18;
}

void bloquear_jogo(Jogo& jogo) {
    while (sem_wait(&jogo.semaforo_jogo) == -1) {
        if (errno == EINTR)
            continue;

        perror("Erro ao bloquear o semaforo");
        std::abort();
    }
}

void liberar_jogo(Jogo& jogo) {
    if (sem_post(&jogo.semaforo_jogo) == -1) {
        perror("Erro ao liberar o semaforo");
        std::abort();
    }
}

void avancar_fila(Jogo& jogo) {
    jogo.veiculo_atual = jogo.proximo_veiculo;
    jogo.proximo_veiculo = criar_veiculo(jogo.proximo_id_veiculo++, paciencia_inicial(jogo.dificuldade));
    jogo.troca_utilizada = false;
}

// Thread 1: reduz a paciencia do veiculo atual e controla a perda de vidas.
void* controlar_paciencia(void* argumento) {
    Jogo* jogo = static_cast<Jogo*>(argumento);

    while (jogo->threads_ativas.load()) {
        sleep(1);

        if (!jogo->threads_ativas.load())
            break;

        bloquear_jogo(*jogo);

        if (!jogo->fim_de_jogo) {
            if (jogo->veiculo_atual.paciencia > 0)
                jogo->veiculo_atual.paciencia--;

            if (jogo->veiculo_atual.paciencia == 0) {
                jogo->vidas--;

                if (jogo->vidas <= 0) {
                    jogo->fim_de_jogo = true;
                    jogo->mensagem = "O veiculo foi embora. Suas vidas acabaram!";
                } else {
                    jogo->mensagem = "O veiculo perdeu a paciencia! Voce perdeu uma vida.";
                    avancar_fila(*jogo);
                }
            }
        }

        liberar_jogo(*jogo);
    }

    return nullptr;
}

// Thread 2: conta o tempo dos veiculos estacionados e libera as vagas.
void* controlar_saida(void* argumento) {
    Jogo* jogo = static_cast<Jogo*>(argumento);

    while (jogo->threads_ativas.load()) {
        sleep(1);

        if (!jogo->threads_ativas.load())
            break;

        bloquear_jogo(*jogo);

        if (!jogo->fim_de_jogo) {
            for (Vaga& vaga : jogo->vagas) {
                if (vaga.ocupada && vaga.tempoRestante > 0) {
                    vaga.tempoRestante--;

                    if (vaga.tempoRestante == 0) {
                        vaga.ocupada = false;
                        vaga.idVeiculo = -1;
                        jogo->pontuacao += 5;
                        jogo->mensagem = "Um New Beetle saiu. A vaga " + std::to_string(vaga.id) + " esta livre!";
                    }
                }
            }
        }

        liberar_jogo(*jogo);
    }

    return nullptr;
}

void desenhar_jogo(const Jogo& jogo, int vaga_selecionada) {
    clear();

    mvprintw(1, 4, "============================== BEETLE RUSH ==============================");
    mvprintw(3, 4, "PONTUACAO: %d       VIDAS: %d", jogo.pontuacao, jogo.vidas);

    mvprintw(5, 4, "VEICULO ATUAL:  New Beetle - %s", nomeTipo(jogo.veiculo_atual.tipo).c_str());
    mvprintw(6, 4, "PACIENCIA: %d segundos", jogo.veiculo_atual.paciencia);
    mvprintw(8, 4, "PROXIMO VEICULO: New Beetle - %s", nomeTipo(jogo.proximo_veiculo.tipo).c_str());

    if (jogo.troca_utilizada)
        mvprintw(9, 4, "Troca: ja utilizada neste turno");
    else
        mvprintw(9, 4, "Troca: pressione T para trocar (disponivel uma vez por turno)");

    mvprintw(12, 4, "----------------------------- ESTACIONAMENTO -----------------------------");

    for (int i = 0; i < static_cast<int>(jogo.vagas.size()); i++) {
        int linha = i / 4;
        int coluna = i % 4;
        int pos_y = 14 + linha * 4;
        int pos_x = 4 + coluna * 19;

        if (i == vaga_selecionada)
            mvprintw(pos_y, pos_x, "> VAGA %d: %s", i + 1, nomeTipo(jogo.vagas[i].tipo).c_str());
        else
            mvprintw(pos_y, pos_x, "  VAGA %d: %s", i + 1, nomeTipo(jogo.vagas[i].tipo).c_str());

        if (jogo.vagas[i].ocupada) {
            mvprintw(pos_y + 1, pos_x, "  OCUPADA - %ds", jogo.vagas[i].tempoRestante);
        } else {
            mvprintw(pos_y + 1, pos_x, "  LIVRE");
        }
    }

    mvprintw(22, 4, "Setas: selecionar | ENTER: estacionar | T: trocar");
    mvprintw(23, 4, "%s", jogo.mensagem.c_str());

    refresh();
}

void estacionar_selecionado(Jogo& jogo, int vaga_selecionada) {
    Vaga& vaga = jogo.vagas[vaga_selecionada];

    if (vaga.ocupada) {
        jogo.mensagem = "Essa vaga ja esta ocupada. Escolha outra.";
        return;
    }

    int paciencia_restante = jogo.veiculo_atual.paciencia;

    bool estacionamento_correto = vagaCompativel(vaga, jogo.veiculo_atual);

    if (ocupar_vaga(vaga, jogo.veiculo_atual)) {

        if (estacionamento_correto) {
            int bonus = paciencia_restante;

            jogo.pontuacao += 10 + bonus;

            jogo.mensagem = "Estacionamento correto! +" +
                std::to_string(10 + bonus) + " pontos!";
        }
        else {
            jogo.vidas--;

            jogo.mensagem = "Vaga errada! Voce perdeu uma vida.";

            if (jogo.vidas <= 0) {
                jogo.fim_de_jogo = true;
                jogo.mensagem = "Voce estacionou errado e perdeu todas as vidas!";
                return;
            }
        }

        avancar_fila(jogo);
    }
}


} // namespace

Dificuldade menu_inicial() {
    int opcao = 0;
    int tecla;

    while (true) {
        clear();

        mvprintw(2, 10, "====================");
        mvprintw(3, 10, "    BEETLE RUSH");
        mvprintw(4, 10, "====================");
        mvprintw(7, 10, "Escolha a dificuldade:");

        mvprintw(9, 10, opcao == 0 ? "> FACIL" : "  FACIL");
        mvprintw(10, 10, opcao == 1 ? "> MEDIO" : "  MEDIO");
        mvprintw(11, 10, opcao == 2 ? "> DIFICIL" : "  DIFICIL");

        mvprintw(14, 10, "Use as setas e pressione ENTER.");
        refresh();

        tecla = getch();

        if (tecla == KEY_UP && opcao > 0)
            opcao--;
        else if (tecla == KEY_DOWN && opcao < 2)
            opcao++;
        else if (tecla == '\n' || tecla == KEY_ENTER)
            break;
    }

    return static_cast<Dificuldade>(opcao);
}

void iniciar_jogo(Jogo& jogo) {
    jogo.pontuacao = 0;
    jogo.vidas = 3;
    jogo.vagas = criar_estacionamento(jogo.dificuldade);
    jogo.troca_utilizada = false;
    jogo.fim_de_jogo = false;
    jogo.mensagem = "Estacione os veiculos nas vagas compativeis!";
    jogo.proximo_id_veiculo = 3;
    jogo.threads_iniciadas = false;
    jogo.threads_ativas = false;

    if (sem_init(&jogo.semaforo_jogo, 0, 1) == 0)
        jogo.semaforo_inicializado = true;
    else
        jogo.semaforo_inicializado = false;

    jogo.veiculo_atual = criar_veiculo(1, paciencia_inicial(jogo.dificuldade));
    jogo.proximo_veiculo = criar_veiculo(2, paciencia_inicial(jogo.dificuldade));
}

int iniciar_threads(Jogo& jogo) {
    if (!jogo.semaforo_inicializado)
        return -1;

    jogo.threads_ativas = true;

    if (pthread_create(&jogo.thread_paciencia, nullptr, controlar_paciencia, &jogo) != 0) {
        jogo.threads_ativas = false;
        return -1;
    }

    if (pthread_create(&jogo.thread_saida, nullptr, controlar_saida, &jogo) != 0) {
        jogo.threads_ativas = false;
        pthread_join(jogo.thread_paciencia, nullptr);
        return -1;
    }

    jogo.threads_iniciadas = true;
    return 0;
}

void finalizar_threads(Jogo& jogo) {
    jogo.threads_ativas = false;

    if (jogo.threads_iniciadas) {
        pthread_join(jogo.thread_paciencia, nullptr);
        pthread_join(jogo.thread_saida, nullptr);
        jogo.threads_iniciadas = false;
    }

    if (jogo.semaforo_inicializado) {
        sem_destroy(&jogo.semaforo_jogo);
        jogo.semaforo_inicializado = false;
    }
}

void estacionar_carro(Jogo& jogo) {
    int vaga_selecionada = 0;
    int tecla;

    timeout(100);

    while (true) {
        bloquear_jogo(jogo);
        desenhar_jogo(jogo, vaga_selecionada);
        bool fim_de_jogo = jogo.fim_de_jogo;
        liberar_jogo(jogo);

        if (fim_de_jogo)
            break;

        tecla = getch();

        if (tecla == ERR)
            continue;

        bloquear_jogo(jogo);

        if (tecla == KEY_LEFT && vaga_selecionada % 4 > 0)
            vaga_selecionada--;
        else if (tecla == KEY_RIGHT && vaga_selecionada % 4 < 3)
            vaga_selecionada++;
        else if (tecla == KEY_UP && vaga_selecionada >= 4)
            vaga_selecionada -= 4;
        else if (tecla == KEY_DOWN && vaga_selecionada < 4)
            vaga_selecionada += 4;
        else if (tecla == '\n' || tecla == KEY_ENTER)
            estacionar_selecionado(jogo, vaga_selecionada);
        else if (tecla == 't' || tecla == 'T')
            trocar_veiculo(jogo);

        liberar_jogo(jogo);
    }

    bloquear_jogo(jogo);
    clear();
    mvprintw(8, 10, "========== FIM DE JOGO ==========");
    mvprintw(10, 10, "Pontuacao final: %d", jogo.pontuacao);
    mvprintw(11, 10, "Vidas restantes: %d", jogo.vidas);
    mvprintw(13, 10, "%s", jogo.mensagem.c_str());
    mvprintw(16, 10, "Pressione qualquer tecla para sair.");
    refresh();
    liberar_jogo(jogo);

    timeout(-1);
    getch();
}

void trocar_veiculo(Jogo& jogo) {
    if (jogo.troca_utilizada) {
        jogo.mensagem = "Voce ja utilizou a troca neste turno.";
        return;
    }

    Veiculo auxiliar = jogo.veiculo_atual;
    jogo.veiculo_atual = jogo.proximo_veiculo;
    jogo.proximo_veiculo = auxiliar;
    jogo.troca_utilizada = true;
    jogo.mensagem = "Veiculos trocados! A troca deste turno foi utilizada.";
}

#ifndef INTERFACE_HPP
#define INTERFACE_HPP

#include <atomic>
#include <pthread.h>
#include <semaphore.h>
#include <string>
#include <vector>

#include "estacionamento.hpp"

struct Jogo {
    // Dados Compartilhados
    int pontuacao;
    int vidas;
    Dificuldade dificuldade;
    std::vector<Vaga> vagas;

    Veiculo veiculo_atual;
    Veiculo proximo_veiculo;
    bool troca_utilizada;

    bool fim_de_jogo;
    std::string mensagem;
    int proximo_id_veiculo;

    sem_t semaforo_jogo;
    bool semaforo_inicializado;

    pthread_t thread_paciencia;
    pthread_t thread_saida;
    std::atomic<bool> threads_ativas;
    bool threads_iniciadas;
};

Dificuldade menu_inicial();
void iniciar_jogo(Jogo& jogo);
int iniciar_threads(Jogo& jogo);
void finalizar_threads(Jogo& jogo);
void estacionar_carro(Jogo& jogo);
void trocar_veiculo(Jogo& jogo);

#endif

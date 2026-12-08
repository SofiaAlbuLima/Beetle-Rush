#include <iostream>

#include "estacionamento.hpp"
#include "veiculo.hpp"

const int N_VAGAS = 8;

const TipoVeiculo FACIL[] = {
    TipoVeiculo::COMUM,
    TipoVeiculo::COMUM,
    TipoVeiculo::COMUM,
    TipoVeiculo::COMUM,
    TipoVeiculo::TAXI,
    TipoVeiculo::TAXI,
    TipoVeiculo::ELETRICO,
    TipoVeiculo::PCD
};

const TipoVeiculo MEDIO[] = {
    TipoVeiculo::COMUM,
    TipoVeiculo::COMUM,
    TipoVeiculo::TAXI,
    TipoVeiculo::TAXI,
    TipoVeiculo::ELETRICO,
    TipoVeiculo::ELETRICO,
    TipoVeiculo::PCD,
    TipoVeiculo::PCD
};

const TipoVeiculo DIFICIL[] = {
    TipoVeiculo::COMUM,
    TipoVeiculo::TAXI,
    TipoVeiculo::TAXI,
    TipoVeiculo::ELETRICO,
    TipoVeiculo::ELETRICO,
    TipoVeiculo::ELETRICO,
    TipoVeiculo::PCD,
    TipoVeiculo::PCD
};

std::vector<Vaga> criar_estacionamento(Dificuldade dificuldade) {
    std::vector<Vaga> vagas;

    for (int i = 0; i < N_VAGAS; i++) {
        Vaga nova_vaga;

        switch (dificuldade) {
            case Dificuldade::FACIL:
                nova_vaga = criar_vaga(i + 1, FACIL[i]);
                break;

            case Dificuldade::MEDIO:
                nova_vaga = criar_vaga(i + 1, MEDIO[i]);
                break;

            case Dificuldade::DIFICIL:
                nova_vaga = criar_vaga(i + 1, DIFICIL[i]);
                break;
        }

        vagas.push_back(nova_vaga);
    }

    return vagas;
}

void print_estacionamento(const std::vector<Vaga>& vagas) {
    std::cout << "\n===== BEETLE RUSH =====\n";
    std::cout << "ESTACIONAMENTO\n\n";

    for (const Vaga& vaga : vagas) {
        if (vaga.ocupada)
            std::cout << "[OCUPADA] ";
        else
            std::cout << "[LIVRE]   ";

        std::cout << "Vaga " << vaga.id << ": " << nomeTipo(vaga.tipo) << '\n';
    }

    std::cout << "=======================\n";
}

bool ocupar_vaga(Vaga& vaga, const Veiculo& veiculo) {
    if (vaga.ocupada)
        return false;

    vaga.ocupada = true;
    vaga.idVeiculo = veiculo.id;
    vaga.tempoRestante = veiculo.tempoPermanencia;

    return true;
}

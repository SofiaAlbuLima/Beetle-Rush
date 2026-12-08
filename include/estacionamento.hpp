#ifndef ESTACIONAMENTO_HPP
#define ESTACIONAMENTO_HPP

#include <vector>

#include "vaga.hpp"

enum class Dificuldade {
    FACIL,
    MEDIO,
    DIFICIL
};

std::vector<Vaga> criar_estacionamento(Dificuldade dificuldade);
void print_estacionamento(const std::vector<Vaga>& vagas);
bool ocupar_vaga(Vaga& vaga, const Veiculo& veiculo);

#endif

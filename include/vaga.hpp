#ifndef VAGA_HPP
#define VAGA_HPP

#include "veiculo.hpp"

struct Vaga {
    int id;
    TipoVeiculo tipo;
    bool ocupada;
    int idVeiculo;
    int tempoRestante;
};

Vaga criar_vaga(int id, TipoVeiculo tipo);
bool vagaCompativel(const Vaga& vaga, const Veiculo& veiculo);

#endif

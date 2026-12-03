
#ifndef VAGA_HPP
#define VAGA_HPP

#include "veiculo.hpp"

struct Vaga {
    int id;
    TipoVeiculo tipo;
    bool ocupada;
    int idVeiculo;
};

bool vagaCompativel(const Vaga& vaga, const Veiculo& veiculo);

#endif

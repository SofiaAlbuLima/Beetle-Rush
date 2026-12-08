#include "vaga.hpp"

Vaga criar_vaga(int id, TipoVeiculo tipo) {
    Vaga vaga;

    vaga.id = id;
    vaga.tipo = tipo;
    vaga.ocupada = false;
    vaga.idVeiculo = -1;
    vaga.tempoRestante = 0;

    return vaga;
}

bool vagaCompativel(const Vaga& vaga, const Veiculo& veiculo) {
    if (vaga.ocupada)
        return false;

    if (vaga.tipo != veiculo.tipo)
        return false;

    return true;
}

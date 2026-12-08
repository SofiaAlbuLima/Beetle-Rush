#ifndef VEICULO_HPP
#define VEICULO_HPP

#include <string>

enum class TipoVeiculo {
    COMUM,
    TAXI,
    ELETRICO,
    PCD
};

struct Veiculo {
    int id;
    TipoVeiculo tipo;
    int paciencia;
    int tempoPermanencia;
};

std::string nomeTipo(TipoVeiculo tipo);
Veiculo criar_veiculo(int id, int paciencia);

#endif

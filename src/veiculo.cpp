#include "veiculo.hpp"

#include <random>

std::string nomeTipo(TipoVeiculo tipo) {
    switch (tipo) {
        case TipoVeiculo::COMUM:
            return "COMUM";

        case TipoVeiculo::TAXI:
            return "TAXI";

        case TipoVeiculo::ELETRICO:
            return "ELETRICO";

        case TipoVeiculo::PCD:
            return "PCD";
    }

    return "DESCONHECIDO";
}

Veiculo criar_veiculo(int id, int paciencia) {
    static std::mt19937 gerador(std::random_device{}());
    static std::uniform_int_distribution<int> tipo_aleatorio(0, 3);
    static std::uniform_int_distribution<int> permanencia_aleatoria(8, 15);

    Veiculo veiculo;
    veiculo.id = id;
    veiculo.tipo = static_cast<TipoVeiculo>(tipo_aleatorio(gerador));
    veiculo.paciencia = paciencia;
    veiculo.tempoPermanencia = permanencia_aleatoria(gerador);

    return veiculo;
}

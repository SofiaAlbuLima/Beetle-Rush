
#include "veiculo.hpp"

std::string nomeTipo(TipoVeiculo tipo) {
    switch (tipo) {
        case TipoVeiculo::COMUM:
            return "Comum";

        case TipoVeiculo::TAXI:
            return "Taxi";

        case TipoVeiculo::ELETRICO:
            return "Eletrico";

        case TipoVeiculo::PCD:
            return "PCD";
    }

    return "Desconhecido";
}

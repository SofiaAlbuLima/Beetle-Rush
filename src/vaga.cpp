
#include "vaga.hpp"

bool vagaCompativel(const Vaga& vaga, const Veiculo& veiculo) {

    if (vaga.ocupada) {
        return false;
    }

    if (vaga.tipo != veiculo.tipo) {
        return false;
    }

    return true;
}

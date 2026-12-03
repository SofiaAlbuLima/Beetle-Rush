
#include <iostream>
#include <vector>

#include "veiculo.hpp"
#include "vaga.hpp"

int main() {
    int pontuacao = 0;
    int vidas = 3;

    std::vector<Vaga> vagas = {
        {1, TipoVeiculo::COMUM, false, -1},
        {2, TipoVeiculo::COMUM, false, -1},
        {3, TipoVeiculo::COMUM, false, -1},
        {4, TipoVeiculo::COMUM, false, -1},
        {5, TipoVeiculo::TAXI, false, -1},
        {6, TipoVeiculo::TAXI, false, -1},
        {7, TipoVeiculo::ELETRICO, false, -1},
        {8, TipoVeiculo::PCD, false, -1}
    };

    std::cout << "======== BEETLE RUSH ========\n";
    std::cout << "Pontuacao: " << pontuacao << "\n";
    std::cout << "Vidas: " << vidas << "\n\n";

    for (const Vaga& vaga : vagas) {
        std::cout << "Vaga " << vaga.id
                  << " [" << nomeTipo(vaga.tipo) << "]"
                  << " - ";

        if (vaga.ocupada) {
            std::cout << "OCUPADA\n";
        } else {
            std::cout << "LIVRE\n";
        }
    }

    return 0;
}

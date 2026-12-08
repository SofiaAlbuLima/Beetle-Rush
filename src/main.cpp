#include "interface.hpp"

#include <ncurses.h>

int main() {
    initscr();
    keypad(stdscr, TRUE);
    noecho();
    curs_set(0);

    Jogo jogo;

    jogo.dificuldade = menu_inicial();
    iniciar_jogo(jogo);

    if (iniciar_threads(jogo) != 0) {
        finalizar_threads(jogo);
        endwin();
        return 1;
    }

    estacionar_carro(jogo);
    finalizar_threads(jogo);

    endwin();
    return 0;
}

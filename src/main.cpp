#include "ConsoleView.h"
#include "Game.h"
#include "HumanPlayer.h"

#include <iostream>
#include <random>
#include <string>

int main(int argc, char* argv[]) {
    unsigned seed = std::random_device{}();

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--seed" && i + 1 < argc) {
            seed = static_cast<unsigned>(std::stoul(argv[++i]));
        }
    }

    ConsoleView view;
    HumanPlayer player1("Player 1", seed);
    HumanPlayer player2("Player 2", seed + 1);

    Game game(player1, player2, view);
    game.run();

    return 0;
}

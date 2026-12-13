#include "tictactoe/game.hpp"

#include <iostream>
#include <limits>

int main() {
    using tictactoe::Game;
    using tictactoe::Mark;

    Game game;
    std::cout << "Tic-Tac-Toe\nYou are X. The computer is O.\n";

    while (!game.isFinished()) {
        std::cout << "\n" << game.render() << "\n";

        int position = 0;
        while (true) {
            std::cout << "Choose a square (1-9), or enter 0 to quit: ";
            if (!(std::cin >> position)) {
                if (std::cin.eof()) {
                    std::cout << "\nGame closed.\n";
                    return 0;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Please enter a number from 1 to 9.\n";
                continue;
            }

            if (position == 0) {
                std::cout << "Game closed.\n";
                return 0;
            }
            if (game.makeMove(position, Mark::X)) {
                break;
            }
            std::cout << "That square is unavailable. Choose an empty square from 1 to 9.\n";
        }

        if (game.isFinished()) {
            break;
        }

        const int aiPosition = game.bestMove(Mark::O);
        if (aiPosition != 0) {
            game.makeMove(aiPosition, Mark::O);
            std::cout << "The computer chose square " << aiPosition << ".\n";
        }
    }

    std::cout << "\n" << game.render() << "\n";
    if (game.winner() == Mark::X) {
        std::cout << "You win!\n";
    } else if (game.winner() == Mark::O) {
        std::cout << "The computer wins.\n";
    } else {
        std::cout << "It's a draw.\n";
    }
    return 0;
}

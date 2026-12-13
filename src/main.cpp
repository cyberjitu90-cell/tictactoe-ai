#include "tictactoe/game.hpp"
#include "tictactoe/input.hpp"

#include <iostream>
#include <string>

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
            std::string input;
            if (!std::getline(std::cin, input)) {
                std::cout << "\nGame closed.\n";
                return 0;
            }

            if (!tictactoe::parsePositionInput(input, position)) {
                std::cout << "Please enter one whole number from 1 to 9.\n";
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

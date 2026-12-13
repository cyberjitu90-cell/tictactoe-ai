#include "tictactoe/game.hpp"
#include "tictactoe/input.hpp"

#include <cstdlib>
#include <iostream>
#include <string>
#include <unordered_set>

using tictactoe::Game;
using tictactoe::Mark;

namespace {

int failures = 0;

void check(bool condition, const std::string& description) {
    if (condition) {
        std::cout << "PASS: " << description << '\n';
    } else {
        std::cerr << "FAIL: " << description << '\n';
        ++failures;
    }
}

void testRowWin() {
    Game game;
    game.makeMove(1, Mark::X);
    game.makeMove(4, Mark::O);
    game.makeMove(2, Mark::X);
    game.makeMove(5, Mark::O);
    game.makeMove(3, Mark::X);
    check(game.winner() == Mark::X, "detects a row win");
}

void testDiagonalWin() {
    Game game;
    game.makeMove(1, Mark::O);
    game.makeMove(2, Mark::X);
    game.makeMove(5, Mark::O);
    game.makeMove(3, Mark::X);
    game.makeMove(9, Mark::O);
    check(game.winner() == Mark::O, "detects a diagonal win");
}

void testInvalidAndOccupiedMoves() {
    Game game;
    check(!game.makeMove(0, Mark::X), "rejects a position below 1");
    check(!game.makeMove(10, Mark::X), "rejects a position above 9");
    check(!game.makeMove(1, Mark::Empty), "rejects an empty mark");
    check(game.makeMove(1, Mark::X), "accepts an empty square");
    check(!game.makeMove(1, Mark::O), "rejects an occupied square");
}

void testPositionInputParsing() {
    int position = 0;
    check(tictactoe::parsePositionInput("4", position) && position == 4,
          "accepts a whole-number move");
    check(tictactoe::parsePositionInput("  9  ", position) && position == 9,
          "accepts surrounding whitespace");
    check(!tictactoe::parsePositionInput("4x", position),
          "rejects letters after a number");
    check(!tictactoe::parsePositionInput("4.5", position),
          "rejects decimal input");
    check(!tictactoe::parsePositionInput("4 5", position),
          "rejects multiple numbers on one line");
    check(!tictactoe::parsePositionInput("2147483648", position),
          "rejects a number too large for an integer");
}

void testDraw() {
    Game game;
    const int positions[] = {1, 2, 3, 5, 4, 7, 6, 9, 8};
    for (std::size_t index = 0; index < 9; ++index) {
        game.makeMove(positions[index], index % 2 == 0 ? Mark::X : Mark::O);
    }
    check(game.winner() == Mark::Empty && game.isDraw(), "detects a draw with no winner");
}

void testAiTakesWinningMove() {
    Game game;
    game.makeMove(1, Mark::O);
    game.makeMove(4, Mark::X);
    game.makeMove(2, Mark::O);
    game.makeMove(5, Mark::X);
    check(game.bestMove(Mark::O) == 3, "AI takes an immediate winning move");
}

void testAiBlocksWin() {
    Game game;
    game.makeMove(1, Mark::X);
    game.makeMove(5, Mark::O);
    game.makeMove(2, Mark::X);
    check(game.bestMove(Mark::O) == 3, "AI blocks an opponent's immediate win");
}

void testAiHasNoMoveOnFinishedBoard() {
    Game game;
    const int positions[] = {1, 2, 3, 5, 4, 7, 6, 9, 8};
    for (std::size_t index = 0; index < 9; ++index) {
        game.makeMove(positions[index], index % 2 == 0 ? Mark::X : Mark::O);
    }
    check(game.bestMove(Mark::O) == 0, "returns no move on a full board");
}

bool aiNeverLoses(Game game, Mark turn, std::unordered_set<std::string>& visited) {
    if (game.winner() == Mark::X) {
        return false;
    }
    if (game.isFinished()) {
        return true;
    }

    const std::string state = game.render() + (turn == Mark::X ? "X" : "O");
    if (!visited.insert(state).second) {
        return true;
    }

    if (turn == Mark::X) {
        for (int position : game.availableMoves()) {
            Game next = game;
            if (!next.makeMove(position, Mark::X) ||
                !aiNeverLoses(next, Mark::O, visited)) {
                return false;
            }
        }
        return true;
    }

    const int position = game.bestMove(Mark::O);
    return position != 0 && game.makeMove(position, Mark::O) &&
           aiNeverLoses(game, Mark::X, visited);
}

void testAiNeverLosesAgainstAnyHumanMoves() {
    std::unordered_set<std::string> visited;
    check(aiNeverLoses(Game{}, Mark::X, visited),
          "AI never loses across every possible sequence of human moves");
}

} // namespace

int main() {
    testRowWin();
    testDiagonalWin();
    testInvalidAndOccupiedMoves();
    testPositionInputParsing();
    testDraw();
    testAiTakesWinningMove();
    testAiBlocksWin();
    testAiHasNoMoveOnFinishedBoard();
    testAiNeverLosesAgainstAnyHumanMoves();

    if (failures != 0) {
        std::cerr << failures << " test(s) failed.\n";
        return EXIT_FAILURE;
    }
    std::cout << "All tests passed.\n";
    return EXIT_SUCCESS;
}

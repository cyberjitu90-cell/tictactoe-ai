#include "tictactoe/game.hpp"

#include <cstdlib>
#include <iostream>
#include <string>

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

} // namespace

int main() {
    testRowWin();
    testDiagonalWin();
    testInvalidAndOccupiedMoves();
    testDraw();
    testAiTakesWinningMove();
    testAiBlocksWin();
    testAiHasNoMoveOnFinishedBoard();

    if (failures != 0) {
        std::cerr << failures << " test(s) failed.\n";
        return EXIT_FAILURE;
    }
    std::cout << "All tests passed.\n";
    return EXIT_SUCCESS;
}

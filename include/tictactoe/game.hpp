#pragma once

#include <array>
#include <string>
#include <vector>

namespace tictactoe {

enum class Mark {
    Empty,
    X,
    O,
};

class Game {
public:
    Game();

    // Positions are numbered 1 through 9, left to right, top to bottom.
    bool makeMove(int position, Mark mark);
    Mark winner() const;
    bool isDraw() const;
    bool isFinished() const;
    std::vector<int> availableMoves() const;

    // Returns a position from 1 to 9, or 0 when no move is available.
    int bestMove(Mark aiMark);

    std::string render() const;
    static char symbol(Mark mark);

private:
    std::array<Mark, 9> board_;

    static Mark winnerOn(const std::array<Mark, 9>& board);
    static bool boardIsFull(const std::array<Mark, 9>& board);
    static int minimax(std::array<Mark, 9>& board, Mark turn, Mark aiMark, int depth);
};

} // namespace tictactoe

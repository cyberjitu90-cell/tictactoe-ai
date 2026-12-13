#include "tictactoe/game.hpp"

#include <sstream>

namespace tictactoe {
namespace {

constexpr int kWinningLines[8][3] = {
    {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
    {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
    {0, 4, 8}, {2, 4, 6},
};

Mark otherMark(Mark mark) {
    return mark == Mark::X ? Mark::O : Mark::X;
}

} // namespace

Game::Game() : board_{} {}

bool Game::makeMove(int position, Mark mark) {
    if (position < 1 || position > 9 || mark == Mark::Empty || isFinished()) {
        return false;
    }

    Mark& cell = board_[static_cast<std::size_t>(position - 1)];
    if (cell != Mark::Empty) {
        return false;
    }

    cell = mark;
    return true;
}

Mark Game::winner() const {
    return winnerOn(board_);
}

bool Game::isDraw() const {
    return winner() == Mark::Empty && boardIsFull(board_);
}

bool Game::isFinished() const {
    return winner() != Mark::Empty || boardIsFull(board_);
}

std::vector<int> Game::availableMoves() const {
    std::vector<int> moves;
    for (std::size_t index = 0; index < board_.size(); ++index) {
        if (board_[index] == Mark::Empty) {
            moves.push_back(static_cast<int>(index + 1));
        }
    }
    return moves;
}

int Game::bestMove(Mark aiMark) {
    if (aiMark == Mark::Empty || isFinished()) {
        return 0;
    }

    int bestScore = -1000;
    int bestPosition = 0;
    for (int position : availableMoves()) {
        const std::size_t index = static_cast<std::size_t>(position - 1);
        board_[index] = aiMark;
        const int score = minimax(board_, otherMark(aiMark), aiMark, 0);
        board_[index] = Mark::Empty;

        if (score > bestScore) {
            bestScore = score;
            bestPosition = position;
        }
    }
    return bestPosition;
}

std::string Game::render() const {
    std::ostringstream output;
    for (std::size_t row = 0; row < 3; ++row) {
        for (std::size_t column = 0; column < 3; ++column) {
            const std::size_t index = row * 3 + column;
            if (board_[index] == Mark::Empty) {
                output << (index + 1);
            } else {
                output << symbol(board_[index]);
            }

            if (column < 2) {
                output << " | ";
            }
        }
        if (row < 2) {
            output << "\n---------\n";
        }
    }
    return output.str();
}

char Game::symbol(Mark mark) {
    switch (mark) {
    case Mark::X: return 'X';
    case Mark::O: return 'O';
    case Mark::Empty: return ' ';
    }
    return ' ';
}

Mark Game::winnerOn(const std::array<Mark, 9>& board) {
    for (const auto& line : kWinningLines) {
        const Mark first = board[static_cast<std::size_t>(line[0])];
        if (first != Mark::Empty &&
            first == board[static_cast<std::size_t>(line[1])] &&
            first == board[static_cast<std::size_t>(line[2])]) {
            return first;
        }
    }
    return Mark::Empty;
}

bool Game::boardIsFull(const std::array<Mark, 9>& board) {
    for (Mark mark : board) {
        if (mark == Mark::Empty) {
            return false;
        }
    }
    return true;
}

int Game::minimax(std::array<Mark, 9>& board, Mark turn, Mark aiMark, int depth) {
    const Mark currentWinner = winnerOn(board);
    if (currentWinner == aiMark) {
        return 10 - depth;
    }
    if (currentWinner != Mark::Empty) {
        return depth - 10;
    }
    if (boardIsFull(board)) {
        return 0;
    }

    const bool maximizing = turn == aiMark;
    int bestScore = maximizing ? -1000 : 1000;
    for (std::size_t index = 0; index < board.size(); ++index) {
        if (board[index] != Mark::Empty) {
            continue;
        }

        board[index] = turn;
        const int score = minimax(board, otherMark(turn), aiMark, depth + 1);
        board[index] = Mark::Empty;

        if (maximizing) {
            if (score > bestScore) bestScore = score;
        } else {
            if (score < bestScore) bestScore = score;
        }
    }
    return bestScore;
}

} // namespace tictactoe

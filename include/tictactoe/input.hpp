#pragma once

#include <sstream>
#include <string>

namespace tictactoe {

// Accepts exactly one whole integer, with optional surrounding whitespace.
inline bool parsePositionInput(const std::string& input, int& position) {
    std::istringstream stream(input);
    if (!(stream >> position)) {
        return false;
    }

    stream >> std::ws;
    return stream.eof();
}

} // namespace tictactoe

#include "InputParser.h"

#include <cctype>
#include <string>

std::optional<Coordinate> InputParser::parseShot(std::string_view input) {
    if (input.size() < 2 || input.size() > 3) {
        return std::nullopt;
    }

    char colChar = static_cast<char>(std::toupper(input[0]));
    if (colChar < 'A' || colChar > 'J') {
        return std::nullopt;
    }
    int x = colChar - 'A';

    int y = 0;
    for (std::size_t i = 1; i < input.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(input[i]))) {
            return std::nullopt;
        }
        y = y * 10 + (input[i] - '0');
    }
    y -= 1;

    if (y < 0 || y >= 10) {
        return std::nullopt;
    }
    return Coordinate{x, y};
}

std::string InputParser::formatShot(const Coordinate& c) {
    char col = static_cast<char>('A' + c.x);
    return std::string(1, col) + std::to_string(c.y + 1);
}

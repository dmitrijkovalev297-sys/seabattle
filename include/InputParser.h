#pragma once

#include "Coordinate.h"

#include <optional>
#include <string_view>

class InputParser {
public:
    static std::optional<Coordinate> parseShot(std::string_view input);

    static std::string formatShot(const Coordinate& c);
};

#pragma once

#include <cstddef>
#include <functional>

struct Coordinate {
    int x = 0;
    int y = 0;

    bool operator==(const Coordinate& other) const noexcept {
        return x == other.x && y == other.y;
    }
    bool operator!=(const Coordinate& other) const noexcept {
        return !(*this == other);
    }
};

struct CoordinateHash {
    std::size_t operator()(const Coordinate& c) const noexcept {
        return static_cast<std::size_t>(c.x) * 31u
             + static_cast<std::size_t>(c.y);
    }
};

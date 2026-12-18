#pragma once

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


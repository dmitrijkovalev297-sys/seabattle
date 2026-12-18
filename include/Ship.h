#pragma once

#include "Coordinate.h"

#include <cstddef>
#include <vector>

enum class Orientation { Horizontal, Vertical };

class Ship {
public:
    Ship(Coordinate begin, Coordinate end);
    Ship(Coordinate begin, std::size_t size, Orientation orientation);

    std::size_t size() const noexcept { return cells_.size(); }
    Coordinate begin() const noexcept { return cells_.front(); }
    Coordinate end()   const noexcept { return cells_.back();  }

    const std::vector<Coordinate>& cells() const noexcept { return cells_; }        //геттер на все клетки

    Orientation orientation() const noexcept;     //вычисляем из двух клеток  в cpp

    bool occupies(int x, int y) const noexcept;
    bool occupies(const Coordinate& c) const noexcept { return occupies(c.x, c.y); }

    bool hit(const Coordinate& c);

    std::size_t hitsCount() const noexcept { return hits_.size(); }     //геттеры на подбитые клетки
    const std::vector<Coordinate>& hits() const noexcept { return hits_; }

    bool isSunk()    const noexcept { return hits_.size() == cells_.size(); }
    bool isAlive()   const noexcept { return !isSunk(); }
    bool isDamaged() const noexcept { return !hits_.empty() && !isSunk(); }

private:
    void buildCells(Coordinate begin, Coordinate end);      //из двух концов построить вектор клеток

    std::vector<Coordinate> cells_;
    std::vector<Coordinate> hits_;
};

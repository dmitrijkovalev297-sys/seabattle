#include "Ship.h"

#include <algorithm>
#include <stdexcept>

namespace {
constexpr std::size_t kMinShipSize = 1;
constexpr std::size_t kMaxShipSize = 4;
}

Ship::Ship(Coordinate begin, Coordinate end) {
    buildCells(begin, end);         //просто делегируем
}

Ship::Ship(Coordinate begin, std::size_t size, Orientation orientation) {
    if (size < kMinShipSize || size > kMaxShipSize) {
        throw std::invalid_argument("Ship size must be in [1, 4]");
    }
    Coordinate end = begin;
    if (orientation == Orientation::Horizontal) {
        end.x = begin.x + static_cast<int>(size) - 1;
    } else {
        end.y = begin.y + static_cast<int>(size) - 1;
    }
    buildCells(begin, end);
}

void Ship::buildCells(Coordinate begin, Coordinate end) {
    if (begin.x != end.x && begin.y != end.y) {                 //корабль не может быть диагональнысм
        throw std::invalid_argument("Ship must be axis-aligned");
    }
    if (end.x < begin.x || end.y < begin.y) {                   //упорядочиваем
        std::swap(begin, end);
    }
    const int dx = (end.x > begin.x) ? 1 : 0;
    const int dy = (end.y > begin.y) ? 1 : 0;
    const int length = std::max(end.x - begin.x, end.y - begin.y) + 1;
    if (length < static_cast<int>(kMinShipSize) ||
        length > static_cast<int>(kMaxShipSize)) {
        throw std::invalid_argument("Ship length must be in [1, 4]");
    }
    cells_.reserve(static_cast<std::size_t>(length));           //заранее выделяем память, сначала приведя к беззнаковому типу
    Coordinate cur = begin;
    for (int i = 0; i < length; ++i) {
        cells_.push_back(cur);
        cur.x += dx;
        cur.y += dy;
    }
}

Orientation Ship::orientation() const noexcept {
    if (cells_.size() < 2) {
        return Orientation::Horizontal;         //у однопалубника горизонатльная ориентация
    }
    return (cells_[0].y == cells_[1].y) ? Orientation::Horizontal
                                        : Orientation::Vertical;
}

bool Ship::occupies(int x, int y) const noexcept {
    return std::find(cells_.begin(), cells_.end(), Coordinate{x, y})        //проходимся по cells ищим Coordinate{x, y} если это не end то нашли
           != cells_.end();
}

bool Ship::hit(const Coordinate& c) {
    if (!occupies(c)) {
        return false;
    }
    if (std::find(hits_.begin(), hits_.end(), c) == hits_.end()) {      //не добавляем одно и то же
        hits_.push_back(c);
    }
    return true;
}

#include "Board.h"
#include <algorithm>
#include <stdexcept>

// Геометрия

Board::Board() : cells_(static_cast<std::size_t>(kWidth) * kHeight, CellState::Empty) {
    ships_.reserve(10);
}

bool Board::inBounds(const Coordinate& c) const noexcept {
    return c.x >= 0 && c.x < kWidth && c.y >= 0 && c.y < kHeight;
}

// Расстановка

bool Board::canPlace(const Ship& ship) const {
    for (const Coordinate& cell : ship.cells()) {
        if (!inBounds(cell)) {
            return false;
        }
        if (cellState(cell) != CellState::Empty) { return false; }      //занята ли клетка кораблем

        //проверка классического правила касания
        for (int dy = -1; dy <= 1; ++dy) {
            for (int dx = -1; dx <= 1; ++dx) {
                if (dx == 0 && dy == 0) continue;  // саму клетку уже проверили
                Coordinate neighbor{cell.x + dx, cell.y + dy};
                if (!inBounds(neighbor)) continue;      //если сосед вне поля то всё равно
                if (cellState(neighbor) != CellState::Empty)    //касание
                    return false;
                }
            }
        }
    return true;
}

void Board::placeShip(const Ship& ship) {
    if (!canPlace(ship)) {
        throw std::invalid_argument("Cannot place ship at this position");
    }
    for (const Coordinate& cell : ship.cells()) {
        cells_[index(cell.x, cell.y)] = CellState::Ship;
    }
    ships_.push_back(ship);     //добавляем копию корабля в вектор ships
}

void Board::randomPlaceFleet(const std::vector<int>& fleet, std::mt19937& rng) {
    std::uniform_int_distribution<int> xDist(0, kWidth  - 1);
    std::uniform_int_distribution<int> yDist(0, kHeight - 1);       //равномерное распределение в диапазонах
    std::uniform_int_distribution<int> orientDist(0, 1);

    for (int size : fleet) {        //сначала ставим длинные
        bool placed = false;
        for (int attempt = 0; attempt < 1000 && !placed; ++attempt) {
            Coordinate begin{xDist(rng), yDist(rng)};
            Orientation orient = (orientDist(rng) == 0)
                                     ? Orientation::Horizontal
                                     : Orientation::Vertical;
            try {
                Ship ship(begin, static_cast<std::size_t>(size), orient);
                if (canPlace(ship)) {
                    placeShip(ship);
                    placed = true;
                }
            } catch (const std::invalid_argument&) {
                //корабль вышел за границу - просто пробуем ещё раз.
            }
        }
        if (!placed) {
            throw std::runtime_error("Failed to place fleet randomly");
        }
    }
}

ShotResult Board::shoot(const Coordinate& c) {
    if (!inBounds(c)) {
        return ShotResult::OutOfBounds;
    }
    if (alreadyShot(c)) {
        return ShotResult::AlreadyShot;
    }

    Ship* ship = findShipAt(c);
    if (ship == nullptr) {
        cells_[index(c.x, c.y)] = CellState::Miss;
        return ShotResult::Miss;
    }

    ship->hit(c);
    if (ship->isSunk()) {
        markSunk(*ship);
        return ShotResult::Sunk;
    }
    cells_[index(c.x, c.y)] = CellState::Hit;
    return ShotResult::Hit;
}
bool Board::alreadyShot(const Coordinate& c) const noexcept {
    if (!inBounds(c)) {
        return false;
    }
    CellState s = cells_[index(c.x, c.y)];
    return s == CellState::Miss || s == CellState::Hit || s == CellState::Sunk;
}
bool Board::allShipsSunk() const noexcept {
    return std::all_of(ships_.begin(), ships_.end(),        //ранний выход на первом живом
                       [](const Ship& s) { return s.isSunk(); });
}

std::size_t Board::aliveShipsCount() const noexcept {
    return static_cast<std::size_t>(
        std::count_if(ships_.begin(), ships_.end(),     //всегда полный проход
                      [](const Ship& s) { return !s.isSunk(); }));
}
CellState Board::cellState(const Coordinate& c) const {
    if (!inBounds(c)) {
        throw std::out_of_range("Coordinate out of board bounds");
    }
    return cells_[index(c.x, c.y)];
}

CellState Board::cellState(int x, int y) const {
    return cellState(Coordinate{x, y});
}

void Board::clear() noexcept {
    std::fill(cells_.begin(), cells_.end(), CellState::Empty);
    ships_.clear();
}

Ship* Board::findShipAt(const Coordinate& c) noexcept {
    for (Ship& ship : ships_) {
        if (ship.occupies(c)) {
            return &ship;
        }
    }
    return nullptr;
}

const Ship* Board::findShipAt(const Coordinate& c) const noexcept {
    for (const Ship& ship : ships_) {
        if (ship.occupies(c)) {
            return &ship;
        }
    }
    return nullptr;
}
void Board::markSunk(Ship& ship) noexcept {
    for (const Coordinate& cell : ship.cells()) {
        cells_[index(cell.x, cell.y)] = CellState::Sunk;
    }
}

#pragma once

#include "Coordinate.h"
#include "Ship.h"

#include <cstddef>
#include <random>
#include <vector>

enum class ShotResult {
    Miss,
    Hit,
    Sunk,
    AlreadyShot,
    OutOfBounds
};

enum class CellState {
    Empty,
    Ship,
    Miss,
    Hit,
    Sunk
};

class Board {
public:
    static constexpr int kWidth  = 10;
    static constexpr int kHeight = 10;

    Board();

    int width()  const noexcept { return kWidth;  }
    int height() const noexcept { return kHeight; }
    bool inBounds(const Coordinate& c) const noexcept;

    bool canPlace(const Ship& ship) const;
    void placeShip(const Ship& ship);
    void randomPlaceFleet(const std::vector<int>& fleet, std::mt19937& rng);        //ГПСЧ по ссылке для воспроизводимости сидов

    const std::vector<Ship>& ships() const noexcept { return ships_; }  //геттеры на список кораблей
    std::size_t shipsCount() const noexcept { return ships_.size(); }

    ShotResult shoot(const Coordinate& c);
    bool alreadyShot(const Coordinate& c) const noexcept;

    bool allShipsSunk() const noexcept;
    std::size_t aliveShipsCount() const noexcept;

    CellState cellState(const Coordinate& c) const;
    CellState cellState(int x, int y) const;

    void clear() noexcept;

private:
    std::size_t index(int x, int y) const noexcept {
        return static_cast<std::size_t>(y) * kWidth + static_cast<std::size_t>(x);
    }

    Ship* findShipAt(const Coordinate& c) noexcept;
    const Ship* findShipAt(const Coordinate& c) const noexcept;

    void markSunk(Ship& ship) noexcept;

    std::vector<CellState> cells_;
    std::vector<Ship> ships_;
};

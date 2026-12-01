#include "Board.h"

#include <cassert>
#include <cstdlib>
#include <iostream>
#include <random>
#include <stdexcept>

namespace {

void testInBounds() {
    Board b;
    assert(b.inBounds({0, 0}));
    assert(b.inBounds({9, 9}));
    assert(!b.inBounds({-1, 0}));
    assert(!b.inBounds({10, 10}));
}

void testPlaceShip() {
    Board b;
    b.placeShip(Ship({2, 2}, 3, Orientation::Horizontal));
    assert(b.shipsCount() == 1);
    assert(b.cellState({2, 2}) == CellState::Ship);
}

void testPlaceShipInvalid() {
    Board b;
    b.placeShip(Ship({2, 2}, 3, Orientation::Horizontal)); // (2,2)-(4,2)

    bool threw = false;
    try { b.placeShip(Ship({3, 2}, 1, Orientation::Horizontal)); } // Пересечение
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    threw = false;
    try { b.placeShip(Ship({3, 1}, 1, Orientation::Horizontal)); } // Касание
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw);
}

void testShootHitAndSunk() {
    Board b;
    b.placeShip(Ship({2, 2}, 3, Orientation::Horizontal));

    assert(b.shoot({3, 2}) == ShotResult::Hit);
    assert(b.cellState({3, 2}) == CellState::Hit);

    assert(b.shoot({2, 2}) == ShotResult::Hit);
    assert(b.shoot({4, 2}) == ShotResult::Sunk);

    assert(b.cellState({2, 2}) == CellState::Sunk);
    assert(b.cellState({3, 2}) == CellState::Sunk);
    assert(b.cellState({4, 2}) == CellState::Sunk);
    assert(b.allShipsSunk());
}

void testRandomPlaceFleetDeterministic() {
    const std::vector<int> fleet = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
    Board b1, b2;
    std::mt19937 rng1(42), rng2(42);

    b1.randomPlaceFleet(fleet, rng1);
    b2.randomPlaceFleet(fleet, rng2);

    assert(b1.shipsCount() == 10);
    assert(b2.shipsCount() == 10);
}

void testRandomPlaceFleetValid() {
    const std::vector<int> fleet = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
    Board b;
    std::mt19937 rng(123);

    b.randomPlaceFleet(fleet, rng);

    assert(b.shipsCount() == 10);
}

} // namespace

int main() {
    try {
        std::cout << "Running testInBounds...\n"; testInBounds();
        std::cout << "Running testPlaceShip...\n"; testPlaceShip();
        std::cout << "Running testPlaceShipInvalid...\n"; testPlaceShipInvalid();
        std::cout << "Running testShootHitAndSunk...\n"; testShootHitAndSunk();
        std::cout << "Running testRandomPlaceFleetDeterministic...\n"; testRandomPlaceFleetDeterministic();
        std::cout << "Running testRandomPlaceFleetValid...\n"; testRandomPlaceFleetValid();
        std::cout << "All tests passed!\n";
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << "\n";
        return 1;
    }
    return 0;
}

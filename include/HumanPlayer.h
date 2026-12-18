#pragma once

#include "Player.h"

#include <random>
#include <vector>

class HumanPlayer : public Player {
public:
    HumanPlayer(std::string name, unsigned seed);

    void placeShips(IView& view) override;      // проверка компилятором, что метод действительно переопределяет виртуальный из Player.
    Coordinate makeShot(const Board& enemyBoard, IView& view) override;

    const Board& board() const override { return board_; }
    Board& board() override { return board_; }

    std::string name() const override { return name_; }

private:
    static const std::vector<int> kFleet;

    std::string name_;
    Board board_;
    std::mt19937 rng_;
};

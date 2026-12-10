#pragma once

#include "Board.h"
#include "Coordinate.h"
#include "IView.h"

#include <string>

class Player {
public:
    virtual ~Player() = default;

    virtual void placeShips(IView& view) = 0;

    virtual Coordinate makeShot(const Board& enemyBoard, IView& view) = 0;

    virtual const Board& board() const = 0;
    virtual Board& board() = 0;

    virtual std::string name() const = 0;
};

#pragma once

#include "IView.h"
#include "Player.h"

class Game {
public:
    Game(Player& p1, Player& p2, IView& view);

    void run();

private:
    void placeShipsPhase();
    bool makeTurn(Player& attacker, Player& defender);
    void switchPlayer();
    bool askRevanche();

    Player& p1_;
    Player& p2_;
    IView& view_;
    Player* current_;
    Player* enemy_;
};

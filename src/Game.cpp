#include "Game.h"

#include <iostream>
#include <string>

Game::Game(Player& p1, Player& p2, IView& view)
    : p1_(p1), p2_(p2), view_(view), current_(&p1_), enemy_(&p2_) {}

void Game::run() {
    while (true) {
        placeShipsPhase();

        current_ = &p1_;
        enemy_ = &p2_;

        view_.waitForContinue("Game starts. Player " + p1_.name() + " goes first.");

        while (true) {
            view_.showBoards(current_->board(), enemy_->board(),
                             "Turn: " + current_->name());

            Coordinate shot = current_->makeShot(enemy_->board(), view_);
            ShotResult result = enemy_->board().shoot(shot);

            std::string msg;
            switch (result) {
                case ShotResult::Hit:
                    msg = "Hit!";
                    break;
                case ShotResult::Sunk:
                    msg = "Ship sunk!";
                    break;
                case ShotResult::Miss:
                    msg = "Miss.";
                    break;
                case ShotResult::AlreadyShot:
                    msg = "Already shot here.";
                    break;
                case ShotResult::OutOfBounds:
                    msg = "Out of bounds.";
                    break;
            }
            view_.showMessage(msg);

            if (enemy_->board().allShipsSunk()) {
                view_.showBoards(current_->board(), enemy_->board(),
                                 "Game over");
                view_.showMessage("Winner: " + current_->name() + "!");
                break;
            }

            if (result == ShotResult::Miss) {
                switchPlayer();
                view_.waitForContinue("Pass control to " +
                                      current_->name() + ".");
            } else {
                view_.waitForContinue("Hit! " + current_->name() +
                                      " shoots again.");
            }
        }

        if (!askRevanche()) {
            break;
        }
    }
}

void Game::placeShipsPhase() {
    view_.waitForContinue("Player " + p1_.name() + ", prepare for placement.");
    p1_.placeShips(view_);

    view_.waitForContinue("Pass control to " + p2_.name() +
                          " for placement.");
    p2_.placeShips(view_);

    view_.waitForContinue("Both fleets placed. Starting game!");
}

void Game::switchPlayer() {
    std::swap(current_, enemy_);
}

bool Game::askRevanche() {
    view_.showMessage("Play again? (Enter - yes, any other input - no)");
    std::string input;
    std::getline(std::cin, input);
    return input.empty();
}

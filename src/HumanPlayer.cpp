#include "HumanPlayer.h"

#include <string>
#include <utility>

const std::vector<int> HumanPlayer::kFleet = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};  //сначала длинные так как их сложнее поставить

HumanPlayer::HumanPlayer(std::string name, unsigned seed)
    : name_(std::move(name)), rng_(seed) {}

void HumanPlayer::placeShips(IView& view) {
    while (true) {
        board_.clear();
        board_.randomPlaceFleet(kFleet, rng_);

        view.showBoards(board_, board_, name_ + ": fleet placement");       //ожидвет два поля, при расстановке противника нет так то передаем своё же поле
        if (view.askConfirmPlacement()) {
            break;
        }
    }
    view.showMessage("Fleet placed!");
}

Coordinate HumanPlayer::makeShot(const Board& enemyBoard, IView& view) {
    while (true) {
        Coordinate c = view.askShot();

        if (!enemyBoard.inBounds(c)) {
            view.showMessage("Coordinate out of bounds. Try again.");
            continue;
        }
        if (enemyBoard.alreadyShot(c)) {
            view.showMessage("Already shot here. Try again.");
            continue;
        }
        return c;
    }
}

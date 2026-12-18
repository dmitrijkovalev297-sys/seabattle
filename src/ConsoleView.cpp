#include "ConsoleView.h"
#include "InputParser.h"

#include <iostream>
#include <string>

void ConsoleView::clearScreen() const {         //очистить экран, переместить курсор в начало, принудительно вывести буфер в консоль
    std::cout << "\033[2J\033[H";
    std::cout.flush();
}

void ConsoleView::renderBoard(const Board& board, bool hideShips) const {
    std::cout << "   ";
    for (int x = 0; x < board.width(); ++x) {
        char c = static_cast<char>('A' + x);
        std::cout << c << ' ';
    }
    std::cout << '\n';

    for (int y = 0; y < board.height(); ++y) {
        if (y + 1 < 10) std::cout << ' ';
        std::cout << (y + 1) << ' ';

        for (int x = 0; x < board.width(); ++x) {
            Coordinate c{x, y};
            CellState state = board.cellState(c);

            if (hideShips && state == CellState::Ship) {        //если поле противника и клетка корабля то как скрываем как воду
                state = CellState::Empty;
            }

            switch (state) {
                case CellState::Empty:                          //kReset после каждого чтобы след символ не унаследовал цвет
                    std::cout << kBlue << "~ " << kReset;
                    break;
                case CellState::Ship:
                    std::cout << kGray << "# " << kReset;
                    break;
                case CellState::Miss:
                    std::cout << kCyan << "o " << kReset;
                    break;
                case CellState::Hit:
                    std::cout << kRed << "X " << kReset;
                    break;
                case CellState::Sunk:
                    std::cout << kRed << "# " << kReset;
                    break;
            }
        }
        std::cout << '\n';
    }
}

void ConsoleView::showBoards(const Board& own, const Board& enemy,
                             std::string_view title) {
    clearScreen();
    std::cout << "\n=== " << title << " ===\n\n";

    std::cout << "Your board:\n";
    renderBoard(own, /*hideShips=*/false);

    std::cout << "\nEnemy board:\n";
    renderBoard(enemy, /*hideShips=*/true);

    std::cout << "\nLegend: ~ water # ship X hit o miss # sunk\n";
}

void ConsoleView::showMessage(std::string_view msg) {
    std::cout << kYellow << msg << kReset << '\n';
}

Coordinate ConsoleView::askShot() {
    while (true) {
        std::cout << "Where to shoot? (e.g., B5): ";
        std::string input;
        if (!std::getline(std::cin, input)) {           //getline съедает \n
            std::exit(0);
        }

        auto parsed = InputParser::parseShot(input);
        if (parsed) {
            return *parsed;
        }
        showMessage("Invalid format. Enter letter A-J and number 1-10 (e.g., B5).");
    }
}

bool ConsoleView::askConfirmPlacement() {
    while (true) {
        std::cout << "Enter - accept, R - regenerate: ";
        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) {
            return true;
        }
        if (input == "R" || input == "r") {
            return false;
        }
        showMessage("Enter or R, please.");
    }
}

void ConsoleView::waitForContinue(std::string_view prompt) {
    std::cout << '\n' << prompt << "\nTap Enter...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

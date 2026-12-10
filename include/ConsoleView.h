#pragma once

#include "IView.h"

#include <string>

class ConsoleView : public IView {
public:
    void showBoards(const Board& own, const Board& enemy,
                    std::string_view title) override;

    void showMessage(std::string_view msg) override;

    Coordinate askShot() override;

    bool askConfirmPlacement() override;

    void waitForContinue(std::string_view prompt) override;

private:
    void renderBoard(const Board& board, bool hideShips) const;
    void clearScreen() const;

    static constexpr const char* kReset  = "\033[0m";
    static constexpr const char* kRed    = "\033[31m";
    static constexpr const char* kGreen  = "\033[32m";
    static constexpr const char* kYellow = "\033[33m";
    static constexpr const char* kBlue   = "\033[34m";
    static constexpr const char* kCyan   = "\033[36m";
    static constexpr const char* kGray   = "\033[90m";
};


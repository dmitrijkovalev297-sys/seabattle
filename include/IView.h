#pragma once

#include "Board.h"
#include "Coordinate.h"

#include <string_view>

class IView {
public:
    virtual ~IView() = default;
// c виртуальным деструктором вызовется правильный (~ConsoleView, потом ~IView)
    virtual void showBoards(const Board& own,const Board& enemy,std::string_view title) = 0;

    virtual void showMessage(std::string_view msg) = 0;

    virtual Coordinate askShot() = 0;

    virtual bool askConfirmPlacement() = 0;

    virtual void waitForContinue(std::string_view prompt) = 0;
};

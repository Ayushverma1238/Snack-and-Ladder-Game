#pragma once
// #include "../Board/board.hpp"
#include "../Board/Snake.hpp"
#include "../Board/Ladder.hpp"
class Board;
class SetupStrategy{
    public:
    virtual void setupBoard(Board * board) = 0;
    virtual ~SetupStrategy(){};
};

// void Board::setupBoard(SetupStrategy* strategy) {
//     strategy->setupBoard(this);
// }
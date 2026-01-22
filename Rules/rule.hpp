#pragma once
#include "../Board/board.hpp"

class Rules{
    public:
    virtual bool isValidMove(int pos, int diceVal, int size) = 0;
    virtual int calcNewPos(int pos, int diceVal, Board * board) = 0;
    virtual bool checkWin(int pos, int size) = 0;
    virtual ~Rules() {};
};
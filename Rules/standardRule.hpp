#pragma once

#include "rule.hpp"

class StandardRules : public Rules{
    public:
    bool isValidMove(int pos, int diceVal, int size) override{
        if((pos + diceVal) > size){
            return false;
        }
        return true;
    }

    bool checkWin(int pos, int size) override{
        return pos == size;
    }

    int calcNewPos(int pos, int diceVal, Board * board) override{

        int newPos = pos+diceVal;
        BoardEntity * e = board->getEntities(newPos);
        if(e != nullptr){
            return e->getEnd();
        }
        else{
            return newPos;
        }
    }
};
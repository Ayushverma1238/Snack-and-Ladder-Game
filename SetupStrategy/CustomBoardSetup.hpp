#pragma once
#include "setupStrategy.hpp"
#include<vector>
using namespace std;

class CustomeBoardSetupStrategy : public SetupStrategy{
    int numSnake;
    int numLadder;
    vector<pair<int, int>> snakes;
    vector<pair<int, int>> ladders;
    bool randPos;
    public:
    CustomeBoardSetupStrategy(int snake, int ladder, bool randPos){
        this->numSnake = snake;
        this->numLadder = ladder;
        this->randPos = randPos;
    };

    void addSnakePosition(int start, int end){
        snakes.push_back({start, end});
    }
    void addLadderPosition(int start, int end) {
        ladders.push_back({start, end});
    }

    void setupBoard(Board * board) override{
        if(randPos){
            int size = board->getBoardSize();
            //Snake added
            int snakesAdded = 0;
            while(snakesAdded < numSnake) {
                int start = rand() % (size - 10) + 10;
                int end = rand() % (start - 1) + 1;
                
                if(board->canAddEntity(start)) {
                    board->addBoardEntity(new Snake(start, end));
                    snakesAdded++;
                }
            }

            int ladderAdd = 0;
            while (ladderAdd < numLadder)
            {
                 int start = rand() % (size - 10) + 1;
                int end = rand() % (size - start) + start + 1;
                
                if(board->canAddEntity(start) && end < size) {
                    board->addBoardEntity(new Ladder(start, end));
                    ladderAdd++;
                }
            }
            
        }else{
            for(auto it : snakes){
                if(board->canAddEntity(it.first)){
                    board->addBoardEntity(new Snake(it.first, it.second));
                }
            }
            for(auto it: ladders){
                if(board->canAddEntity(it.first)){
                    board->addBoardEntity(new Ladder(it.first, it.second));                
                }
            }
        }
    }
    
};
#pragma once
#include <iostream>
#include <vector>
#include <map>
#include "../SetupStrategy/setupStrategy.hpp"
#include "boardEntity.hpp"
#include "Snake.hpp"
#include "Ladder.hpp"
using namespace std;

class Board{
    int size;
    vector<BoardEntity *> sl;
    map<int, BoardEntity*> entities;
    public:
    Board(int size){
        this->size = size* size;
    }

    bool canAddEntity(int pos){
        return entities.find(pos) == entities.end();
    }

    void addBoardEntity(BoardEntity * e){
        if(canAddEntity(e->getStart())){
            sl.push_back(e);
            entities[e->getStart()] = e;
        }
    }

    void setupBoard(SetupStrategy * s){
        if(s != nullptr){
            s->setupBoard(this);
        }
    }

    BoardEntity* getEntities(int pos){
        if(entities.find(pos) != entities.end()){
            return entities[pos];
        }
        return nullptr;
    }
    int getBoardSize(){
        return size;
    }

    void display(){
        cout << "-----------------------------------------"<<endl;
        cout << "\n===== BOARD CONFIGURATION======\n";
        cout << "Board size: " << size << " cells."<<endl;
        int snakeCount = 0;
        int ladderCount = 0;

        for(auto e : sl){
            if(e->getName() == "SNAKE"){
                snakeCount++;
            }else{
                ladderCount++;
            }
        }

        cout << "\nSnake: " << snakeCount <<endl;
        for(auto e : sl){
            if(e->getName() == "SNAKE"){
                e->display();
            }
        }

        cout << "\nLadder: " << ladderCount<<endl;
        for(auto e : sl){
            if(e->getName() == "LADDER"){
                e->display();
            }

        }

        cout << "----------------------------------------------"<<endl;

    }
    ~Board(){
        for (auto e : sl){
            delete e;
        }
    }
};
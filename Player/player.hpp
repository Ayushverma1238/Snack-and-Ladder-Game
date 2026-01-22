#pragma once

#include<iostream>
using namespace std;

class Player{
    int id;
    string name;
    int pos;
    int score;
    public:
    Player(int id, string name){
        this->id = id;
        this->name = name;
        pos = 0;
        score = 0;
    }

    string getName() const{
        return name;
    }

    int getPosition(){
        return pos;
    }
    void setPosition(int pos){
        this->pos = pos;
    }
    int getScore(){
        return score;
    }

    void incrementScore(){
        score++;
        return;
    }
    int getId()const{
        return id;
    }
};
#pragma once
#include<iostream>

using namespace std;
class BoardEntity{
    public:
    int start;
    int end;
    
    BoardEntity(int start, int end){
        this->start = start;
        this->end = end;
    }

    int getStart(){
        return start;
    }
    int getEnd(){
        return end;
    }

    virtual void display() = 0;
    virtual string getName() = 0;
    virtual ~BoardEntity(){};
};
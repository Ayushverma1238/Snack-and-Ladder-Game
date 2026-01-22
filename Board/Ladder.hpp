#pragma once
#include "boardEntity.hpp"

class Ladder : public BoardEntity{
    public:
    Ladder(int start, int end) : BoardEntity(start, end){
        if(end < start){
            cout << "Invalid Ladder! End must be greater than start."<<endl;
        }
    }

    void display() override{
        cout << "LADDER: " << start << " -> "<< end << endl;
    }

    string getName() override{
        return "LADDER";
    }
};
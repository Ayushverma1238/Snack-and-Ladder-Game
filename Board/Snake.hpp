#pragma once
#include "boardEntity.hpp"
#include<iostream>
using namespace std;

class Snake : public BoardEntity{
    // int start;
    // int end;
    public:
    Snake(int start, int end) : BoardEntity(start, end){
        if(start <= end){
            cout << "Invalid Snake! End must be less then start." << endl;
        }
    }

    void display() override{
        cout << "Snake: " << start << " -> " << end<<endl;
    }

    string getName() override{
        return "SNAKE";
    }
    
};
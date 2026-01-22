#pragma once
#include<random>
class Dice{
    int faces;
    public:
    Dice(int f){
        faces = f;
    }

    int roll(){
        return (rand()% faces)+1;
    }
};
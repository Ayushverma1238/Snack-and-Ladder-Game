#pragma once
#include<iostream>
using namespace std;

class IObserver{
    public:
    IObserver(){};
    virtual void update(string msg) = 0;
    ~IObserver(){};
};
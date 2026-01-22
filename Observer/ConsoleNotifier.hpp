#pragma once
#include "observer.hpp"
class ConsoleNotifier : public IObserver{
    public:
    void update(string msg) override{
        cout << "[NOTIFICATION] : " << msg << endl;
    }
};
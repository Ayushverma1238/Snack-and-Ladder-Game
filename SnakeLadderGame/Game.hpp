#pragma once
#include "../Board/board.hpp"
#include "../Dice/dice.hpp"
#include "../Player/player.hpp"
#include <deque>
#include "../Rules/standardRule.hpp"
#include "../Rules/rule.hpp"
#include "../Observer/observer.hpp"
using namespace std;
#include<iostream>
class SnakeLadderGame{
    Board * board;
    Dice * dice;
    deque<Player*> players;
    Rules * rule;
    vector<IObserver*>observer;
    bool gameOver;

    public:
    SnakeLadderGame(Board * b, Dice * d){
        board = b;
        dice = d;
        gameOver = false;
        rule = new StandardRules();
    }
    void addPlayer(Player * p){
        players.push_back(p);
    }
    void addObserver(IObserver * ob){
        observer.push_back(ob);
    }

    void notify(string msg){
        for(auto ob : observer){
            ob->update(msg);
        }
    }
    // cout << "\n=============================================\n";
    void displayPlayerPosition(){
        cout << "\n=== Current Positions ===" << endl;
        for(auto p: players){
            cout << p->getName() << " : " << p->getPosition()<< endl;
        }
        cout << "\n=========================" << endl;
    }


    void play(){
        if(players.size() < 2){
            cout << "At Least two player needed to play this game." << endl;
            return;
        }

        notify("GAME START....");
        board->display();
        while (!gameOver)
        {
            Player * currPlayer = players.front();
            cout << "\n" << currPlayer->getName() << " turn, Press Enter to roll the dice." << endl;
            cin.ignore();
            cin.get();
            int diceVal = dice->roll();
            cout << "Rolled Dice Value: " << diceVal << endl;
            int currPos = currPlayer->getPosition();
            if(rule->isValidMove(currPos, diceVal, board->getBoardSize())){
                int intermediatePos = currPos+diceVal;
                int newPos = rule->calcNewPos(currPos, diceVal, board);
                currPlayer->setPosition(newPos);

                BoardEntity * e = board->getEntities(intermediatePos);
                if(e != nullptr){
                    bool isSnake = (e->getName() == "SNAKE");
                    if(isSnake){
                        cout << " Oh no! Snake at " << intermediatePos << "! Going down to " << newPos << endl;
                        notify(currPlayer->getName() + " encountered snake at " + to_string(intermediatePos) + " now going down to " + to_string(newPos));
                    }else{
                        cout << " Oh wow! Ladder at " << intermediatePos << "! Going up to " << newPos << endl;
                        notify(currPlayer->getName() + " got ladder at " + to_string(intermediatePos) + " now going up to " + to_string(newPos));
                    }
                }
                notify(currPlayer->getName() + " played. New Position: " + to_string(newPos));
                displayPlayerPosition();
                
                if(rule->checkWin(newPos, board->getBoardSize())){
                    cout << currPlayer->getName() << " win the match." << endl;
                    currPlayer->incrementScore();
                    notify("Game is over and winner is: " + currPlayer->getName());
                    gameOver = true;
                }else{
                    players.pop_front();
                    players.push_back(currPlayer);
                }
            }else{
                cout << "Need exact roll to reach " << board->getBoardSize() << "!" << endl;
                players.pop_front();
                players.push_back(currPlayer);
            }
        }
        return;
    }

    ~SnakeLadderGame(){
        delete rule;
    }
    
};
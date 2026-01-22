#pragma once

#include "setupStrategy.hpp"
#include<random>

class RandomSetupStrategy : public SetupStrategy{
    public:
    enum Difficulty{
        EASY,
        MEDIUM,
        HARD
    };
    private:
    Difficulty difficulty;
    void setupWithProbability(Board * board, double snakeProbability){
        int size = board->getBoardSize();
        int totalEntity = size / 10;
        
        for(int i = 0; i< totalEntity; i++){
            double prob = (double) rand() / RAND_MAX;
            if(prob < snakeProbability){
                int attempt = 0;
                while(attempt < 50){
                    int start = rand()%(size -10) +10;
                    int end = rand() % (start-1) +1;
                    if(board->canAddEntity(start)){
                        board->addBoardEntity(new Snake(start, end));
                        break;
                    }
                    attempt++;
                }
            }else{
                int attempt = 0;
                while(attempt < 50){
                    int start = rand()%(size -10) +10;
                    int end = rand() % (size - start) + start +1;
                    if(board->canAddEntity(start)){
                        board->addBoardEntity(new Ladder(start, end));
                        break;
                    }
                    attempt++;
                }
            }
        }
       
    }
    public:
    RandomSetupStrategy(Difficulty d){
        difficulty = d;
    }

    void setupBoard(Board * board) override{
        switch (difficulty)
        {
        case Difficulty::EASY :
            setupWithProbability(board, 0.3);
            break;
        case Difficulty::MEDIUM:
            setupWithProbability(board, 0.5);
            break;
        case Difficulty ::HARD:
            setupWithProbability(board, 0.7);
            break;
        default:
            setupWithProbability(board, 0.5);
            break;
        }
    }
};
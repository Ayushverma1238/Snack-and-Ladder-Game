#pragma once
#include "../SnakeLadderGame/Game.hpp"
#include "../SetupStrategy/StandardBoardSetup.hpp"
#include "../SetupStrategy/RandomBoardSetup.hpp"
#include "../SetupStrategy/CustomBoardSetup.hpp"
#include "../Observer/ConsoleNotifier.hpp"
#include "../Player/player.hpp"
class SnakeLadderFactory{
    public:
    static SnakeLadderGame* createStandardGame(){
        Board * board = new Board(10);
        SetupStrategy * strategy = new StandardBoardSetup();
        board->setupBoard(strategy);
        delete strategy;
        Dice * dice = new Dice(6);
        return new SnakeLadderGame(board, dice);
    }

    static SnakeLadderGame * createRandomGame(int boardSize, RandomSetupStrategy::Difficulty difficulty){
        Board * board = new Board(boardSize);
        SetupStrategy * strategy = new RandomSetupStrategy(difficulty);
        board->setupBoard(strategy);
        delete strategy;

        Dice * dice = new Dice(6);
        return new SnakeLadderGame(board, dice);
    }

    static SnakeLadderGame* createCustomGame(int boardSize, SetupStrategy * strategy){
        Board * board = new Board(boardSize);
        board->setupBoard(strategy);
        Dice * dice = new Dice(6);
        return new SnakeLadderGame(board, dice);
    }
};
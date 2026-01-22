#include<iostream>
#include "./Factory/snakeLadderFactory.hpp"

using namespace std;

int main(){
    cout << "\n======== SNAKE AND LADDER GAME ===========\n";

    SnakeLadderGame * game = nullptr;
    Board * board = nullptr;

    cout << "Choose game setup:" << endl;
    cout << "1. Standard Game (10x10 board with traditional positions)" << endl;
    cout << "2. Random Game with Difficulty" << endl;
    cout << "3. Custom Game" << endl;

    int choice;
    cin >> choice;
    switch (choice)
    {
    case 1:
        game = SnakeLadderFactory::createStandardGame();
        board = new Board(10);
        break;
    case 2:
        int boardSize;
        cout << "Enter board size (e.g., 10 for 10x10 board): ";
        cin >> boardSize;

        cout << "Enter the Difficulty level:\n";
        cout << "1. EASY (more Ladder)"<<endl;
        cout << "2. MEDIUM (equal Ladder)"<<endl;
        cout << "3. HARD (more snakes)"<<endl;
        int diff;
        cin >> diff;
        RandomSetupStrategy::Difficulty dif;
        switch(diff){
            case 1: dif =RandomSetupStrategy::EASY;break;
            case 2: dif = RandomSetupStrategy::MEDIUM;break;
            case 3: dif = RandomSetupStrategy::HARD;break;
            default: dif = RandomSetupStrategy::MEDIUM;break;;
        }
        game = SnakeLadderFactory::createRandomGame(boardSize, dif);
        board = new Board(boardSize);
        break;
    case 3:
        boardSize;
        cout << "Enter the Board size: ";
        cin >> boardSize;
        cout << "Choose custom setup type:" << endl;
        cout << "1. Specify counts only (random placement)" << endl;
        cout << "2. Specify exact positions" << endl;

        int customerChoice;
        cin>> customerChoice;
        if(customerChoice == 1){
            int numSnake, numladder;
            cout << "Enter the no of Snake\n";
            cin>> numSnake;
            cout << "Enter the no of Ladder\n";
            cin >> numladder;
            CustomeBoardSetupStrategy * strategy = new CustomeBoardSetupStrategy(numSnake, numladder, true);
            game = SnakeLadderFactory::createCustomGame(boardSize, strategy);
            delete strategy;
        }else{
            int numSnake, numLadder;
            cout << "Enter the no of snakes\n";
            cin>> numSnake;
            cout << "Enter the no of Ladder\n";
            cin >> numLadder;
            CustomeBoardSetupStrategy * strategy = new CustomeBoardSetupStrategy(numSnake, numLadder, false);
            cout << "Enter the position of Snakes\n";
            for(int i = 0;i< numSnake; i++){
                int start, end;
                cout << "Enter the starting and ending point of Snakes\n";
                cin >> start >> end;
                strategy->addSnakePosition(start, end);
            }

            cout << "Enter the position of Ladders\n";
            for(int i = 0; i< numLadder;i++){
                int start, end;
                cout << "Enter the starting and ending point of Ladders\n";
                cin>> start >> end;
                strategy->addLadderPosition(start, end);
            }
            game = SnakeLadderFactory::createCustomGame(boardSize, strategy);
            delete strategy;
        }

    default:
        break;
    
        board = new Board(boardSize);
    }

    if(game == nullptr){
        cout << "Invalid Choice!.\n";
        return 1;
    }

    IObserver * observer = new ConsoleNotifier();
    game->addObserver(observer);

    int numPlayer;
    cout << "Enter the No of Players\n";
    cin>> numPlayer;

    for(int i =0; i< numPlayer; i++){
        string name;
        cout << "Enter the name of "<< i+1 << " player\n";
        cin.ignore();
        getline(cin, name);
        Player * p = new Player(i+1, name);
        game->addPlayer(p);
    }

    game->play();

    delete game;
    delete board;
    delete observer;
    return 0;
}
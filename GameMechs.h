#ifndef GAMEMECHS_H
#define GAMEMECHS_H

#include <cstdlib>
#include <time.h>

#include "objPos.h"
#include "objPosArrayList.h"

using namespace std;

class GameMechs
{
    private:
    
        char board[200][200][8];
        char input;
        bool exitFlag;
        bool loseFlag;
        int score;
        bool pause;

        int boardSizeX;
        int boardSizeY;

        double currentDelay;
        double maxDelay;
        double minDelay;

    public:
        GameMechs();
        GameMechs(int boardX, int boardY);
        ~GameMechs(); // is this one needed at all? Why or why not?
        
        bool getExitFlagStatus() const;
        bool getLoseFlagStatus() const; 
        void setExitTrue();
        void setLoseFlag();

        char getInput() const;
        void setInput(char this_input);
        void clearInput();

        int getBoardSizeX() const;
        int getBoardSizeY() const;
        
        int getScore() const;
        void incrementScore();
        
        // More methods should be added here as required
        void incrementSpecialScore();
        
        void togglePauseButton();
        bool getPauseButtonStatus();
        void clearBoard(); 
        void placeBoundaryOnBoard(char c);
        char (&getBoard())[200][200][8]; 
        void placeSnakeOnBoard( objPosArrayList player1);
        void placeFoodOnBoard(objPos foodItem,const char* fruit);

        void incrementSpeed();
        void decrementSpeed();
        double getDelay();
   


};

#endif
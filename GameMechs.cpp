#include "GameMechs.h"
// Include more libraries as seen needed
#include "MacUILib.h"
#include "objPosArrayList.h"

GameMechs::GameMechs() //constuctor
{
    input=0;
    exitFlag=false;
    loseFlag=false;
    score=0;

    boardSizeX=30;
    boardSizeY=10;
    pause = false;
    clearBoard();
    currentDelay = 300000;
    maxDelay = 500000;
    minDelay = 100000;
    
}

GameMechs::GameMechs(int boardX, int boardY) //special constructor
{
    input=0;
    exitFlag=false;
    loseFlag=false;
    score=0;

    boardSizeX=boardX;
    boardSizeY=boardY;
    pause=false;   
    clearBoard();
    currentDelay = 300000;
    maxDelay = 500000;
    minDelay = 100000;
}

// do you need a destructor?
GameMechs::~GameMechs()
{
    
}

bool GameMechs::getExitFlagStatus() const //getting the exit flag
{
    return exitFlag;
}

bool GameMechs::getLoseFlagStatus() const //getting the lose flag
{
    return loseFlag;
}

void GameMechs::setExitTrue() //setting exit true
{
    exitFlag = true;
}

void GameMechs::setLoseFlag() //setting lose flag true
{
    loseFlag = true;
}

char GameMechs::getInput() const //getting input
{
    return input;
}

void GameMechs::setInput(char this_input)
{
    input=this_input;
}

void GameMechs::clearInput()
{
    input=0;
}

int GameMechs::getBoardSizeX() const
{
    return boardSizeX;
}

int GameMechs::getBoardSizeY() const
{
    return boardSizeY;
}

int GameMechs::getScore() const
{
    return score;
}

void GameMechs::incrementScore()
{
    score++;
}

void GameMechs::incrementSpecialScore()  ///increment score for special food
{
    score+=5;
}

void GameMechs::togglePauseButton()  //toggling the pause button
{
    pause =!pause;
}

bool GameMechs::getPauseButtonStatus() //geting the pause butoon status
{
    return pause;
}
 
void GameMechs::clearBoard() //clearing the board
{
    for (int i = 0; i < boardSizeY; i++)
    {
        for (int j = 0; j < boardSizeX; j++)
        {
            board[i][j][0] = ' ';
            board[i][j][1] = '\0'; // leave rest 0'ed
        }
    }
}
void GameMechs::placeBoundaryOnBoard(char c) //drawing the boundary around board
{ 
    for (int i = 0; i < boardSizeY; i++) {
        for (int j = 0; j < boardSizeX; j++) {
            if (i == 0 || i == boardSizeY - 1 || j == 0 || j == boardSizeX - 1) {
                board[i][j][0] = c;
                board[i][j][1] = '\0';
            }
        }
    }
}
char (&GameMechs::getBoard())[200][200][8]  //returninf the board
{  
    return board;
}
void GameMechs::placeSnakeOnBoard( objPosArrayList player1)   //setting the snake on the board
{    
    for (int k = 0; k < player1.getSize(); k++)
    {
        objPos segment = player1.getElement(k).getObjPos();
        int y = segment.pos->y;
        int x = segment.pos->x;
        board[y][x][0] = segment.symbol;
        board[y][x][1] = '\0';
    }
}

void GameMechs::placeFoodOnBoard(objPos foodItem,const char* fruit)  //setting the food on the board
{
            int y = foodItem.pos->y;
            int x = foodItem.pos->x;  
            for (int z = 0; z < 7; z++)  // Copy 8 bytes from fruit emoji in the board 
            {
                board[y][x][z] = fruit[z];
            }
            board[y][x][7] = '\0';

}

// Definitions of more methods should be added here as required
double GameMechs::getDelay()
{
    return currentDelay;
}

void GameMechs::incrementSpeed()
{
    if (getDelay() > minDelay) // if delay>min delay, decrease delay = increase speed
        currentDelay -= 100000;
}

void GameMechs::decrementSpeed()
{
    if (getDelay() < maxDelay)//if delay<max delay, increase delay = decrease speed
        currentDelay += 100000;
}
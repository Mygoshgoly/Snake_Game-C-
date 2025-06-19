#include <iostream>
#include "GameMechs.h"
#include "MacUILib.h"
#include "Player.h"
#include "objPos.h"
#include "objPosArrayList.h"
// Include more libraries as required
#include "Food.h"
//window.h library for one line of code to enable UFT8 
#ifdef _WIN32
    #include <windows.h>
#endif

//color codes 
#define ANSI_COLOR_RED      "\x1b[31m"
#define ANSI_COLOR_RESET    "\x1b[0m"
#define ANSI_COLOR_MAGENTA  "\x1b[35m"


using namespace std;

//#define DELAY_CONST 100000

GameMechs* gamePtr; //game mechanism object
Player *playerPtr; //player object
Food *foodPtr; //food item project


void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);



int main(void)
{
    Initialize();
    while(!gamePtr->getExitFlagStatus() )      //runs while exitFlag is false
    {
        GetInput();
        RunLogic();
        DrawScreen();
        LoopDelay();
    }
    CleanUp();
}


void Initialize(void)
{
    MacUILib_init();
    MacUILib_clearScreen();
    gamePtr = new GameMechs(30,15); //game object on heap
    foodPtr = new Food(5,gamePtr);   //food object on the heap
    playerPtr = new Player(gamePtr, foodPtr); //player and game object interactiom and on heap
    
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8); // Enable UTF-8 output on Windows
    #endif
}

void GetInput(void)
{
    if(MacUILib_hasChar()==true)   ///if there in input from the player input in game object is set
    {
        gamePtr->setInput(MacUILib_getChar());
    } 
}

void RunLogic(void)  
{
    playerPtr->updatePlayerDir();  //updates the player directiom
    if(!gamePtr->getPauseButtonStatus())
    {
        playerPtr->movePlayer();  //moving player directiom while the game is not pause
        if(gamePtr->getLoseFlagStatus())
        {
            gamePtr->setExitTrue();   
        }  
    }    
}

void DrawScreen(void)
{

    MacUILib_clearScreen();

    gamePtr->clearBoard();  //clear game board
    gamePtr->placeBoundaryOnBoard('#'); //put boundary around board
    
  
    for (int l = 0; l < foodPtr->getNumberOfItems(); l++)   //put the food items in the board
    {
        objPos foodPos = foodPtr->getFoodPos().getElement(l);
        const char* fruit = foodPtr->getfruit(foodPos.symbol);
        gamePtr->placeFoodOnBoard(foodPos, fruit);       
    }
  
    gamePtr->placeSnakeOnBoard(playerPtr->getPlayerPos());   //place the snake on the board

    char (&board)[200][200][8] = gamePtr->getBoard();    //get the board 

    
    for (int i = 0; i <gamePtr->getBoardSizeY(); i++)   // print the board
    {
        for (int j = 0; j < gamePtr->getBoardSizeX(); j++)
        {
            if (board[i][j][0] == '#')
            {
                MacUILib_printf(ANSI_COLOR_MAGENTA "%2s" ANSI_COLOR_RESET, board[i][j]); //change border color
            }         
            else
            {
                 MacUILib_printf(ANSI_COLOR_RED "%2s" ANSI_COLOR_RESET, board[i][j]); //player color
            }        
        }
        MacUILib_printf("\n");
    }

    // Printing the game info
    if (!gamePtr->getPauseButtonStatus()) // if game is not paused
    {
        MacUILib_printf("Your Current Score is: %d\n", gamePtr->getScore());
        MacUILib_printf("Current Delay: %.2lf seconds\n", gamePtr->getDelay()/1000000 );

        MacUILib_printf("\n====Instructions====\n");
        MacUILib_printf("Click spaceBar to pause\n");
        MacUILib_printf("Click Esc key to exit the Game\n");
        MacUILib_printf("USE WASD KEYS TO MOVE YOUR SNAKE\n");
        MacUILib_printf("Press = to increase the Game Speed (up to 0.1 seconds).\n");
        MacUILib_printf("Press - to decrease the Game Speed (down to 0.5 seconds).\n");
        MacUILib_printf("The Special Fruit is: %2s\n",foodPtr->specialFruitSymbol());
        MacUILib_printf("Eat the food items on the board to score. Eating a special fruit grants 5 Points instead of 1!!!!\nTry not to run into yourself, or you lose >:(\n");
    }
    else //print game paused message, and corresponding instructions
    {
        MacUILib_printf("====The Game is Paused====\n");
        MacUILib_printf("Click spaceBar to play\n");
        MacUILib_printf("Click Esc key to exit the Game\n");
    }
    //printing losing info
    if (gamePtr->getLoseFlagStatus()) // getting lose flag means self collision
    {
        MacUILib_printf("\n====End of Game Message====\n");
        MacUILib_printf("You... you tried to eat yourself? Time to get glasses.\n");
    }      
    else if (gamePtr->getExitFlagStatus() && !gamePtr->getLoseFlagStatus()) // getting exist flag means esc key pressed
    {
        MacUILib_printf("\n====End of Game Message====\n");
        MacUILib_printf("Giving up so soon? No Game No Life.\n");
    }
}

void LoopDelay(void)
{
    MacUILib_Delay(gamePtr->getDelay()); //get delay from GameMechs
}

void CleanUp(void)
{
    delete playerPtr;
    delete gamePtr;
    delete foodPtr;
    MacUILib_uninit();
}




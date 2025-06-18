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

#define DELAY_CONST 100000

GameMechs* game; //game mechanism object
Player *player1; //player object
Food *foodItem; //food item project


void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);



int main(void)
{
    Initialize();
    while(game->getExitFlagStatus() == false )      //runs while exitFlag is false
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
    game = new GameMechs(30,15); //game object on heap
    foodItem = new Food(10,30,15);   //food object on the heap
    player1 = new Player(game , foodItem); //player and game object interactiom and on heap
    
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8); // Enable UTF-8 output on Windows
    #endif
}

void GetInput(void)
{
    if(MacUILib_hasChar()==true)   ///if there in input from the player input in game object is set
    {
        game->setInput(MacUILib_getChar());
    } 
}

void RunLogic(void)  
{
    player1->updatePlayerDir();  //updates the player directiom
    if(game->getPauseButtonStatus()==false)
    {
        player1->movePlayer();  //moving player directiom while the game is not pause
        if( game->getLoseFlagStatus() == true)
        {
            game->setExitTrue();   
        }  
    }    
}

void DrawScreen(void)
{

    MacUILib_clearScreen();

    game->clearBoard();  //clear game board
    game->placeBoundaryOnBoard('#'); //put boundary around board
    
  
    for (int l = 0; l < foodItem->getNumberOfItems(); l++)   //put the food items in the board
    {
        objPos foodPos = foodItem->getFoodPos().getElement(l);
        const char* fruit = foodItem->getfruit(foodPos.symbol);
        game->placeFoodOnBoard(foodPos, fruit);       
    }
  
    game->placeSnakeOnBoard(player1->getPlayerPos());   //place the snake on the board

    char (&board)[200][200][8] = game->getBoard();    //get the board 

  
    for (int i = 0; i <game->getBoardSizeY(); i++)   // print the board
    {
        for (int j = 0; j < game->getBoardSizeX(); j++)
        {
            if (board[i][j][0] == '#')
            {
                MacUILib_printf(ANSI_COLOR_MAGENTA "%2s" ANSI_COLOR_RESET, board[i][j]);
            }         
            else
            {
                 MacUILib_printf(ANSI_COLOR_RED "%2s" ANSI_COLOR_RESET, board[i][j]);
            }        
        }
        MacUILib_printf("\n");
    }

    // Printing the game info
    
    if (game->getPauseButtonStatus() == false)
    {
        MacUILib_printf("The Special Fruit is: %2s\n",foodItem->specialFruitSymbol());
        MacUILib_printf("Your Current Score is: %d\n", game->getScore());
        MacUILib_printf("Click spaceBar to pause\n");
        MacUILib_printf("Click Esc key to exit the Game\n");
        MacUILib_printf("USE WASD KEYS TO MOVE YOUR SNAKE\n");
        MacUILib_printf("Hit the food items on the board to score .If you hit a special fruit your score gst incresed by 5 Points!!!!But of you run to yourself you loose: (\n");
    }
    else
    {
        MacUILib_printf("The Game is Paused\n");
        MacUILib_printf("Click spaceBar to play\n");
        MacUILib_printf("Click Esc key to exit the Game\n");
    }
    //printing losing info
    if (game->getLoseFlagStatus() == true)
    {
        MacUILib_printf("You Lost\n");
    }      
    else if (game->getExitFlagStatus() == true && game->getLoseFlagStatus() == false)
    {
        MacUILib_printf("Leaving so soon :(\n");
    }
        
}

void LoopDelay(void)
{
    MacUILib_Delay(100000);
}

void CleanUp(void)
{
   
    delete player1;
    delete game;
    delete foodItem;
    MacUILib_uninit();
}




#include "Player.h"
#include "MacUILib.h"
#include "objPosArrayList.h"
#include <iostream>
#include <string>

#define ANSI_COLOR_RED      "\x1b[31m"
#define ANSI_COLOR_RESET    "\x1b[0m"
#define ANSI_COLOR_MAGENTA  "\x1b[35m"
#define ANSI_COLOR_BLUE     "\x1b[34m"
#define ANSI_COLOR_GREEN    "\x1b[32m"

Player::Player(GameMechs* thisGMRef,Food* foodObject)
{
    mainGameMechsRef = thisGMRef;   ///reference to gamemechanics
    foodObj = foodObject; // reference to food object
    myDir = STOP;

    playerPos = new objPosArrayList(200); //array on the heap
 
    snake_segment.pos->x=(mainGameMechsRef->getBoardSizeX())/2;
    snake_segment.pos->y=(mainGameMechsRef->getBoardSizeY())/2;
    snake_segment.symbol= '@';

    playerPos->insertHead(snake_segment); //insert head
    foodObj->generateFood(getPlayerPos());
    
}

Player::~Player()
{
    delete playerPos;
    // delete any heap members here
}

objPosArrayList Player::getPlayerPos() const     // Upgrade this in Iteration 3.
{
    // return the reference to the playerPos arrray list
    return *playerPos;
}

void Player::updatePlayerDir()
{
    // Essentially PPA3 input processing logic 
    char input = mainGameMechsRef->getInput(); //getting the input 
    if(input!=0)
    {
        switch(input)
        {
            case 27: //exiting without loosing
                mainGameMechsRef->setExitTrue();
                break;

            case ' ': //pause button
                mainGameMechsRef->togglePauseButton();
                break;

            case 'W': //going UP
            case 'w':
                if(myDir!=DOWN)
                {
                    myDir=UP;
                }
                break;
             
            case 'A': //going LEFT
            case 'a':
                if(myDir!=RIGHT)
                {
                    myDir=LEFT;
                }
                break;

            case 'S': //going RIGHT
            case 's':
                if(myDir!=UP)
                {
                    myDir=DOWN;
                 }
                break;

            case 'D': //going down
            case 'd':
                if(myDir!=LEFT)
                {
                    myDir=RIGHT;
                }
                break;
            case '=':
                mainGameMechsRef->incrementSpeed();
                break;
            case '-':
                mainGameMechsRef->decrementSpeed();
                break;
    
            default: //default
                break;
             
        }
        mainGameMechsRef->clearInput();
    }         
}

void Player::movePlayer()
{
    // Essentially PPA3 Finite State Machine (FSM) logic
    switch (myDir)  //updating snake position and wrapping around the border
    {
        case LEFT: //warp to right
            if (--snake_segment.pos->x == 0)
            snake_segment.pos->x = mainGameMechsRef->getBoardSizeX() - 2;
            break;
        case RIGHT: //wrap to left
            if (++snake_segment.pos->x == mainGameMechsRef->getBoardSizeX() - 1)
                snake_segment.pos->x = 1;
            break;
        case UP:    //waro to bottom
            if (--snake_segment.pos->y == 0)
                snake_segment.pos->y = mainGameMechsRef->getBoardSizeY() - 2;
            break;
        case DOWN:  //wrap to top
            if (++snake_segment.pos->y == mainGameMechsRef->getBoardSizeY() - 1)
                snake_segment.pos->y = 1;
            break;
        default:
            break;
    }

    playerPos->insertHead(snake_segment); //inserting head 

    if (!collisionLogic()) // if there is no collision remove tail and if there is collision dont remove tail
    {
        playerPos->removeTail();
    }
    snakedieCondition(); //snake eating itself condition
}    

bool Player:: collisionLogic()   ///collision with the food particles
{
    for(int l=0 ; l< foodObj->getNumberOfItems();l++)
    {
        if(foodObj->getFoodPos().getElement(l).pos->x == getPlayerPos().getHeadElement().pos->x &&  foodObj->getFoodPos().getElement(l).pos->y == getPlayerPos().getHeadElement().pos->y )
        {
            scoreLogic(foodObj->getFoodPos().getElement(l).symbol);
            foodObj->generateFood(getPlayerPos());
            return true; 
        }                   
    }
    return false;
}
   
void Player::scoreLogic(char foodObject) // score logic when colliding with a food 
{
    if(foodObject == foodObj->specialFruit()) //when it collides with a special fruit 
    {
        playerPos->removeTail(); //doesnt make the snak elong if collides with special fruit
        mainGameMechsRef->incrementSpecialScore();  //it increments 5 points
    }
    else
    {
        mainGameMechsRef->incrementScore();  // it increments 1 point
    }  
}

void Player::snakedieCondition() //it checks for snake eating itself condition
{
    for (int i =0 ; i < playerPos->getSize() ;i++) 
    {
        for (int j = i+1 ; j< playerPos->getSize();j++)
        {
            if(playerPos->getElement(i).pos->x == playerPos->getElement(j).pos->x && playerPos->getElement(i).pos->y == playerPos->getElement(j).pos->y)
            {
                mainGameMechsRef->setLoseFlag();
            }
        }
    }
}





// Definitions of more methods to be added here as required
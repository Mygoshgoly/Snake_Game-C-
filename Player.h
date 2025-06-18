#ifndef PLAYER_H
#define PLAYER_H

#include "GameMechs.h"
#include "Food.h"
#include "objPos.h"
#include "objPosArrayList.h"

class Player
{
    // Construct the remaining declaration from the project manual.

    // Only some sample members are included here

    // You will include more data members and member functions to complete your design.

    
    public:
    objPos snake_segment;  
        enum Dir {UP, DOWN, LEFT, RIGHT, STOP};  // This is the direction state

        Player(GameMechs* thisGMRef ,Food* foodObject);
        ~Player();

        objPosArrayList getPlayerPos() const; // Upgrade this in Iteration 3.       
        void updatePlayerDir();
        void movePlayer();
        bool collisionLogic();
        void snakedieCondition();
        void scoreLogic(char foodObject);

        // More methods to be added here as required

    private:
        objPosArrayList* playerPos; // Upgrade this in Iteration 3. 
        Food* foodObj;
            
        enum Dir myDir;

        // Need a reference to the Main Game Mechanisms
        GameMechs* mainGameMechsRef;
};

#endif
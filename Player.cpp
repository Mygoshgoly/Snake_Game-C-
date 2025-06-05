#include "Player.h"


Player::Player(GameMechs* thisGMRef)
{
    mainGameMechsRef = thisGMRef;
    myDir = STOP;

    // more actions to be included here as seen needed
}


Player::~Player()
{
    // delete any heap members here
}

objPos Player::getPlayerPos() const     // Upgrade this in Iteration 3.
{
    // return the reference to the playerPos arrray list
}

void Player::updatePlayerDir()
{
        // Essentially PPA3 input processing logic          
}

void Player::movePlayer()
{
    // Essentially PPA3 Finite State Machine (FSM) logic
}

// Definitions of more methods to be added here as required
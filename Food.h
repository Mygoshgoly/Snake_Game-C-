#ifndef FOOD_H
#define FOOD_H

#include <cstdlib>
#include <time.h>

#include "objPos.h"
#include "objPosArrayList.h"
#include "GameMechs.h"

using namespace std;

class Food
{
    private:
        objPos foodPos;
        objPosArrayList* foodArray ;
        GameMechs* GameMechsRef;
        
        int number_of_food_items;

    public:
        Food(GameMechs* GMRef);
        Food(int number_of_food_item, GameMechs* GMRef);
        ~Food();
        void generateFood(objPosArrayList blockOff);
       
        objPosArrayList getFoodPos() const;
        char specialFruit() ;
        const char* getfruit(char symbol) const;
        const char* specialFruitSymbol();
        int getNumberOfItems();
};
#endif
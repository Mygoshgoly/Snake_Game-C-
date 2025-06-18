#ifndef FOOD_H
#define FOOD_H

#include <cstdlib>
#include <time.h>

#include "objPos.h"
#include "objPosArrayList.h"

using namespace std;

class Food
{
    private:
        objPos foodPos;
        objPosArrayList* foodArray ;

        int number_of_food_items;

        int boardX;
        int BoardY;
       
    public:
        Food();
        Food(int number_of_food_items, int boardlengthX,int boardlengthY);
        ~Food();
        void generateFood(objPosArrayList blockOff);
       
        objPosArrayList getFoodPos() const;
        char specialFruit() ;
        const char* getfruit(char symbol) const;
        const char* specialFruitSymbol();
        int getNumberOfItems();
};
#endif
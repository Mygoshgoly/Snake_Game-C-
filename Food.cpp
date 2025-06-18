#include <time.h>
// [TODO] Import the required library for rand() and srand()
#include <stdlib.h>
// [TODO] Import the required library for accessing the current time - for seeding random number generation
#include "Food.h"
#include "objPosArrayList.h"

Food::Food()
{
    foodArray = new objPosArrayList();
    foodPos.pos->x=0;
    foodPos.pos->y=0;
    foodPos.symbol=0;
    number_of_food_items=5;

    boardX=20;
    BoardY=10;
     
 
    srand(time(nullptr));
}
Food::Food(int number_of_food_item,int boardlengthX,int boardlengthY)
{
    foodArray = new objPosArrayList();
    foodPos.pos->x=0;
    foodPos.pos->y=0;
    foodPos.symbol=0;
    number_of_food_items=number_of_food_item;

    boardX=boardlengthX;
    BoardY=boardlengthY;
    
    
    srand(time(nullptr));
}

Food::~Food()
{
    delete foodArray;
   
}
void Food::generateFood(objPosArrayList blockOff)
{
    delete foodArray;
    foodArray = new objPosArrayList();

    for (int i =0 ; i < number_of_food_items ;i++)
    {
        int xpos, ypos ,done=0;
        while(done==0)
        {
            done =1;
            xpos = 1+rand()%(boardX-2);
            ypos = 1+rand()%(BoardY-2);
                
            for(int n =0; n < blockOff.getSize() ; n++)
            {
                if(xpos == blockOff.getElement(n).pos->x && ypos ==blockOff.getElement(n).pos->y)
                {
                    done=0;
                }
            }
            for (int j =0; j < i;j++)
            {
                if((xpos  == foodArray->getElement(j).pos->x && ypos  == foodArray->getElement(j).pos->y))
                {
                    done =0;      
                }
            }
            if(done)
            {
                foodPos.pos->x=xpos;
                foodPos.pos->y=ypos;;
                foodArray->insertTail(foodPos);
            }
            if(i == 0 || i==1)
            {
                foodPos.symbol='A';
            } 
            else {
            
                foodPos.symbol = 'B';
            }
            
        }
    }
}

objPosArrayList Food:: getFoodPos() const
{
    return *foodArray;
}
char Food::specialFruit() 
{
    return 'A';
}
const char* Food::specialFruitSymbol() 
{
    return getfruit('A');
}

const char* Food::getfruit(char symbol) const
{
    if (symbol == 'A')
    {
        return "🍊";
    }
    else 
    {
        return "🍋";
    }
}
int Food::getNumberOfItems()
{
    return number_of_food_items;
}


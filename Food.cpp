#include <time.h>
// [TODO] Import the required library for rand() and srand()
#include <stdlib.h>
// [TODO] Import the required library for accessing the current time - for seeding random number generation
#include "Food.h"
#include "objPosArrayList.h"

Food::Food(GameMechs* GMRef) // constructor
{
    GameMechsRef = GMRef; // store reference to GameMechs to access it
    foodArray = new objPosArrayList(); //Allocate memory on the heap to store a list of food pos
    //food pos initialization
    foodPos.pos->x=0; 
    foodPos.pos->y=0;
    foodPos.symbol=0;

    number_of_food_items= 5;
    srand(time(nullptr)); //seed the random number generator for food placement
}
Food::Food(int number_of_food_item, GameMechs* GMRef) // special constructor
{
    GameMechsRef = GMRef;   // store reference to GameMechs to access it
    foodArray = new objPosArrayList();  //Allocate memory on the heap to store a list of food pos
    //food pos initialization
    foodPos.pos->x=0;
    foodPos.pos->y=0;
    foodPos.symbol=0;

    number_of_food_items=number_of_food_item; //set number of food items on board

    srand(time(nullptr));//seed the random number generator for food placement
}

Food::~Food() //destructor
{
    delete foodArray;
   
}
void Food::generateFood(objPosArrayList blockOff)
{
    //old foodArray deleted so new ones can be generated
    delete foodArray;
    foodArray = new objPosArrayList();

    //Keep generating random position until a valid, unoccupied one is found
    for (int i =0 ; i < number_of_food_items ;i++)
    {
        int xpos, ypos;
        bool done = false;
        while(!done)
        {
            done =1;
            //Generate random position within borders
            xpos = 1+rand()%(GameMechsRef->getBoardSizeX()-2);
            ypos = 1+rand()%(GameMechsRef->getBoardSizeY()-2);
            //check for collision with blocked positions (player body)
            for(int n =0; n < blockOff.getSize() ; n++)
            {
                if(xpos == blockOff.getElement(n).pos->x && ypos ==blockOff.getElement(n).pos->y)
                {
                    done=false; //try generation again if collision occurs
                    break;
                }
            }
            //check for collision with already-placed food items
            for (int j =0; j < i;j++)
            {
                if((xpos  == foodArray->getElement(j).pos->x && ypos  == foodArray->getElement(j).pos->y))
                {
                    done = false;   //try generate again if collision occurs
                    break;
                }
            }
            //if posiiton is valid, place food and assign symbol
            if(done)
            {
                foodPos.pos->x=xpos;
                foodPos.pos->y=ypos;;
                foodArray->insertTail(foodPos);
            }
            // mark the first two index food items as special, rest as regular fruits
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


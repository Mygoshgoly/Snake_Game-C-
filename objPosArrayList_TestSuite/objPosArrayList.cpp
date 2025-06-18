#include "objPosArrayList.h"
#include "objPos.h"
#include <iostream>
using  namespace std;

// Check lecture contents on general purpose array list construction.
// We have constructed an Integer Array List in class live coding (Topic 13).
// Start with what we have done in class and modify it to support objPos Array List construction.

objPosArrayList::objPosArrayList()
{
        listSize=0;
        arrayCapacity=ARRAY_MAX_CAP;
        aList= new objPos[arrayCapacity];
    
}

objPosArrayList::~objPosArrayList()
{
    delete[] aList;

}

int objPosArrayList::getSize() const
{
    return listSize;

}

void objPosArrayList::insertHead(objPos thisPos)
{
    if(arrayCapacity==listSize)
    {
        cout<<"Array is full"<<endl;
        return;
    }
    
    for(int i = listSize ;i>0 ; i--)
    {
        aList[i]=aList[i-1];
    }
    aList[0] = thisPos;
    listSize++;
    
}

void objPosArrayList::insertTail(objPos thisPos)
{
    if(arrayCapacity==listSize)
    {
        cout<<"Array is full"<<endl;
        return;
    }
    aList[listSize++]=thisPos;
    
}

void objPosArrayList::removeHead()
{

    if(listSize==0)
    {
        cout<<"array is empty"<<endl;
        return;
    }
    for(int i =0 ; i<listSize;i++)
    {
        aList[i]=aList[i+1];
    }
    listSize--;

    
}

void objPosArrayList::removeTail()
{
    if(listSize==0)
    {
        cout<<"array is empty"<<endl;
        return;
    }
    listSize--;
    
}

objPos objPosArrayList::getHeadElement() const
{
  
    return aList[0];    
    
}

objPos objPosArrayList::getTailElement() const
{
    return aList[listSize-1];
    
}

objPos objPosArrayList::getElement(int index) const
{
    if(index<0 || index >=listSize)
    {
        cout<<"You have given bad index"<<endl;
            
    }
     return aList[index];

    
}
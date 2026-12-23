#include "objPosArrayList.hpp"

#include <stdexcept>

// Check lecture contents on general purpose array list construction, 
// and modify it to support objPos array list construction.

objPosArrayList::objPosArrayList()
{
    listSize = 0;
    arrayCapacity = ARRAY_MAX_CAP;
    aList = new objPos[arrayCapacity];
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
    if (listSize >= arrayCapacity)
    {
        throw std::overflow_error("List is at maximum capacity.");
    }

    for (int i = listSize; i > 0; i--)
    {
        aList[i] = aList[i - 1];
    }

    aList[0] = thisPos;
    listSize++;
}

void objPosArrayList::insertTail(objPos thisPos)
{
    if (listSize >= arrayCapacity)
    {
        throw std::overflow_error("List is at maximum capacity.");
    }

    aList[listSize] = thisPos;
    listSize++;
}

objPos objPosArrayList::removeHead()
{
    if (listSize <= 0)
    {
        throw std::underflow_error("Cannot remove from an empty list.");
    }

    objPos removed = aList[0];

    for (int i = 0; i < listSize - 1; i++)
    {
        aList[i] = aList[i + 1];
    }

    listSize--;
    return removed;
}

objPos objPosArrayList::removeTail()
{
    if (listSize <= 0)
    {
        throw std::underflow_error("Cannot remove from an empty list.");
    }

    listSize--; // lazy delete 
    return aList[listSize];
}

objPos objPosArrayList::getHeadElement() const
{
    if (listSize <= 0)
    {
        throw std::out_of_range("List is empty.");
    }

    return aList[0];
}

objPos objPosArrayList::getTailElement() const
{
    if (listSize <= 0)
    {
        throw std::out_of_range("List is empty.");
    }

    return aList[listSize - 1];
}


objPos objPosArrayList::getElement(int index) const
{
    if (index < 0 || index >= arrayCapacity)
    {
        throw std::out_of_range("Index out of bounds.");
    }

    return aList[index];
}
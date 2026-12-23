#include "objPos.hpp"


objPos::objPos()
{
    x = 0;
    y = 0;
    symLength = 0; // indicating invalid objPos
    symbol = 0; //NULL
}

objPos::objPos(int xPos, int yPos, int symLength, const char* sym) // "wVw" = [w,V,w,\0] 
{   
    this->x = xPos;
    this->y = yPos;
    this->symLength = symLength;

    this->symbol = new char[symLength + 1]; // Allocate memory for the symbol 3 + 1 for null character 
    for(int i = 0; i < symLength; i++)
    {
        this->symbol[i] = sym[i];
    }
    this->symbol[symLength] = '\0';
}

// Respect the rule of six / minimum four
// [TODO] Implement the missing special member functions to meet the minimum four rule


// ------------------------------------------------------------

objPos::~objPos()
{
    delete[] symbol; // since char* symbol is an array [uVu]
}


objPos::objPos(const objPos &other) // copy constructor  objPos a1 = a2 or objPos* a1 = new objpos(a2) 
{
    this->x = other.x; // this = &a1   other = a2 
    this->y = other.y;
    this->symLength = other.symLength;

    if (other.symbol != nullptr && this->symLength > 0)  // if its not default constructor 
    {
        this->symbol = new char[this->symLength + 1];
        for (int i = 0; i < this->symLength; i++)
        {
            this->symbol[i] = other.symbol[i];
        }
        this->symbol[this->symLength] = '\0';
    } 
    else
    {
        this->symbol = nullptr;
    }

    // NOTES -> cannot use a pointer since that would require memory adress, and 
}


objPos& objPos::operator=(const objPos &other) // return type is by reference for chained assignments 
{
    if (this != &other) // so we dont wipe out out own memory then try to copy garbage
    {
        delete[] this->symbol; 

        this->x = other.x;
        this->y = other.y;
        this->symLength = other.symLength;

        if (other.symbol != nullptr && this->symLength > 0)
        {
            this->symbol = new char[this->symLength + 1];   // deep copy so we dont just point to same thing 
            for (int i = 0; i < this->symLength; i++)
            {
                this->symbol[i] = other.symbol[i];
            }
            this->symbol[this->symLength] = '\0';
        }
        else
        {
            this->symbol = nullptr; // same as default 
        }
    }
    return *this;
}

  
int objPos::getSymLength() const
{
    return this->symLength;
}

// -----------------------------------------------------------------


void objPos::setObjPos(objPos o)
{
    this->x = o.x;
    this->y = o.y;
    this->symLength = o.symLength;
    delete[] symbol; // Free existing memory
    symbol = new char[symLength + 1];
    for(int i = 0; i < symLength; i++)
    {
        symbol[i] = o.symbol[i];
    }
    symbol[symLength] = '\0';
}

void objPos::setObjPos(int xPos, int yPos, int symLength, const char* sym)
{
    this->x = xPos;
    this->y = yPos;
    this->symLength = symLength;
    delete[] symbol; // Free existing memory
    symbol = new char[symLength + 1];
    for(int i = 0; i < symLength; i++)
    {
        symbol[i] = sym[i];
    }
    symbol[symLength] = '\0';
}

objPos objPos::getObjPos() const
{
    objPos returnPos;
    returnPos.x = x;
    returnPos.y = y;
    returnPos.symLength = symLength;
    returnPos.symbol = new char[symLength + 1];
    for(int i = 0; i < symLength; i++) /// deep copy!!
    {
        returnPos.symbol[i] = symbol[i];
    }
    returnPos.symbol[symLength] = '\0';
    return returnPos;
}

int objPos::getX() const
{
    return x;
}

int objPos::getY() const
{
    return y;
}

void objPos::setX(int xPos)
{
    x = xPos;
}

void objPos::setY(int yPos)
{
    y = yPos;
}

char* objPos::getSymbol() const
{
    char* returnSymbol = new char[symLength + 1];
    for(int i = 0; i < symLength; i++)
    {
        returnSymbol[i] = symbol[i];
    }
    returnSymbol[symLength] = '\0';
    return returnSymbol;
}


bool objPos::isPosEqual(const objPos* refPos) const
{
    return (refPos->x == this->x && refPos->y == this->y);
}


char* objPos::getSymbolIfPosEqual(const objPos* refPos) const
{
    if(isPosEqual(refPos))
    {
        char* returnSymbol = new char[symLength + 1];
        for(int i = 0; i < symLength; i++)
        {
            returnSymbol[i] = symbol[i];
        }
        returnSymbol[symLength] = '\0';
        return returnSymbol;
    }
    else
        return 0;
}

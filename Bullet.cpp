#include "Bullet.hpp"

Bullet::Bullet()
{
    pos = new objPos();
    mainGameMechsRef = nullptr;
}

Bullet::Bullet(GameMechs* gm, int xPos, int yPos)
{
    mainGameMechsRef = gm;
    pos = new objPos(xPos, yPos, BULLET_SYMBOL_LENGTH, BULLET_SYMBOL);
}

Bullet::~Bullet()
{
    delete pos;
}

Bullet::Bullet(int xPos, int yPos)
{    
    pos = new objPos(xPos, yPos, BULLET_SYMBOL_LENGTH, BULLET_SYMBOL);
    mainGameMechsRef = nullptr;
}


void Bullet::move(int dy)
{
    undraw();
    pos->setY(pos->getY() + dy);
}

void Bullet::draw()
{
    char** board = mainGameMechsRef->getGameBoardRef();
    char* sym = pos->getSymbol();
    int x = pos->getX();
    int y = pos->getY();

    if (y >= 0 && y < DIMY)
    {
        board[y][x] = sym[0];
    }

    delete[] sym;
}

void Bullet::undraw()
{
    char** board = mainGameMechsRef->getGameBoardRef();
    int x = pos->getX();
    int y = pos->getY();

    if (y >= 0 && y < DIMY)
    {
        board[y][x] = ' ';
    }
}

// new method 
int Bullet::getY() const
{
    return pos->getY();
} 

int Bullet::getX() const
{
    return pos->getX();
}
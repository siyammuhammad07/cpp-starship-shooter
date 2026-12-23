#include "Enemy.hpp"
#include <cstdlib>

Enemy::Enemy()
{  
    pos = new objPos();
    mainGameMechsRef = nullptr;
    speed = 1;
    moveCounter = 0;
    explosionBucketRef = nullptr;
    maxExplosions = 0;
}

Enemy::~Enemy()
{
    delete pos;
}

Enemy::Enemy(GameMechs* gm, int xPos, int yPos)
{
    mainGameMechsRef = gm;
    pos = new objPos(xPos, yPos, ENEMY_SYMBOL_LENGTH, ENEMY_SYMBOL);
    speed = (rand() % 3) + 1;
    moveCounter = 0;
    explosionBucketRef = nullptr;
    maxExplosions = 0;
}


Enemy::Enemy(GameMechs* gm, int xPos, int yPos, Explosion** expBucket, int maxExp)
{
    mainGameMechsRef = gm;
    pos = new objPos(xPos, yPos, ENEMY_SYMBOL_LENGTH, ENEMY_SYMBOL);
    speed = (rand() % 3) + 1;
    moveCounter = 0;
    explosionBucketRef = expBucket;
    maxExplosions = maxExp;
}


Enemy::Enemy(int xPos, int yPos)
{
    pos = new objPos(xPos, yPos, ENEMY_SYMBOL_LENGTH, ENEMY_SYMBOL);
    mainGameMechsRef = nullptr;
    speed = 1;
    moveCounter = 0;
    explosionBucketRef = nullptr;
    maxExplosions = 0;
}

void Enemy::move()
{    
    moveCounter++;
    if (moveCounter >= speed)
    {
        moveCounter = 0;
        undraw();
        pos->setY(pos->getY() + 1);
    }
}

void Enemy::draw()
{
    char** board = mainGameMechsRef->getGameBoardRef();
    char* sym = pos->getSymbol();
    int x = pos->getX();
    int y = pos->getY();

    if (y >= 0 && y < DIMY)
    {
        board[y][x - 1] = sym[0];
        board[y][x]     = sym[1];
        board[y][x + 1] = sym[2];
    }

    delete[] sym;
}

void Enemy::undraw()
{
    char** board = mainGameMechsRef->getGameBoardRef();
    int x = pos->getX();
    int y = pos->getY();

    if (y >= 0 && y < DIMY)
    {
        board[y][x - 1] = ' ';
        board[y][x]     = ' ';
        board[y][x + 1] = ' ';
    }
}


//-------------------------------

int Enemy::getY() const
{
    return pos->getY();
}

int Enemy::getX() const
{
    return pos->getX();
}


void Enemy::shotDestroyed()
{
    undraw();
    if (mainGameMechsRef != nullptr)
    {
        mainGameMechsRef->increaseScore(1);
    }

    if (explosionBucketRef != nullptr)
    {
        for (int i = 0; i < maxExplosions; i++)
        {
            if (explosionBucketRef[i] == nullptr)
            {
                explosionBucketRef[i] = new Explosion(pos->getX(), pos->getY(), mainGameMechsRef);
                break;
            }
        }
    }
}
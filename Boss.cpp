#include "Boss.hpp"
#include <cstdlib>

Boss::Boss()
{
    mainGameMechsRef = nullptr;
    explosionBucketRef = nullptr;
    maxExplosions = 0;
    speed = 1;
    moveCounter = 0;
    moveDir = 1;

    myBodyList = new objPosArrayList();
}

Boss::Boss(GameMechs* gm, int xPos, int yPos, Explosion** expBucket, int maxExp)
{
    mainGameMechsRef = gm;
    explosionBucketRef = expBucket;
    maxExplosions = maxExp;
    speed = (rand() % 2) + 1; // Random movement speed (1 or 2)
    moveCounter = 0;
    moveDir = (rand() % 2 == 0) ? 1 : -1;

    myBodyList = new objPosArrayList();

    // Insert all 30 segments at the SAME randomized starting (x, y) position
    for (int i = 0; i < BOSS_DEFAULT_LENGTH; i++)
    {
        if (i == 0)
        {
            myBodyList->insertTail(objPos(xPos, yPos, 1, BOSS_HEAD_SYMBOL));
        }
        else
        {
            myBodyList->insertTail(objPos(xPos, yPos, 1, BOSS_SEGMENT_SYMBOL));
        }
    }
}

Boss::~Boss()
{
    undraw();
    delete myBodyList;
}

void Boss::move()
{
    if (myBodyList == nullptr || myBodyList->getSize() <= 0) return;

    moveCounter++;
    if (moveCounter >= speed)
    {
        moveCounter = 0;
        undraw();

        objPos currentHead = myBodyList->getHeadElement();
        int nextX = currentHead.getX() + moveDir;
        int nextY = currentHead.getY();

        // When hitting left/right boundaries, step 1 row down and reverse x-direction
        if (nextX < 0 || nextX >= DIMX)
        {
            nextX = currentHead.getX();
            nextY = currentHead.getY() + 1;
            moveDir = -moveDir;

            // Wrap back to top row if boss reaches the bottom edge
            if (nextY >= DIMY)
            {
                nextY = 0;
            }
        }

        // Convert old head symbol to body segment symbol before inserting new head
        if (myBodyList->getSize() > 0)
        {
            objPos oldHead = myBodyList->removeHead();
            myBodyList->insertHead(objPos(oldHead.getX(), oldHead.getY(), 1, BOSS_SEGMENT_SYMBOL));
        }

        // Snake movement: insert new head at target coordinate and remove tail
        myBodyList->insertHead(objPos(nextX, nextY, 1, BOSS_HEAD_SYMBOL));
        myBodyList->removeTail();
    }
}




void Boss::draw()
{
    if (mainGameMechsRef == nullptr || myBodyList == nullptr) return;

    char** board = mainGameMechsRef->getGameBoardRef();
    int size = myBodyList->getSize();

    // Draw from tail to head so the head '@' stays visible on top of overlapping segments
    for (int i = size - 1; i >= 0; i--)
    {
        objPos seg = myBodyList->getElement(i);
        int x = seg.getX();
        int y = seg.getY();

        if (y >= 0 && y < DIMY && x >= 0 && x < DIMX)
        {
            char* sym = seg.getSymbol();
            board[y][x] = sym[0];
            delete[] sym;
        }
    }
}

void Boss::undraw()
{
    if (mainGameMechsRef == nullptr || myBodyList == nullptr) return;

    char** board = mainGameMechsRef->getGameBoardRef();
    int size = myBodyList->getSize();

    for (int i = 0; i < size; i++)
    {
        objPos seg = myBodyList->getElement(i);
        int x = seg.getX();
        int y = seg.getY();

        if (y >= 0 && y < DIMY && x >= 0 && x < DIMX)
        {
            board[y][x] = ' ';
        }
    }
}

void Boss::shotDestroyed()
{
    if (myBodyList == nullptr || myBodyList->getSize() <= 0) return;

    undraw();

    // Remove the head segment and spawn an Explosion at its position
    objPos hitHead = myBodyList->removeHead();

    if (explosionBucketRef != nullptr)
    {
        for (int i = 0; i < maxExplosions; i++)
        {
            if (explosionBucketRef[i] == nullptr)
            {
                explosionBucketRef[i] = new Explosion(hitHead.getX(), hitHead.getY(), mainGameMechsRef);
                break;
            }
        }
    }

    // If segments remain, promote the new front segment to the head symbol '@'
    if (myBodyList->getSize() > 0)
    {
        objPos newHead = myBodyList->removeHead();
        myBodyList->insertHead(objPos(newHead.getX(), newHead.getY(), 1, BOSS_HEAD_SYMBOL));
    }
    else if (mainGameMechsRef != nullptr)
    {
        // Award 50 points when the Boss is completely destroyed
        mainGameMechsRef->increaseScore(50);
    }
}

bool Boss::isDestroyed() const
{
    return (myBodyList == nullptr || myBodyList->getSize() <= 0);
}

objPos Boss::getHeadPos() const
{
    if (myBodyList != nullptr && myBodyList->getSize() > 0)
    {
        return myBodyList->getHeadElement();
    }
    return objPos(-1, -1, 1, " ");
}

bool Boss::checkPlayerCollision(int px, int py) const
{
    if (myBodyList == nullptr) return false;

    int size = myBodyList->getSize();
    for (int i = 0; i < size; i++)
    {
        objPos seg = myBodyList->getElement(i);
        int sx = seg.getX();
        int sy = seg.getY();

        // Player '<H>' spans columns px - 1, px, and px + 1 on row py
        if (sy == py && (sx >= px - 1 && sx <= px + 1))
        {
            return true;
        }
    }
    return false;
}


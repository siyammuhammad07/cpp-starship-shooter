#include "Player.hpp"

Player::Player() 
{
    pos = new objPos();
    mainGameMechsRef = nullptr;
    bulletBucketRef = nullptr;
    maxBullets = 0;
    enemyBucketRef = nullptr;
    maxEnemies = 0;
}

Player::~Player() 
{
    delete pos;
}

Player::Player(int xPos, int yPos) 
{  
    pos = new objPos(xPos, yPos, PLAYER_SYMBOL_LENGTH, PLAYER_SYMBOL);
    mainGameMechsRef = nullptr;
    bulletBucketRef = nullptr;
    maxBullets = 0;
    enemyBucketRef = nullptr;
    maxEnemies = 0;
}

Player::Player(GameMechs* gm)
{
    mainGameMechsRef = gm;
    pos = new objPos(14, 13, PLAYER_SYMBOL_LENGTH, PLAYER_SYMBOL);
    bulletBucketRef = nullptr;
    maxBullets = 0;
    enemyBucketRef = nullptr;
    maxEnemies = 0;
}

Player::Player(GameMechs* gm, Bullet** bBucket, int maxB, Enemy** eBucket, int maxE)
{
    mainGameMechsRef = gm;
    pos = new objPos(14, 13, PLAYER_SYMBOL_LENGTH, PLAYER_SYMBOL);
    bulletBucketRef = bBucket;
    maxBullets = maxB;
    enemyBucketRef = eBucket;
    maxEnemies = maxE;
}

void Player::move(int dx) 
{
    int nextX = this->pos->getX() + dx;

    // Keep wings (nextX - 1 and nextX + 1) inside columns 0 to DIMX - 1
    if (nextX >= 1 && nextX <= (DIMX - 2))
    {
        undraw();
        pos->setX(nextX);
    }
}

void Player::shoot() 
{
    if (bulletBucketRef == nullptr) return;

    for (int i = 0; i < maxBullets; i++)
    {
        if (bulletBucketRef[i] == nullptr)
        {
            bulletBucketRef[i] = new Bullet(mainGameMechsRef, pos->getX(), pos->getY() - 1);
            break;
        }
    }
}

bool Player::checkCollision()
{
    if (enemyBucketRef == nullptr) return false;

    int px = pos->getX();
    int py = pos->getY();

    for (int i = 0; i < maxEnemies; i++)
    {
        if (enemyBucketRef[i] != nullptr)
        {
            int ex = enemyBucketRef[i]->getX();
            int ey = enemyBucketRef[i]->getY();

            // Both <H> and wVw are 3 characters wide (x - 1 to x + 1)
            if (ey == py && (ex >= px - 2 && ex <= px + 2))
            {
                mainGameMechsRef->setExitFlag();
                return true;
            }
        }
    }
    return false;
}


int Player::getX() const { return pos->getX(); }

int Player::getY() const { return pos->getY(); }

void Player::draw() 
{
    char** board = mainGameMechsRef->getGameBoardRef();
    char* sym = pos->getSymbol();
    int x = pos->getX();
    int y = pos->getY();

    board[y][x - 1] = sym[0];
    board[y][x]     = sym[1];
    board[y][x + 1] = sym[2];

    delete[] sym; // Free the temporary array allocated by getSymbol()
}

void Player::undraw() 
{
    char** board = mainGameMechsRef->getGameBoardRef();
    int x = pos->getX();
    int y = pos->getY();

    board[y][x - 1] = ' ';
    board[y][x]     = ' ';
    board[y][x + 1] = ' ';
}
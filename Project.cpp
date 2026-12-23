#include "MacUILib.hpp"
#include "objPos.hpp"
#include "GameMechs.hpp"
#include "Player.hpp"
#include "Bullet.hpp"
#include "Enemy.hpp"
#include "Explosion.hpp"
#include "Boss.hpp"

#include <time.h>
#include <cstdlib>  // Required in C++ for rand() and srand()

#define MAX_ENEMY 5
#define MAX_BULLET 5
#define MAX_EXPLOSION 5


using namespace std; // testing git pull

// In Project, you are required to use Array of Pointers for Bullet and Enemy
GameMechs* myGM;
Player* myPlayer;
Bullet** myBulletBucket;
Enemy** myEnemyBucket; 
Explosion** myExplosionBucket;
Boss* myBoss = nullptr;
int nextBossScore = 5;


void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);



int main(void)
{

    Initialize();

    while(myGM->getExitFlag() == false)  
    {
        GetInput();
        RunLogic();
        DrawScreen();
        LoopDelay();
    }

    CleanUp();

}


void Initialize(void)
{
    MacUILib_init();
    srand(time(NULL));  // Seed the random number generator
    myBoss = nullptr;
    nextBossScore = 20;

    myGM = new GameMechs();

    myExplosionBucket = new Explosion*[MAX_EXPLOSION];
    for (int i = 0; i < MAX_EXPLOSION; i++)
    {
        myExplosionBucket[i] = nullptr;
    }

    myEnemyBucket = new Enemy*[MAX_ENEMY];
    for (int i = 0; i < MAX_ENEMY; i++)
    { 
        int randX = (rand() % (DIMX - 2)) + 1;
        int randY = rand() % 5;
        myEnemyBucket[i] = new Enemy(myGM, randX, randY, myExplosionBucket, MAX_EXPLOSION);
    }

    myBulletBucket = new Bullet*[MAX_BULLET];
    for (int i = 0; i < MAX_BULLET; i++)
    {
        myBulletBucket[i] = nullptr;
    }

    myPlayer = new Player(myGM, myBulletBucket, MAX_BULLET, myEnemyBucket, MAX_ENEMY);

    MacUILib_clearScreen();
}

void GetInput(void)
{
    myGM->acquireInputChar();
}

void RunLogic(void)
{
    char input = myGM->getInputChar();

    if (input != 0)
    {
        if (input == 'X' || input == 'x')
        {
            myGM->setExitFlag();
        }
        else if (input == 'A' || input == 'a')
        {
            myPlayer->move(-1);
        }
        else if (input == 'D' || input == 'd')
        {
            myPlayer->move(1);
        }
        else if (input == ' ' || input == 'W' || input == 'w')
        {
            myPlayer->shoot();
        }

        myGM->clearInputChar();
    }
    
    // move bullet
    for (int i = 0; i < MAX_BULLET; i++)
    {
        if (myBulletBucket[i] != nullptr)
        {
            myBulletBucket[i]->move(-1);

            if (myBulletBucket[i]->getY() < 0)
            {
                delete myBulletBucket[i];
                myBulletBucket[i] = nullptr;
            }
        }
    }

    // move enemy 
    for (int i = 0; i < MAX_ENEMY; i++)
    {
        if (myEnemyBucket[i] != nullptr)
        {
            myEnemyBucket[i]->move();

            if (myEnemyBucket[i]->getY() >= DIMY)
            {
                delete myEnemyBucket[i];
                int randX = (rand() % (DIMX - 2)) + 1;
                int randY = rand() % 5;
                myEnemyBucket[i] = new Enemy(myGM, randX, randY, myExplosionBucket, MAX_EXPLOSION);
            }
        }
    }

    // bullet-enemy collision
    for (int i = 0; i < MAX_BULLET; i++)
    {
        if (myBulletBucket[i] != nullptr)
        {
            int bx = myBulletBucket[i]->getX();
            int by = myBulletBucket[i]->getY();

            for (int j = 0; j < MAX_ENEMY; j++)
            {
                if (myEnemyBucket[j] != nullptr)
                {
                    int ex = myEnemyBucket[j]->getX();
                    int ey = myEnemyBucket[j]->getY();

                    // wVw spans columns ex - 1, ex, and ex + 1 on row ey
                    if ((by == ey || by == ey - 1) && (bx >= ex - 1 && bx <= ex + 1))
                    {
                        myEnemyBucket[j]->shotDestroyed();
                        delete myEnemyBucket[j];
                        
                        int randX = (rand() % (DIMX - 2)) + 1;
                        int randY = rand() % 5;
                        myEnemyBucket[j] = new Enemy(myGM, randX, randY, myExplosionBucket, MAX_EXPLOSION);

                        delete myBulletBucket[i];
                        myBulletBucket[i] = nullptr;
                        break; // Stop checking this bullet since it was just destroyed
                    }
                }
            }
        }
    }

    for (int i = 0; i < MAX_EXPLOSION; i++)
    {
        if (myExplosionBucket[i] != nullptr)
        {
            myExplosionBucket[i]->progressAnimation();
            if (myExplosionBucket[i]->isDestroyed())
            {
                delete myExplosionBucket[i];
                myExplosionBucket[i] = nullptr;
            }
        }
    }

    myPlayer->checkCollision();
    
    // Spawn Boss every 20 points scored ONLY IF no Boss is currently present
    if (myBoss == nullptr && myGM->getScore() >= nextBossScore)
    {
        int randX = (rand() % (DIMX - 2)) + 1;
        int randY = rand() % 6; // y between 0 and 5
        myBoss = new Boss(myGM, randX, randY, myExplosionBucket, MAX_EXPLOSION);
    }

    // Move Boss, check bullet-head collision, and check player collision
    if (myBoss != nullptr)
    {
        myBoss->move();

        objPos head = myBoss->getHeadPos();
        for (int i = 0; i < MAX_BULLET; i++)
        {
            if (myBulletBucket[i] != nullptr)
            {
                int bx = myBulletBucket[i]->getX();
                int by = myBulletBucket[i]->getY();

                if ((by == head.getY() || by == head.getY() - 1) && bx == head.getX())
                {
                    myBoss->shotDestroyed();

                    delete myBulletBucket[i];
                    myBulletBucket[i] = nullptr;

                    if (myBoss->isDestroyed())
                    {
                        delete myBoss;
                        myBoss = nullptr;
                        nextBossScore = myGM->getScore() + 20;
                    }
                    break;
                }
            }
        }

        if (myBoss != nullptr && myBoss->checkPlayerCollision(myPlayer->getX(), myPlayer->getY()))
        {
            myGM->setExitFlag();
        }
    }
    if (myGM->getScore() > 2000)
    {
        myGM->setExitFlag();
    }
}

void DrawScreen(void)
{
    MacUILib_clearScreen(); // clear before drawing
    myPlayer->draw(); // always draw player

    // draw enemy in every frame
    for (int i = 0; i < MAX_ENEMY; i++)
    {
        if (myEnemyBucket[i] != nullptr)
        {
            myEnemyBucket[i]->draw();
        }
    }

    // draw bullet in every frame
    for (int i = 0; i < MAX_BULLET; i++)
    {
        if (myBulletBucket[i] != nullptr)
        {
            myBulletBucket[i]->draw();
        }
    }
    
    for (int i = 0; i < MAX_EXPLOSION; i++)
    {
        if (myExplosionBucket[i] != nullptr)
        {
            myExplosionBucket[i]->draw();
        }
    }

    if (myBoss != nullptr)
    {
        myBoss->draw();
    }

    myGM->draw();
}

void LoopDelay(void)
{
    MacUILib_Delay(GAME_MASTER_SPEED);   // in GameMechs.hpp
}

void CleanUp(void)
{
    delete myPlayer;
    myPlayer = nullptr;

    if (myExplosionBucket != nullptr)
    {
        for (int i = 0; i < MAX_EXPLOSION; i++)
        {
            delete myExplosionBucket[i];
            myExplosionBucket[i] = nullptr;
        }
        delete[] myExplosionBucket;
        myExplosionBucket = nullptr;
    }

    if (myEnemyBucket != nullptr)
    {
        for (int i = 0; i < MAX_ENEMY; i++)
        {
            delete myEnemyBucket[i];
            myEnemyBucket[i] = nullptr;
        }
        delete[] myEnemyBucket;
        myEnemyBucket = nullptr;
    }

    if (myBulletBucket != nullptr)
    {
        for (int i = 0; i < MAX_BULLET; i++)
        {
            delete myBulletBucket[i];
            myBulletBucket[i] = nullptr;
        }
        delete[] myBulletBucket;
        myBulletBucket = nullptr;
    }

    if (myBoss != nullptr)
    {
        delete myBoss;
        myBoss = nullptr;
    }

    delete myGM;
    myGM = nullptr;

    
    MacUILib_uninit();
}
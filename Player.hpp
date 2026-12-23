#ifndef PLAYER_HPP
#define PLAYER_HPP

#define PLAYER_SYMBOL "<H>"
#define PLAYER_SYMBOL_LENGTH 3

#include "objPos.hpp"
#include "GameMechs.hpp"
#include "Bullet.hpp"
#include "Enemy.hpp"

class objPos;  // Forward declaration of the objPos class

class Player
{
    private:
        objPos* pos;
        GameMechs* mainGameMechsRef;
        Bullet** bulletBucketRef;
        int maxBullets;
        Enemy** enemyBucketRef;
        int maxEnemies;

        void undraw();
    public:
        Player();
        ~Player();
        Player(int xPos, int yPos);
        Player(GameMechs* gm); 
        Player(GameMechs* gm, Bullet** bBucket, int maxB, Enemy** eBucket, int maxE);

        void move(int dx);
        void shoot();
        void draw();
        bool checkCollision();


        int getX() const;
        int getY() const;
};

#endif
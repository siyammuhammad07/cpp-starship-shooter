#ifndef ENEMY_HPP
#define ENEMY_HPP

#include "objPos.hpp"
#include "GameMechs.hpp"
#include "Explosion.hpp"

#define ENEMY_SYMBOL "wVw"
#define ENEMY_SYMBOL_LENGTH 3
class objPos;  // Forward declaration of the objPos class

class Enemy
{
    protected:
        objPos* pos;  // Using the objPos class to represent the enemy's position        
        GameMechs* mainGameMechsRef;
        int speed;
        int moveCounter;
        Explosion** explosionBucketRef;
        int maxExplosions;


        void undraw();

    
    public:
        Enemy();
        virtual ~Enemy();
        Enemy(int xPos, int yPos);
        Enemy(GameMechs* gm, int xPos, int yPos);
        Enemy(GameMechs* gm, int xPos, int yPos, Explosion** expBucket, int maxExp);

        virtual void move();
        virtual void draw();
        virtual void shotDestroyed(); 
        int getY() const;
        int getX() const; 
};


#endif 

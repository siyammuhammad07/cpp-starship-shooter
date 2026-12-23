#ifndef BULLET_HPP
#define BULLET_HPP

#define BULLET_SYMBOL "|"
#define BULLET_SYMBOL_LENGTH 1

#include "objPos.hpp"
#include "GameMechs.hpp"
class objPos;  // Forward declaration of the objPos class

class Bullet
{
    private:
        objPos* pos;  // Using the objPos class to represent the bullet's position                
        GameMechs* mainGameMechsRef;        
        void undraw();

    public:
        Bullet();
        ~Bullet();
        Bullet(int xPos, int yPos);
        Bullet(GameMechs* gm, int xPos, int yPos);

        void move(int dy);
        void draw();
        int getY() const;
        int getX() const;     
    
};

#endif // BULLET_HPP
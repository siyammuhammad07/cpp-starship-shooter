#ifndef EXPLOSION_HPP
#define EXPLOSION_HPP

#include "objPos.hpp"
#include "GameMechs.hpp"

class Explosion
{
    private:
        objPos* pos;
        GameMechs* gameMechs;
        int frame;
        bool destroyed;

        void undraw();

    public:
        Explosion();
        ~Explosion();
        Explosion(int xPos, int yPos, GameMechs* gm);

        void draw();
        void progressAnimation();
        bool isDestroyed() const;
};

#endif
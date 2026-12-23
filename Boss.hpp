#ifndef BOSS_HPP
#define BOSS_HPP

#include "Enemy.hpp"
#include "objPosArrayList.hpp"

#define BOSS_SEGMENT_SYMBOL "o"
#define BOSS_HEAD_SYMBOL "@"
#define BOSS_DEFAULT_LENGTH 30

class Boss : public Enemy
{  
    private:
        objPosArrayList* myBodyList;
        int moveDir; // 1 = right, -1 = left

        void undraw();

    public:
        Boss();
        Boss(GameMechs* gm, int xPos, int yPos, Explosion** expBucket, int maxExp);
        ~Boss();

        void move();
        void draw();
        void shotDestroyed();

        bool isDestroyed() const;
        objPos getHeadPos() const;
        bool checkPlayerCollision(int px, int py) const;
};

#endif
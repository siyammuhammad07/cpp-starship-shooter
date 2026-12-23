#include "Explosion.hpp"

Explosion::Explosion()
{
    pos = new objPos();
    gameMechs = nullptr;
    frame = 0;
    destroyed = false;
}

Explosion::Explosion(int xPos, int yPos, GameMechs* gm)
{
    pos = new objPos(xPos, yPos, 1, "*");
    gameMechs = gm;
    frame = 0;
    destroyed = false;
}

Explosion::~Explosion()
{
    undraw();
    delete pos;
}

void Explosion::progressAnimation()
{
    if (destroyed) return;

    undraw();
    frame++;

    if (frame > 3)
    {
        destroyed = true;
    }
}

void Explosion::draw()
{
    if (destroyed || gameMechs == nullptr) return;

    char** board = gameMechs->getGameBoardRef();
    int x = pos->getX();
    int y = pos->getY();

    if (frame == 1)
    {
        if (y >= 0 && y < DIMY && x >= 0 && x < DIMX)
        {
            board[y][x] = '*';
        }
    }
    else if (frame == 2 || frame == 3)
    {
        char cornerSymbol = '*';
        if (frame == 3)
        {
            cornerSymbol = '.';
        }

        if (y - 1 >= 0 && y - 1 < DIMY)
        {
            if (x - 1 >= 0)   board[y - 1][x - 1] = cornerSymbol;
            if (x + 1 < DIMX) board[y - 1][x + 1] = cornerSymbol;
        }

        if (frame == 2 && y >= 0 && y < DIMY && x >= 0 && x < DIMX)
        {
            board[y][x] = 'X';
        }

        if (y + 1 >= 0 && y + 1 < DIMY)
        {
            if (x - 1 >= 0)   board[y + 1][x - 1] = cornerSymbol;
            if (x + 1 < DIMX) board[y + 1][x + 1] = cornerSymbol;
        }
    }
}

void Explosion::undraw()
{
    if (gameMechs == nullptr) return;

    char** board = gameMechs->getGameBoardRef();
    int x = pos->getX();
    int y = pos->getY();

    for (int row = y - 1; row <= y + 1; row++)
    {
        for (int col = x - 1; col <= x + 1; col++)
        {
            if (row >= 0 && row < DIMY && col >= 0 && col < DIMX)
            {
                board[row][col] = ' ';
            }
        }
    }
}

bool Explosion::isDestroyed() const
{
    return destroyed;
}


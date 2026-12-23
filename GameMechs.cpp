#include "MacUILib.hpp"
#include "GameMechs.hpp"

GameMechs::GameMechs()
{
    exitFlag = false;
    inputChar = 0;
    score = 0;

    // Create Game Board on the Heap
    gameBoard = new char*[DIMY]; 
    for (int i = 0; i < DIMY; i++)
    {
        gameBoard[i] = new char[DIMX];
        for (int j = 0; j < DIMX; j++)
        {
            gameBoard[i][j] = ' ';
        }
    }
}

GameMechs::~GameMechs()
{
    if (gameBoard != nullptr)
    {
        for (int i = 0; i < DIMY; i++)
        {
            delete[] gameBoard[i];
        }
        delete[] gameBoard;
        gameBoard = nullptr;
    }
}

void GameMechs::setExitFlag()
{
    exitFlag = true;
}

bool GameMechs::getExitFlag() const
{
    return exitFlag;
}


void GameMechs::increaseScore(int increment)
{
    score += increment;
}

int GameMechs::getScore() const
{
    return score;
}


void GameMechs::acquireInputChar()
{
    while (MacUILib_hasChar())
    {
        inputChar = MacUILib_getChar();
    }
}

char GameMechs::getInputChar() const
{
    return inputChar;
}
 
void GameMechs::clearInputChar()
{
    inputChar = 0;
}    

char** GameMechs::getGameBoardRef() const
{
    return gameBoard;
}

void GameMechs::draw() const 
{
    // Draw the Game Board
    for (int i = 0; i < DIMY; i++)
    {
        for (int j = 0; j < DIMX; j++)
        {
            MacUILib_printf("%c", gameBoard[i][j]);
        }
        MacUILib_printf("\n");
    }

    MacUILib_printf("Score: %d\n", score);
    drawDebugMessage();  // print additional messages in here for debugging purposes
}

void GameMechs::drawDebugMessage() const
{
    // Some example debugging messages.  Add more as needed.
    MacUILib_printf("Input Char: %c\n", inputChar);
    MacUILib_printf("Exit Flag: %d\n", exitFlag);        
}
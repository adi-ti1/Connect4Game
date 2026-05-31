#include "TurnManager.h"

TurnManager::TurnManager()
{
    reset();
}

void TurnManager::reset()
{
    currentPlayer = 1;

    winner = 0;

    gameOver = false;
}

int TurnManager::getCurrentPlayer()
{
    return currentPlayer;
}

void TurnManager::switchTurn()
{
    if (currentPlayer == 1)
    {
        currentPlayer = 2;
    }
    else
    {
        currentPlayer = 1;
    }
}

void TurnManager::setCurrentPlayer(int player)
{
    currentPlayer = player;
}

void TurnManager::setWinner(int player)
{
    winner = player;

    gameOver = true;
}

int TurnManager::getWinner()
{
    return winner;
}

bool TurnManager::isGameOver()
{
    return gameOver;
}
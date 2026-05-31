#ifndef TURN_MANAGER_H
#define TURN_MANAGER_H

class TurnManager
{
public:
    TurnManager();

    void reset();

    int getCurrentPlayer();

    void switchTurn();
    void setCurrentPlayer(int player);

    void setWinner(int player);

    int getWinner();

    bool isGameOver();

private:
    int currentPlayer;

    int winner;

    bool gameOver;
};

#endif
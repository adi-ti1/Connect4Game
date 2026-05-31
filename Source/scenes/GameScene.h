// #ifndef GAME_SCENE_H
// #define GAME_SCENE_H

// #include "axmol.h"

// #include "../game/BoardManager.h"
// #include "../managers/TurnManager.h"

// class GameScene : public ax::Scene
// {
// public:
//     static ax::Scene* createScene();

//     virtual bool init();

//     CREATE_FUNC(GameScene);

// private:
//     BoardManager boardManager;

//     TurnManager turnManager;

//     ax::Node* boardNode;

//     float cellSize;

//     void createBoard();

//     void setupTouchHandling();

//     void handleColumnTouch(float xPosition);

//     void dropToken(int row, int col, int player);
// };

// #endif


#ifndef GAME_SCENE_H
#define GAME_SCENE_H

#ifndef GLint
typedef int GLint;
#endif
#include "axmol.h"

#include "../game/BoardManager.h"
#include "../managers/TurnManager.h"
#include "../game/GameMode.h"
#include "../bot/BotPlayer.h"
#include "../game/BotDifficulty.h"

class GameScene : public ax::Scene
{
public:
    static ax::Scene* createScene();

    void setGameMode(GameMode mode);

    void setBotDifficulty(
        BotDifficulty difficulty
    );

    virtual bool init() override;

    virtual void onExit() override;

    CREATE_FUNC(GameScene);

private:
    BoardManager boardManager;

    TurnManager turnManager;

    GameMode currentMode;
    BotPlayer botPlayer;

    ax::Node* boardLayer;
    ax::Node* tokenLayer;
    ax::Label* turnLabel;

    float cellSize;
    bool isAnimating;

    float boardStartX;
    float boardStartY;

    // ax::DrawNode* tokenSprites[BoardManager::ROWS][BoardManager::COLS];
    ax::Sprite* tokenSprites[BoardManager::ROWS][BoardManager::COLS];

    void createBoard();

    void setupTouchHandling();

    void handleColumnTouch(float xPosition);

    void dropToken(int row, int col, int player);

    ax::Vec2 getCellPosition(int row, int col);

    ax::LayerColor* resultOverlay;
    ax::Label* winnerLabel;
    void showWinner(int player);

    void createRestartButton();
    void createExitButton();
    void restartGame(ax::Object* sender);
    void performLocalReset();

    void playWinnerGlow();
    void performBotTurn();
    void executeBotMove(int col);

    void createTurnIndicator();
    void updateTurnIndicator();

    bool isOnlineGameStarted;
    int onlinePlayerNumber;
    ax::Label* matchmakingLabel;
    ax::LayerColor* matchmakingOverlay;

    void showMatchmakingUI();
    void hideMatchmakingUI();

    bool isMyTurn;   //whose turn it is
    int myOnlinePlayerNumber;   //which player this client represents

    BotDifficulty botDifficulty;
    bool opponentDisconnected; //true if opponent has disconnected

};

#endif
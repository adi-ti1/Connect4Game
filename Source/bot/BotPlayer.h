// // #ifndef BOT_PLAYER_H
// // #define BOT_PLAYER_H

// // #include "../game/BoardManager.h"

// // class BotPlayer
// // {
// // public:
// //     int chooseColumn(BoardManager& boardManager);
// // };

// // #endif

// #ifndef BOT_PLAYER_H
// #define BOT_PLAYER_H

// #include "../game/BoardManager.h"

// class BotPlayer
// {
// public:
//     int chooseColumn(BoardManager& boardManager);

// private:
//     bool isWinningMove(
//         BoardManager& boardManager,
//         int col,
//         int player
//     );
// };

// #endif

// #ifndef BOT_PLAYER_H
// #define BOT_PLAYER_H

// #include "../game/BoardManager.h"

// #include <vector>

// class BotPlayer
// {
// public:
//     int chooseColumn(BoardManager& boardManager);

// private:
//     int evaluateBoard(BoardManager& boardManager);

//     int evaluateWindow(std::vector<int> window);

//     bool isWinningMove(
//         BoardManager& boardManager,
//         int col,
//         int player
//     );
// };

// #endif


#ifndef BOT_PLAYER_H
#define BOT_PLAYER_H

#include "../game/BoardManager.h"
#include "../game/BotDifficulty.h"

#include <vector>

class BotPlayer
{
public:
    int chooseColumn(BoardManager& boardManager);

    void setDifficulty(BotDifficulty difficulty);

private:
    int maxDepth = 4;
    // int minimax(
    //     BoardManager& boardManager,
    //     int depth,
    //     bool maximizingPlayer
    // );

    int minimax(
    BoardManager& boardManager,
    int depth,
    int alpha,
    int beta,
    bool maximizingPlayer
    );

    int evaluateBoard(BoardManager& boardManager);

    int evaluateWindow(std::vector<int> window);
};

#endif
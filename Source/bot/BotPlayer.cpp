#include "BotPlayer.h"

#include <vector>
#include <cstdlib>

void BotPlayer::setDifficulty(
    BotDifficulty difficulty
)
{
    switch(difficulty)
    {
        case BotDifficulty::EASY:
            maxDepth = 1;
            break;
        case BotDifficulty::MEDIUM:
            maxDepth = 2;
            break;
        case BotDifficulty::HARD:
            maxDepth = 4;
            break;
    }
}

int BotPlayer::evaluateWindow(std::vector<int> window)
{
    int botCount = 0;
    int playerCount = 0;
    int emptyCount = 0;

    for (int cell : window)
    {
        if (cell == 2)
        {
            botCount++;
        }
        else if (cell == 1)
        {
            playerCount++;
        }
        else
        {
            emptyCount++;
        }
    }

    if (botCount == 4)
    {
        return 1000;
    }

    if (botCount == 3 && emptyCount == 1)
    {
        return 50;
    }

    if (botCount == 2 && emptyCount == 2)
    {
        return 10;
    }

    if (playerCount == 3 && emptyCount == 1)
    {
        return -80;
    }

    if (playerCount == 4)
    {
        return -1000;
    }

    return 0;
}

int BotPlayer::evaluateBoard(BoardManager& boardManager)
{
    int score = 0;

    // Horizontal
    for (int row = 0; row < BoardManager::ROWS; row++)
    {
        for (int col = 0;
             col < BoardManager::COLS - 3;
             col++)
        {
            std::vector<int> window;

            for (int i = 0; i < 4; i++)
            {
                window.push_back(
                    boardManager.getCell(row, col + i)
                );
            }

            score += evaluateWindow(window);
        }
    }

    // Vertical
    for (int col = 0; col < BoardManager::COLS; col++)
    {
        for (int row = 0;
             row < BoardManager::ROWS - 3;
             row++)
        {
            std::vector<int> window;

            for (int i = 0; i < 4; i++)
            {
                window.push_back(
                    boardManager.getCell(row + i, col)
                );
            }

            score += evaluateWindow(window);
        }
    }

    // Diagonal ↘
    for (int row = 0;
         row < BoardManager::ROWS - 3;
         row++)
    {
        for (int col = 0;
             col < BoardManager::COLS - 3;
             col++)
        {
            std::vector<int> window;

            for (int i = 0; i < 4; i++)
            {
                window.push_back(
                    boardManager.getCell(row + i, col + i)
                );
            }

            score += evaluateWindow(window);
        }
    }

    // Diagonal ↗
    for (int row = 3;
         row < BoardManager::ROWS;
         row++)
    {
        for (int col = 0;
             col < BoardManager::COLS - 3;
             col++)
        {
            std::vector<int> window;

            for (int i = 0; i < 4; i++)
            {
                window.push_back(
                    boardManager.getCell(row - i, col + i)
                );
            }

            score += evaluateWindow(window);
        }
    }

    return score;
}

// int BotPlayer::minimax(
//     BoardManager& boardManager,
//     int depth,
//     bool maximizingPlayer
// )
// {
//     int boardScore =
//         evaluateBoard(boardManager);

//     if (
//         depth == 0 ||
//         boardScore >= 1000 ||
//         boardScore <= -1000 ||
//         boardManager.isBoardFull()
//     )
//     {
//         return boardScore;
//     }

//     if (maximizingPlayer)
//     {
//         int bestScore = -100000;

//         for (int col = 0;
//              col < BoardManager::COLS;
//              col++)
//         {
//             if (boardManager.isColumnFull(col))
//             {
//                 continue;
//             }

//             int row;

//             boardManager.placeToken(
//                 col,
//                 2,
//                 row
//             );

//             int score =
//                 minimax(
//                     boardManager,
//                     depth - 1,
//                     false
//                 );

//             boardManager.removeToken(row, col);

//             bestScore =
//                 std::max(bestScore, score);
//         }

//         return bestScore;
//     }
//     else
//     {
//         int bestScore = 100000;

//         for (int col = 0;
//              col < BoardManager::COLS;
//              col++)
//         {
//             if (boardManager.isColumnFull(col))
//             {
//                 continue;
//             }

//             int row;

//             boardManager.placeToken(
//                 col,
//                 1,
//                 row
//             );

//             int score =
//                 minimax(
//                     boardManager,
//                     depth - 1,
//                     true
//                 );

//             boardManager.removeToken(row, col);

//             bestScore =
//                 std::min(bestScore, score);
//         }

//         return bestScore;
//     }
// }

int BotPlayer::minimax(
    BoardManager& boardManager,
    int depth,
    int alpha,
    int beta,
    bool maximizingPlayer
)
{
    int boardScore =
        evaluateBoard(boardManager);

    if (
        depth == 0 ||
        boardScore >= 1000 ||
        boardScore <= -1000 ||
        boardManager.isBoardFull()
    )
    {
        return boardScore;
    }

    if (maximizingPlayer)
    {
        int bestScore = -100000;

        for (int col = 0;
             col < BoardManager::COLS;
             col++)
        {
            if (boardManager.isColumnFull(col))
            {
                continue;
            }

            int row;

            boardManager.placeToken(
                col,
                2,
                row
            );

            int score =
                minimax(
                    boardManager,
                    depth - 1,
                    alpha,
                    beta,
                    false
                );

            boardManager.removeToken(row, col);

            bestScore =
                std::max(bestScore, score);

            alpha =
                std::max(alpha, bestScore);

            if (beta <= alpha)
            {
                break;
            }
        }

        return bestScore;
    }
    else
    {
        int bestScore = 100000;

        for (int col = 0;
             col < BoardManager::COLS;
             col++)
        {
            if (boardManager.isColumnFull(col))
            {
                continue;
            }

            int row;

            boardManager.placeToken(
                col,
                1,
                row
            );

            int score =
                minimax(
                    boardManager,
                    depth - 1,
                    alpha,
                    beta,
                    true
                );

            boardManager.removeToken(row, col);

            bestScore =
                std::min(bestScore, score);

            beta =
                std::min(beta, bestScore);

            if (beta <= alpha)
            {
                break;
            }
        }

        return bestScore;
    }
}


// bool BotPlayer::isWinningMove(
//     BoardManager& boardManager,
//     int col,
//     int player
// )
// {
//     if (boardManager.isColumnFull(col))
//     {
//         return false;
//     }

//     int testRow;

//     bool success=
//         boardManager.placeToken(
//             col,
//             player,
//             testRow
//         );

//     if (!success)
//     {
//         return false;
//     }

//     bool winner=
//         boardManager.checkWinner(
//             testRow,
//             col,
//             player
//         );

//     boardManager.removeToken(testRow, col);

//     return winner;
// }

// int BotPlayer::chooseColumn(BoardManager& boardManager)
// {
//     std::vector<int> validColumns;

//     for (int col = 0; col < BoardManager::COLS; col++)
//     {
//         if (!boardManager.isColumnFull(col))
//         {
//             validColumns.push_back(col);
//         }
//     }

//     if (validColumns.empty())
//     {
//         return -1;
//     }

//     int randomIndex =
//         rand() % validColumns.size();

//     return validColumns[randomIndex];
// }


// int BotPlayer::chooseColumn(BoardManager& boardManager)
// {
//     // 1. Try winning move
//     for (int col = 0; col < BoardManager::COLS; col++)
//     {
//         if (isWinningMove(boardManager, col, 2))
//         {
//             return col;
//         }
//     }

//     // 2. Block player winning move
//     for (int col = 0; col < BoardManager::COLS; col++)
//     {
//         if (isWinningMove(boardManager, col, 1))
//         {
//             return col;
//         }
//     }

//     // 3. Random fallback
//     std::vector<int> validColumns;

//     for (int col = 0; col < BoardManager::COLS; col++)
//     {
//         if (!boardManager.isColumnFull(col))
//         {
//             validColumns.push_back(col);
//         }
//     }

//     if (validColumns.empty())
//     {
//         return -1;
//     }

//     int randomIndex =
//         rand() % validColumns.size();

//     return validColumns[randomIndex];
// }


int BotPlayer::chooseColumn(BoardManager& boardManager)
{
    int bestScore = -100000;

    int bestColumn = 0;

    for (int col = 0;
         col < BoardManager::COLS;
         col++)
    {
        if (boardManager.isColumnFull(col))
        {
            continue;
        }

        int row;

        boardManager.placeToken(
            col,
            2,
            row
        );

        int score =
            minimax(
            boardManager,
            maxDepth,
            -100000,
            100000,
            false
            );

        boardManager.removeToken(row, col);

        if (score > bestScore)
        {
            bestScore = score;

            bestColumn = col;
        }
    }

    return bestColumn;
}
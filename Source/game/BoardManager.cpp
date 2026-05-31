#include "BoardManager.h"

BoardManager::BoardManager()
{
    resetBoard();
}

void BoardManager::resetBoard()
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            board[row][col] = 0;
        }
    }
}

void BoardManager::removeToken(int row, int col)
{
    board[row][col] = 0;
}

bool BoardManager::isValidColumn(int col)
{
    return col >= 0 && col < COLS;
}

bool BoardManager::isBoardFull()
{
    for (int col = 0; col < COLS; col++)
    {
        if (!isColumnFull(col))
        {
            return false;
        }
    }

    return true;
}

bool BoardManager::isColumnFull(int col)
{
    return board[0][col] != 0;
}

bool BoardManager::placeToken(int col, int player, int& placedRow)
{
    if (isColumnFull(col))
    {
        return false;
    }

    for (int row = ROWS - 1; row >= 0; row--)
    {
        if (board[row][col] == 0)
        {
            board[row][col] = player;
            placedRow = row;
            return true;
        }
    }

    return false;
}

int BoardManager::getCell(int row, int col) const
{
    return board[row][col];
}

const std::vector<std::pair<int, int>>&
BoardManager::getWinningCells() const
{
    return winningCells;
}


int BoardManager::countDirection(int row,
                                 int col,
                                 int deltaRow,
                                 int deltaCol,
                                 int player)
{
    int count = 0;

    int currentRow = row;
    int currentCol = col;

    while (
        currentRow >= 0 &&
        currentRow < ROWS &&
        currentCol >= 0 &&
        currentCol < COLS &&
        board[currentRow][currentCol] == player
    )
    {
        count++;

        currentRow += deltaRow;
        currentCol += deltaCol;
    }

    return count;
}

void BoardManager::collectWinningCells(
    int row,
    int col,
    int deltaRow,
    int deltaCol,
    int player
)
{
    int currentRow = row;
    int currentCol = col;

    while (
        currentRow >= 0 &&
        currentRow < ROWS &&
        currentCol >= 0 &&
        currentCol < COLS &&
        board[currentRow][currentCol] == player
    )
    {
        winningCells.push_back(
            {currentRow, currentCol}
        );

        currentRow += deltaRow;
        currentCol += deltaCol;
    }
}

// bool BoardManager::checkWinner(int row, int col, int player)
// {
//     winningCells.clear();

//     // Horizontal
//     int horizontal =
//         countDirection(row, col, 0, -1, player) +
//         countDirection(row, col + 1, 0, 1, player);

//     // Vertical
//     int vertical =
//         countDirection(row, col, -1, 0, player) +
//         countDirection(row + 1, col, 1, 0, player);

//     // Diagonal ↘ ↖
//     int diagonal1 =
//         countDirection(row, col, -1, -1, player) +
//         countDirection(row + 1, col + 1, 1, 1, player);

//     // Diagonal ↙ ↗
//     int diagonal2 =
//         countDirection(row, col, -1, 1, player) +
//         countDirection(row + 1, col - 1, 1, -1, player);

//     if (
//         horizontal >= 4 ||
//         vertical >= 4 ||
//         diagonal1 >= 4 ||
//         diagonal2 >= 4
//     )
//     {
//         winningCells.push_back({row, col});

//         return true;
//     }

//     return false;
// }

bool BoardManager::checkWinner(int row, int col, int player)
{
    winningCells.clear();

    // Horizontal
    int horizontal =
        countDirection(row, col, 0, -1, player) +
        countDirection(row, col + 1, 0, 1, player);

    if (horizontal >= 4)
    {
        collectWinningCells(row, col, 0, -1, player);
        collectWinningCells(row, col + 1, 0, 1, player);

        return true;
    }

    // Vertical
    int vertical =
        countDirection(row, col, -1, 0, player) +
        countDirection(row + 1, col, 1, 0, player);

    if (vertical >= 4)
    {
        collectWinningCells(row, col, -1, 0, player);
        collectWinningCells(row + 1, col, 1, 0, player);

        return true;
    }

    // Diagonal ↘ ↖
    int diagonal1 =
        countDirection(row, col, -1, -1, player) +
        countDirection(row + 1, col + 1, 1, 1, player);

    if (diagonal1 >= 4)
    {
        collectWinningCells(row, col, -1, -1, player);
        collectWinningCells(row + 1, col + 1, 1, 1, player);

        return true;
    }

    // Diagonal ↙ ↗
    int diagonal2 =
        countDirection(row, col, -1, 1, player) +
        countDirection(row + 1, col - 1, 1, -1, player);

    if (diagonal2 >= 4)
    {
        collectWinningCells(row, col, -1, 1, player);
        collectWinningCells(row + 1, col - 1, 1, -1, player);

        return true;
    }

    return false;
}
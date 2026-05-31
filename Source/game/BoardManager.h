#ifndef BOARD_MANAGER_H
#define BOARD_MANAGER_H
#include <vector>
#include <utility>

class BoardManager
{
public:
    static const int ROWS = 6;
    static const int COLS = 7;

    BoardManager();

    void resetBoard();

    bool placeToken(int col, int player, int& placedRow);

    bool isValidColumn(int col);

    bool isBoardFull();

    bool isColumnFull(int col);

    bool checkWinner(int row, int col, int player);

    int getCell(int row, int col) const;

    void removeToken(int row, int col);

    const std::vector<std::pair<int, int>>& getWinningCells() const;

private:
    int board[ROWS][COLS];

    std::vector<std::pair<int, int>> winningCells;

    void collectWinningCells(
    int row,
    int col,
    int deltaRow,
    int deltaCol,
    int player
    );

    int countDirection(int row,
                       int col,
                       int deltaRow,
                       int deltaCol,
                       int player);
};

#endif
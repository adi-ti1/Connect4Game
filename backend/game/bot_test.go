package game

import (
	"testing"
)

func TestChooseColumn_EmptyBoard(t *testing.T) {
	var board [6][7]int // empty board
	// The bot should pick a valid column
	col := ChooseColumn(board, "MEDIUM")
	if col < 0 || col >= 7 {
		t.Errorf("Expected column between 0 and 6, got %d", col)
	}
}

func TestChooseColumn_WinningMove(t *testing.T) {
	// Let's set up a board where player 2 (bot) has 3 in a row horizontally and can win on col 3
	var board = [6][7]int{
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{2, 2, 2, 0, 0, 0, 0}, // row 5, cols 0, 1, 2 are 2s. Bot should play in col 3 to win
	}

	col := ChooseColumn(board, "HARD")
	if col != 3 {
		t.Errorf("Expected bot to choose column 3 to win, but chose column %d", col)
	}
}

func TestChooseColumn_BlockOpponent(t *testing.T) {
	// Let's set up a board where player 1 (human) has 3 in a row horizontally and can win on col 3
	var board = [6][7]int{
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{1, 1, 1, 0, 0, 0, 0}, // Human has 3 in a row. Bot must play in col 3 to block
	}

	col := ChooseColumn(board, "HARD")
	if col != 3 {
		t.Errorf("Expected bot to choose column 3 to block human, but chose column %d", col)
	}
}

func TestChooseColumn_VerticalWinningMove(t *testing.T) {
	// Let's set up a board where player 2 (bot) has 3 in a row vertically and can win on col 1
	var board = [6][7]int{
		{0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0},
		{0, 2, 0, 0, 0, 0, 0},
		{0, 2, 0, 0, 0, 0, 0},
		{0, 2, 0, 0, 0, 0, 0},
		{0, 1, 0, 0, 0, 0, 0},
	}

	col := ChooseColumn(board, "HARD")
	if col != 1 {
		t.Errorf("Expected bot to choose column 1 to win vertically, but chose column %d", col)
	}
}

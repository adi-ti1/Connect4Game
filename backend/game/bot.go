package game

import (
	"math"
)

// ChooseColumn returns the best column for the bot (player 2) based on the difficulty and the board state
func ChooseColumn(board [6][7]int, difficulty string) int {
	var maxDepth int
	switch difficulty {
	case "EASY":
		maxDepth = 1
	case "HARD":
		maxDepth = 4
	default: // MEDIUM
		maxDepth = 2
	}

	bestScore := math.MinInt32
	bestColumn := 0

	// We search for the best column by simulating a move in each valid column
	for col := 0; col < 7; col++ {
		if board[0][col] != 0 {
			continue
		}

		row := getAvailableRow(board, col)
		if row == -1 {
			continue
		}
		board[row][col] = 2

		score := minimax(board, maxDepth, math.MinInt32, math.MaxInt32, false)

		board[row][col] = 0

		if score > bestScore {
			bestScore = score
			bestColumn = col
		}
	}

	return bestColumn
}

func getAvailableRow(board [6][7]int, col int) int {
	for row := 5; row >= 0; row-- {
		if board[row][col] == 0 {
			return row
		}
	}
	return -1
}

func evaluateWindow(window []int) int {
	botCount := 0
	playerCount := 0
	emptyCount := 0

	for _, cell := range window {
		switch cell {
		case 2:
			botCount++
		case 1:
			playerCount++
		default:
			emptyCount++
		}
	}

	if botCount == 4 {
		return 1000
	}
	if botCount == 3 && emptyCount == 1 {
		return 50
	}
	if botCount == 2 && emptyCount == 2 {
		return 10
	}
	if playerCount == 3 && emptyCount == 1 {
		return -80
	}
	if playerCount == 4 {
		return -1000
	}
	return 0
}

func evaluateBoard(board [6][7]int) int {
	score := 0

	// Horizontal evaluation
	for row := 0; row < 6; row++ {
		for col := 0; col < 4; col++ {
			window := []int{board[row][col], board[row][col+1], board[row][col+2], board[row][col+3]}
			score += evaluateWindow(window)
		}
	}

	// Vertical evaluation
	for col := 0; col < 7; col++ {
		for row := 0; row < 3; row++ {
			window := []int{board[row][col], board[row+1][col], board[row+2][col], board[row+3][col]}
			score += evaluateWindow(window)
		}
	}

	// Diagonal ↘ evaluation
	for row := 0; row < 3; row++ {
		for col := 0; col < 4; col++ {
			window := []int{board[row][col], board[row+1][col+1], board[row+2][col+2], board[row+3][col+3]}
			score += evaluateWindow(window)
		}
	}

	// Diagonal ↗ evaluation
	for row := 3; row < 6; row++ {
		for col := 0; col < 4; col++ {
			window := []int{board[row][col], board[row-1][col+1], board[row-2][col+2], board[row-3][col+3]}
			score += evaluateWindow(window)
		}
	}

	return score
}

func isBoardFullGo(board [6][7]int) bool {
	for col := 0; col < 7; col++ {
		if board[0][col] == 0 {
			return false
		}
	}
	return true
}

func minimax(board [6][7]int, depth int, alpha int, beta int, maximizingPlayer bool) int {
	boardScore := evaluateBoard(board)

	if depth == 0 || boardScore >= 1000 || boardScore <= -1000 || isBoardFullGo(board) {
		return boardScore
	}

	if maximizingPlayer {
		bestScore := math.MinInt32

		for col := 0; col < 7; col++ {
			if board[0][col] != 0 {
				continue
			}

			row := getAvailableRow(board, col)
			if row == -1 {
				continue
			}
			board[row][col] = 2

			score := minimax(board, depth-1, alpha, beta, false)

			board[row][col] = 0

			if score > bestScore {
				bestScore = score
			}
			if score > alpha {
				alpha = score
			}
			if beta <= alpha {
				break
			}
		}
		return bestScore
	} else {
		bestScore := math.MaxInt32

		for col := 0; col < 7; col++ {
			if board[0][col] != 0 {
				continue
			}

			row := getAvailableRow(board, col)
			if row == -1 {
				continue
			}
			board[row][col] = 1

			score := minimax(board, depth-1, alpha, beta, true)

			board[row][col] = 0

			if score < bestScore {
				bestScore = score
			}
			if score < beta {
				beta = score
			}
			if beta <= alpha {
				break
			}
		}
		return bestScore
	}
}

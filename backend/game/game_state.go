package game

type GameState struct {
	Board         [6][7]int
	CurrentPlayer int
	IsGameOver    bool
	Winner        int
}

//what it does: it resets the game state to the initial state
func ResetState(state *GameState) {
	for row := 0; row < 6; row++ {
		for col := 0; col < 7; col++ {
			state.Board[row][col] = 0
		}
	}
	state.CurrentPlayer = 1
	state.IsGameOver = false
	state.Winner = 0
}

//what it does: it takes the current state of the game and tries to place the player's token in the given column
func MakeMove(
	state *GameState,
	column int,
	player int,
) (bool, int) {

	if state.IsGameOver {
		return false, -1
	}

	if player != state.CurrentPlayer {
		return false, -1
	}

	for row := 5; row >= 0; row-- {

		if state.Board[row][column] == 0 {

			state.Board[row][column] =
				player

			if player == 1 {
				state.CurrentPlayer = 2
			} else {
				state.CurrentPlayer = 1
			}

			return true, row
		}
	}

	return false, -1
}

func countDirection(
	board [6][7]int,
	row int,
	col int,
	deltaRow int,
	deltaCol int,
	player int,
) int {

	count := 0

	currentRow := row
	currentCol := col

	for currentRow >= 0 &&
		currentRow < 6 &&
		currentCol >= 0 &&
		currentCol < 7 &&
		board[currentRow][currentCol] == player {

		count++

		currentRow += deltaRow
		currentCol += deltaCol
	}

	return count
}

func CheckWinner(
	state *GameState,
	row int,
	col int,
	player int,
) bool {

	horizontal :=
		countDirection(
			state.Board,
			row,
			col,
			0,
			-1,
			player,
		) +
			countDirection(
				state.Board,
				row,
				col+1,
				0,
				1,
				player,
			)

	vertical :=
		countDirection(
			state.Board,
			row,
			col,
			-1,
			0,
			player,
		) +
			countDirection(
				state.Board,
				row+1,
				col,
				1,
				0,
				player,
			)

	diagonal1 :=
		countDirection(
			state.Board,
			row,
			col,
			-1,
			-1,
			player,
		) +
			countDirection(
				state.Board,
				row+1,
				col+1,
				1,
				1,
				player,
			)

	diagonal2 :=
		countDirection(
			state.Board,
			row,
			col,
			-1,
			1,
			player,
		) +
			countDirection(
				state.Board,
				row+1,
				col-1,
				1,
				-1,
				player,
			)

	return horizontal >= 4 ||
		vertical >= 4 ||
		diagonal1 >= 4 ||
		diagonal2 >= 4
}

//what it does: check if the board is full (no empty spaces left)
func IsBoardFull(board [6][7]int) bool {
	for col := 0; col < 7; col++ {
		if board[0][col] == 0 {
			return false
		}
	}
	return true
}
package websocket

// import (
// 	"fmt"
// 	"net/http"

// 	"github.com/gorilla/websocket"
// )

import (
	"fmt"
	"net/http"

	"github.com/google/uuid"
	"github.com/gorilla/websocket"

	"connect4-backend/game"
	"connect4-backend/models"
	"connect4-backend/rooms"
	"encoding/json"
)

var upgrader = websocket.Upgrader{
	CheckOrigin: func(
		r *http.Request,
	) bool {
		return true
	},
}

// what it does: handles the connection between the client and the server
func HandleConnections(
	w http.ResponseWriter,
	r *http.Request,
) {
	conn, err :=
		upgrader.Upgrade(
			w,
			r,
			nil,
		)

	if err != nil {
		fmt.Println(
			"Upgrade error:",
			err,
		)

		return
	}

	clientID :=
		uuid.New().String()

	client := &models.Client{
		ID:   clientID,
		Conn: conn,
	}

	mutex.Lock()

	clients[clientID] = client

	mutex.Unlock()

	fmt.Println(
		"Client registered:",
		clientID,
	)

	mode := r.URL.Query().Get("mode")
	if mode == "bot" {
		fmt.Println("Client registered as bot-query client, skipping matchmaking.")
	} else {
		room :=
			rooms.AssignPlayerToRoom(
				client,
			)

		client.RoomID = room.ID

		fmt.Println(
			"Client room assigned:",
			client.RoomID,
		)

		fmt.Println(
			"Player assigned to room:",
			room.ID,
		)
	}

	fmt.Println(
		"Client connected",
	)

	// defer conn.Close()
	// defer func() {
	// 	mutex.Lock()

	// 	delete(clients, clientID)

	// 	mutex.Unlock()

	// 	conn.Close()

	// 	fmt.Println(
	// 		"Client disconnected:",
	// 		clientID,
	// 	)
	// }()

	defer func() {

		mutex.Lock()

		delete(
			clients,
			clientID,
		)

		mutex.Unlock()

		fmt.Println(
			"Disconnect room ID:",
			client.RoomID,
		)

		if client.RoomID != "" {
			rooms.Mutex.Lock()
			room, exists :=
				rooms.Rooms[client.RoomID]
			rooms.Mutex.Unlock()

			fmt.Println(
				"Room exists:",
				exists,
			)

			if exists {

				rooms.NotifyOpponentDisconnected(
					room,
					client.ID,
				)

				rooms.DeleteRoom(
					room.ID,
				)
			}
		}

		conn.Close()

		fmt.Println(
			"Client disconnected:",
			clientID,
		)
	}()

	for {
		messageType,
			message,
			err :=
			conn.ReadMessage()

		if err != nil {
			fmt.Println(
				"Read error:",
				err,
			)

			break
		}

		// fmt.Println(
		// 	"Received:",
		// 	string(message),
		// )

		var incomingMessage models.Message

		err =
			json.Unmarshal(
				message,
				&incomingMessage,
			)

		if err != nil {

			fmt.Println(
				"JSON Parse Error:",
				err,
			)

			continue
		}

		fmt.Println(
			"Message Type:",
			incomingMessage.Type,
		)

		switch incomingMessage.Type {

		case "GET_BOT_MOVE":
			if len(incomingMessage.Content) != 42 {
				fmt.Println("Invalid board state length received:", len(incomingMessage.Content))
				continue
			}

			var board [6][7]int
			for i, char := range incomingMessage.Content {
				row := i / 7
				col := i % 7
				board[row][col] = int(char - '0')
			}

			difficulty := incomingMessage.Difficulty
			if difficulty == "" {
				difficulty = "MEDIUM"
			}

			botColumn := game.ChooseColumn(board, difficulty)

			response := models.Message{
				Type:   "BOT_MOVE_RESPONSE",
				Column: botColumn,
			}

			responseBytes, err := json.Marshal(response)
			if err != nil {
				fmt.Println("Failed to marshal bot response:", err)
				continue
			}

			conn.WriteMessage(messageType, responseBytes)
			continue

		case "RESTART_REQUEST":
			room := rooms.Rooms[client.RoomID]
			if room != nil && room.GameState != nil {
				game.ResetState(room.GameState)
				rooms.StartGame(room)
			}

		// case "MAKE_MOVE":

		// 	fmt.Println(
		// 		"Player move:",
		// 		incomingMessage.Column,
		// 	)

		// 	moveResponse :=
		// 		models.Message{
		// 			Type: "MOVE_MADE",
		// 			Player: client.ID,
		// 			Column:
		// 				incomingMessage.Column,
		// 		}

		// 	responseBytes, err :=
		// 		json.Marshal(
		// 			moveResponse,
		// 		)

		// 	if err != nil {
		// 		continue
		// 	}

		// 	rooms.BroadcastToRoom(
		// 		client.RoomID,
		// 		responseBytes,
		// 	)
		// }

		case "MAKE_MOVE":

			room :=
				rooms.Rooms[client.RoomID]

			if room == nil { //
				fmt.Println(
					"Room not found!",
				)
				continue
			}

			playerNumber := 1

			if len(room.Players) < 2 {
				fmt.Println(
					"Wait for opponent to join!",
				)
				continue
			}

			if room.Players[1].ID ==
				client.ID {

				playerNumber = 2
			}

			if incomingMessage.Column < 0 || incomingMessage.Column >= 7 {
				fmt.Printf("Out of bounds column received: %d\n", incomingMessage.Column)
				errorResponse := models.Message{
					Type:    "MOVE_ERROR",
					Content: "Column index out of bounds",
				}
				responseBytes, _ := json.Marshal(errorResponse)
				conn.WriteMessage(messageType, responseBytes)
				continue
			}

			validMove, row :=
				game.MakeMove(
					room.GameState,
					incomingMessage.Column,
					playerNumber,
				)

			if !validMove {
				fmt.Println("Invalid move")
				errorResponse := models.Message{
					Type:    "MOVE_ERROR",
					Content: "Move rejected by game engine",
				}
				responseBytes, _ := json.Marshal(errorResponse)
				conn.WriteMessage(messageType, responseBytes)
				continue
			}

			winner :=
				game.CheckWinner(
					room.GameState,
					row,
					incomingMessage.Column,
					playerNumber,
				)

			if winner {

				room.GameState.IsGameOver = true

				room.GameState.Winner =
					playerNumber

				gameOverMessage := models.Message{
					Type: "GAME_OVER",
					Content: fmt.Sprintf(
						"Player %d wins",
						playerNumber,
					),
				}

				gameOverBytes, _ := json.Marshal(gameOverMessage)

				for _, p := range room.Players {
					p.Conn.WriteMessage(
						websocket.TextMessage,
						gameOverBytes,
					)
				}
			} else if game.IsBoardFull(room.GameState.Board) {
				room.GameState.IsGameOver = true
				room.GameState.Winner = 0

				drawMessage := models.Message{
					Type:    "GAME_DRAW",
					Content: "Draw Game",
				}

				drawBytes, _ := json.Marshal(drawMessage)

				for _, p := range room.Players {
					p.Conn.WriteMessage(
						websocket.TextMessage,
						drawBytes,
					)
				}
			}

			moveResponse :=
				models.Message{
					Type:   "MOVE_MADE",
					Player: fmt.Sprintf("%d", playerNumber),
					Column: incomingMessage.Column,
					Content: fmt.Sprintf(
						"%d",
						room.GameState.Winner,
					),
				}

			responseBytes, err :=
				json.Marshal(
					moveResponse,
				)

			if err != nil {
				continue
			}

			rooms.BroadcastToRoom(
				client.RoomID,
				responseBytes,
			)
		}

		// err =
		// conn.WriteMessage(
		// 	messageType,
		// 	[]byte(
		// 		"Server received: "+
		// 			string(message),
		// 	),
		// )

		response := models.Message{
			Type:    "SERVER_RESPONSE",
			Content: "Message received successfully",
		}

		responseBytes, err :=
			json.Marshal(response)

		if err != nil {

			fmt.Println(
				"JSON Marshal Error:",
				err,
			)

			continue
		}

		err =
			conn.WriteMessage(
				messageType,
				responseBytes,
			)

		if err != nil {

			fmt.Println(
				"Write error:",
				err,
			)

			break
		}

		// if err != nil {
		// 	fmt.Println(
		// 		"Write error:",
		// 		err,
		// 	)

		// 	break
		// }
	}
}

package rooms

import (
	"fmt"
	"sync"

	"connect4-backend/game"
	"connect4-backend/models"

	"encoding/json"

	"github.com/google/uuid"
)

var Rooms = make(map[string]*models.Room)

var Mutex sync.Mutex

var WaitingRoom *models.Room

// func AssignPlayerToRoom(
// 	client *models.Client,
// ) *models.Room {

// 	Mutex.Lock()
// 	defer Mutex.Unlock()

// 	if WaitingRoom == nil {

// 		roomID :=
// 			uuid.New().String()

// 		room := &models.Room{
// 			ID: roomID,
// 			GameState: &game.GameState{
// 				CurrentPlayer: 1,
// 			},
// 		}

// 		room.Players =
// 			append(
// 				room.Players,
// 				client,
// 			)

// 		Rooms[roomID] = room

// 		WaitingRoom = room

// 		fmt.Println(
// 			"Created waiting room:",
// 			roomID,
// 		)

// 		return room
// 	}

// 	WaitingRoom.Players =
// 		append(
// 			WaitingRoom.Players,
// 			client,
// 		)

// 	WaitingRoom.IsGameLive = true

// 	room := WaitingRoom

// 	fmt.Println(
// 		"Match found in room:",
// 		room.ID,
// 	)

// 	WaitingRoom = nil
// 	go StartGame(room)

// 	return room
// }

func AssignPlayerToRoom(
	player *models.Client,
) *models.Room {

	Mutex.Lock()
	defer Mutex.Unlock()

	for _, room := range Rooms {

		if len(room.Players) == 1 {

			room.Players =
				append(
					room.Players,
					player,
				)

			player.RoomID =
				room.ID

			room.IsGameLive = true
			room.GameState = &game.GameState{
				CurrentPlayer: 1,
			}

			fmt.Println(
				"Match found in room:",
				room.ID,
			)
			fmt.Println(
				"Room player count:",
				len(room.Players),
			)

			go StartGame(room)

			return room
		}
	}

	roomID :=
		uuid.New().String()

	newRoom :=
		&models.Room{
			ID: roomID,
			Players: []*models.Client{
				player,
			},
		}

	Rooms[roomID] =
		newRoom

	player.RoomID =
		roomID

	fmt.Println(
		"Created waiting room:",
		roomID,
	)

	return newRoom
}

func StartGame(
	room *models.Room,
) {

	for index, player := range room.Players {

		playerNumber := index + 1

		startMessage :=
			models.Message{
				Type: "GAME_START",
				Player: fmt.Sprintf(
					"%d",
					playerNumber,
				),
				RoomID: room.ID,
			}

		messageBytes, err :=
			json.Marshal(
				startMessage,
			)

		if err != nil {
			continue
		}

		fmt.Println("Sending GAME_START")
		fmt.Println("Sending to player:", player.ID)

		player.Conn.WriteMessage(
			1,
			messageBytes,
		)
	}

	fmt.Println(
		"Game started:",
		room.ID,
	)
}

func CreateRoom() *models.Room {
	roomID :=
		uuid.New().String()

	room := &models.Room{
		ID: roomID,
	}

	Mutex.Lock()

	Rooms[roomID] = room

	Mutex.Unlock()

	fmt.Println(
		"Room created:",
		roomID,
	)

	return room
}

func AddPlayerToRoom(
	room *models.Room,
	client *models.Client,
) {
	Mutex.Lock()

	room.Players =
		append(
			room.Players,
			client,
		)

	Mutex.Unlock()

	fmt.Println(
		"Player joined room:",
		room.ID,
	)
}

func BroadcastToRoom(
	roomID string,
	message []byte,
) {
	room, exists :=
		Rooms[roomID]

	if !exists {
		return
	}

	for _, player := range room.Players {

		err :=
			player.Conn.WriteMessage(
				1,
				message,
			)

		if err != nil {

			fmt.Println(
				"Broadcast error:",
				err,
			)
		}
	}
}

func DeleteRoom(
	roomID string,
) {

	Mutex.Lock()
	defer Mutex.Unlock()

	delete(
		Rooms,
		roomID,
	)

	fmt.Println(
		"Room deleted:",
		roomID,
	)
}

func NotifyOpponentDisconnected(
	room *models.Room,
	disconnectedPlayerID string,
) {

	for _, player := range room.Players {

		if player.ID ==
			disconnectedPlayerID {

			continue
		}

		message :=
			models.Message{
				Type:    "PLAYER_DISCONNECTED",
				Content: "Opponent disconnected",
			}

		messageBytes, err :=
			json.Marshal(message)

		if err != nil {
			continue
		}

		player.Conn.WriteMessage(
			1,
			messageBytes,
		)
	}
}

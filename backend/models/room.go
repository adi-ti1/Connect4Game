package models
import "connect4-backend/game"

// type Room struct {
// 	ID      string
// 	Players []*Client
// 	IsGameLive bool
// }

type Room struct {
	ID          string
	Players     []*Client
	IsGameLive  bool
	GameState   *game.GameState
}
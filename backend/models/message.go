package models
//what it does: it defines the structure of the messages that are sent between the client and the server
type Message struct {
	Type       string `json:"type"`
	Player     string `json:"player,omitempty"`
	Column     int    `json:"column"`
	Content    string `json:"content,omitempty"`
	RoomID     string `json:"roomId,omitempty"`
	Difficulty string `json:"difficulty,omitempty"`
}
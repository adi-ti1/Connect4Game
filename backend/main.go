package main

import (
	"fmt"
	"log"
	"net/http"
	"os"

	"connect4-backend/websocket"
)

func main() {
	// Fetch port from environment variable, default to 8080
	port := os.Getenv("PORT")
	if port == "" {
		port = "8080"
	}

	// Root handler so visitors opening http://<IP> in their browser see a status page
	http.HandleFunc("/", func(w http.ResponseWriter, r *http.Request) {
		fmt.Fprintf(w, "Connect4 WebSocket Server is running successfully on port %s!", port)
	})

	// WebSocket handler for the game client
	http.HandleFunc("/ws", websocket.HandleConnections)

	fmt.Printf("WebSocket server running on port %s\n", port)

	log.Fatal(http.ListenAndServe(":"+port, nil))
}

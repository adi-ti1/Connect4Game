package websocket

import (
	"sync"

	"connect4-backend/models"
)

var clients = make(map[string]*models.Client)

var mutex sync.Mutex

# 🎮 Connect 4 Game

[![Live Server](https://img.shields.io/badge/Render-Live%20Backend-brightgreen?logo=render)](https://connect4game-wu6g.onrender.com)
[![Engine](https://img.shields.io/badge/Engine-Axmol-blue)](https://axmol.dev)
[![Backend](https://img.shields.io/badge/Backend-Go-00ADD8?logo=go)](https://golang.org)
[![Platform](https://img.shields.io/badge/Platform-Cross--Platform-orange)](#)

A cross-platform **Connect 4** game featuring smooth animations, interactive gameplay, single-player vs AI bot, and real-time online multiplayer powered by a Go WebSocket backend.

---

## 🌐 Live Deployed Server

The backend WebSocket and matchmaking server is live and deployed on Render:

🔗 **[https://connect4game-wu6g.onrender.com](https://connect4game-wu6g.onrender.com)**  
*WebSocket endpoint:* `wss://connect4game-wu6g.onrender.com/ws`

---

## 📖 About the Game

Connect 4 is a classic two-player connection strategy game played on a 7-column, 6-row vertical grid:
- Players take turns dropping their colored discs from the top into a chosen column.
- The pieces fall straight down, occupying the lowest available space within the column.
- **Objective:** Be the first player to form a horizontal, vertical, or diagonal line of four consecutive discs to win!

### ✨ Key Features
- **🌐 Online Multiplayer:** Real-time room creation, player matchmaking, and move synchronization over WebSockets.
- **🤖 Single Player vs AI Bot:** Play offline against an intelligent bot with tactical offense and defense algorithms.
- **⚡ High-Performance Go Backend:** Lightweight, concurrent game room manager handling player turns, win validation, and reconnection.
- **🎨 Cross-Platform Client:** Native C++ client built on the modern Axmol game engine with smooth animations and sound effects.

---

## 🛠️ Tech Stack

- **Game Client:** C++20, [Axmol Engine](https://github.com/axmolengine/axmol)
- **Backend Server:** Go (Golang), WebSockets
- **Deployment & Hosting:** [Render](https://render.com)

---

## 🚀 Getting Started

### 1. Backend Server (Go)
To run the backend server locally:
```bash
cd backend
go run main.go
```
The server will start on port `8080` (or `PORT` environment variable).

### 2. Client Application (Axmol / C++)
To build and run the game client:
```bash
# Generate build files using CMake
cmake -B build
cmake --build build
```
*(Make sure Axmol engine root environment variable `AX_ROOT` is configured).*

---

## 👤 Author

- GitHub: [@adi-ti1](https://github.com/adi-ti1)

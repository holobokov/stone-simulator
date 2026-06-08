# 🗻 Stone Simulator

An interactive stone-gathering game with strategic elements. Built in C++ using the SFML library, where players control a character, collect stones, and avoid guards.

## 📋 Table of Contents

- [About](#about)
- [Features](#features)
- [Requirements](#requirements)
- [Installation](#installation)
- [Running](#running)
- [Controls](#controls)
- [Project Structure](#project-structure)
- [Technology](#technology)
- [License](#license)

## 📸 Screenshots

### Main Menu
![Main Menu](images/screenshot_menu.png)

### Gameplay
![Gameplay](images/screenshot_gameplay.png)

## 📖 About

**Stone Simulator** is a strategic game created as an academic project. Players take on the role of a protagonist who must collect stones on the map while avoiding patrolling guards. The game combines tactical planning elements with dynamic gameplay.

## ✨ Features

- 🎮 **Real-time Gameplay** - dynamic gameplay with smooth animations
- 🗺️ **Procedural Map** - multiple game levels with generated terrain
- 👤 **Character System** - player, NPCs, and guards with AI
- 🎯 **Resource Collection** - stone-gathering mechanics
- 🏃 **Artificial Intelligence** - guards patrol the map and chase the player
- 🎨 **Tilemap Graphics** - visual world created from tiles
- 📊 **Menu System** - interface for managing the game

## 🔧 Requirements

- **C++20** or newer
- **CMake 3.28** or newer
- **SFML 3.0.2** (automatically downloaded by CMake)
- Compiler: GCC, Clang, or MSVC

### Linux Dependencies (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install -y \
    build-essential \
    cmake \
    libxrandr-dev \
    libxcursor-dev \
    libxi-dev \
    libudev-dev \
    libfreetype-dev \
    libflac-dev \
    libvorbis-dev \
    libgl1-mesa-dev \
    libegl1-mesa-dev
```

## 📥 Installation

### 1. Clone the Repository

```bash
git clone https://github.com/yourusername/stone-simulator.git
cd stone-simulator
```

### 2. Configure CMake

```bash
cmake -B build
```

### 3. Build

```bash
cmake --build build
```

The executable will be located at `build/bin/main`

## 🎮 Running

### From Command Line

```bash
./build/bin/main
```

### From IDE

- **CLion**: Open the project and press `Shift+F10`
- **VS Code**: Use the CMake Tools extension
- **Visual Studio**: Run as a regular CMake project

## ⌨️ Controls

| Key | Action |
|-----|--------|
| `↑ ↓ ← →` / `WASD` | Move character |
| `ESC` | Exit game |
| `LMB` | Collect stone (nearby) |

## 📁 Project Structure

```
stone-simulator/
├── src/
│   ├── main.cpp                 # Application entry point
│   ├── Display.cpp/h            # Display management
│   ├── GameWorld.cpp/h          # Game world logic
│   ├── GameTile.h               # Map tile definition
│   ├── Menu.cpp/h               # Game menu system
│   ├── Structs.h                # Data structures
│   ├── character/               # Character module
│   │   ├── Character.cpp/h      # Base character class
│   │   ├── Player.cpp/h         # Player class
│   │   ├── NPC.cpp/h            # NPCs
│   │   └── Guard.cpp/h          # Guards
│   ├── constants/               # Game constants
│   │   ├── TilesConstants.h
│   │   ├── CharacterConstants.h
│   │   ├── MapConstants.h
│   │   ├── DisplayConstants.h
│   │   └── Paths.h
│   └── util/
│       └── Concepts.h           # C++20 Concepts
├── images/                      # Graphics assets
├── CMakeLists.txt              # CMake configuration
├── LICENSE.md                  # License
└── README.md                   # This file
```

## 🛠️ Technology

- **Language**: C++20
- **Libraries**: SFML 3.0.2 (graphics and windowing)
- **Build System**: CMake 3.28+
- **Architecture**: OOP with polymorphism and templates

## 📝 License

This project is released under the MIT License. See [LICENSE.md](LICENSE.md) for details.

---

**Author**: Academic Project  
**Status**: ✅ Actively Developed

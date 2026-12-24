# 🌻 Plants vs. Zombies — C Game Project

A 2D tower-defense game inspired by the original **Plants vs. Zombies**, developed in C using the [raylib](https://www.raylib.com/) graphics library.

This project was developed as part of the **Basic Programming** course at Amirkabir University of Technology (AUT).

---

## 🎮 Game Preview

\<!-- Add your main game screenshot below -->

\<p align="center">   \<img src="assets/screenshots/game-preview\.png" width="85%" alt="Main game preview"/> \</p>

\<p align="center">   \<i>Gameplay preview — Replace this image with an actual screenshot of the game.\</i> \</p>

## 📖 Overview

The game is based on the classic tower-defense concept of Plants vs. Zombies. Players defend their garden against incoming enemies by selecting and placing different types of plants.

Each plant has its own abilities and behavior. Players must manage resources, choose suitable defensive strategies, and prevent zombies from reaching the end of the garden.

The game features four playable episodes, each introducing different gameplay scenarios and challenges.

## ✨ Features

- **Four Episodes:** Multiple game modes with different gameplay scenarios.
- **Multiple Plant Types:** Different plants with individual abilities and behaviors.
- **Zombie System:** Enemy spawning, movement, animations, attacks, and health management.
- **Sun Resource System:** Collect suns and manage resources during gameplay.
- **Projectile Mechanics:** Plant attacks, projectile movement, and collision detection.
- **Special Abilities:** Explosive attacks, temporary effects, and defensive mechanics.
- **Animation System:** Animated plants and enemies.
- **Audio System:** Background music and sound effects.
- **Game State Management:** Main menu, episode selection, gameplay, victory, and defeat screens.

## 🖼️ Screenshots

### Main Menu

\<!-- Add main menu screenshot -->

\<p align="center">   \<img src="assets/screenshots/main-menu.png" width="75%" alt="Main menu"/> \</p>

### Gameplay

\<!-- Add gameplay screenshot -->

\<p align="center">   \<img src="assets/screenshots/gameplay.png" width="75%" alt="Gameplay"/> \</p>



## 🛠️ Technologies

| Technology | Purpose                          |
| ---------- | -------------------------------- |
| C (C99)    | Core programming language        |
| raylib 5.5 | Graphics, input, and audio       |
| CMake      | Build configuration              |
| MinGW      | C compiler and build environment |

## 📁 Project Structure

```text
plants-vs-zombie/
│
├── src/
│   ├── ep1.c
│   ├── background.c
│   ├── sun.c
│   ├── plants.c
│   ├── zombie_cutter.c
│   └── ...
│
├── assets/
│   └── screenshots/
│       ├── game-preview.png
│       ├── main-menu.png
│       ├── gameplay.png
│       ├── plants-and-abilities.png
│       ├── zombie-interactions.png
│       └── game-over.png
│
├── raylib/
├── CMakeLists.txt
├── CMakePresets.json
├── README.md
└── .gitignore
```

## ⚙️ Requirements

To build and run the project, you need:

- Windows (64-bit)
- GCC / MinGW
- CMake 3.20 or newer
- raylib 5.5 (Windows MinGW package)

## 🚀 Build and Run

### 1. Clone the repository

```bash
git clone https://github.com/ensiebah/plants-vs-zombie.git
cd plants-vs-zombie
```

### 2. Configure the project

```bash
cmake --preset mingw-debug
```

### 3. Build the game

```bash
cmake --build --preset build-debug
```

### 4. Run the game

```bash
.\out\build\mingw-debug\ep1.exe
```

**Note:** MinGW must be available at `C:/MinGW/bin`, as configured in the provided CMake presets.

## 🧩 Implementation Highlights

The project is organized into separate C source and header modules to keep different game responsibilities organized.

- **Game Management:** Handles the main game loop, episode selection, and transitions between game states.
- **Plant Management:** Implements plant placement, animations, attacks, cooldowns, and special abilities.
- **Zombie Management:** Handles enemy spawning, movement, attacking behavior, and health.
- **Resource Management:** Implements sun generation, collection, and resource tracking.
- **Background and Audio:** Manages game backgrounds, textures, music, and sound effects.

## 🎯 Learning Outcomes

Through this project, I practiced and strengthened my understanding of:

- Modular programming in C
- Structures, arrays, and pointers
- Game loops and state management
- Collision detection and interaction systems
- Animation and time-based updates
- Resource management and memory handling
- Working with an external graphics library

## 🎓 Academic Context

**Course:** Basic Programming
**University:** Amirkabir University of Technology (AUT)
**Project Type:** Course Project
**Programming Language:** C

## 👩‍💻 Author

**Ensie Bahrevar**

B.Sc. Student in Computer Engineering
Amirkabir University of Technology (AUT)

GitHub: [@ensiebah](https://github.com/ensiebah)

---

*An independent course project inspired by Plants vs. Zombies, developed for learning and practical experience with C programming and game development.*

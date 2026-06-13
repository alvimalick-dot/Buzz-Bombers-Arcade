# Buzz Bombers (SFML Arcade Game)

An interactive, 2D arcade-style shooter built in C++ using the **Simple and Fast Multimedia Library (SFML)**. [cite_start]This project was developed as part of the **CS1002: Programming Fundamentals** curriculum (Fall 2024) to recreate the classic 1983 Intellivision title by Mattel Electronics[cite: 3, 6, 10].

## 🎮 Gameplay Overview
[cite_start]You control a **Spray Can** at the bottom of the screen defending a garden against invading swarms of **Buzz Bombers** (Bees) before they fly down to pollinate the ground[cite: 10, 23, 31, 32]. 

* [cite_start]**Worker Bees (Yellow):** Move across the screen in invisible flight paths ("tiers")[cite: 40, 45]. [cite_start]Blasting them drops a **Yellow Honeycomb**[cite: 46].
* [cite_start]**Killer Bees (White):** Dive much faster and do not bounce off honeycombs[cite: 49, 50, 56]. [cite_start]Blasting them drops a premium **Red Honeycomb**[cite: 55].
* [cite_start]**The Hummingbird:** Your friendly ally who darts across the screen to eat honeycombs, automatically generating massive score multipliers based on the grid tier height[cite: 24, 25, 60, 61]. [cite_start]Be careful—spraying the hummingbird makes her sick (turns green) and briefly retreats[cite: 63, 64]!
* [cite_start]**Beehives:** If worker bees are left trapped by surrounding obstacles, they build high-scoring Beehives[cite: 26, 74].

## 🚀 Key Features Implemented

* **Multi-Level Difficulty Curve:**
  * [cite_start]**Level 1:** 20 Regular Worker Bees and 3 pre-generated honeycombs[cite: 106].
  * [cite_start]**Level 2:** 15 Regular Bees, 5 Fast Killer Bees, and 9 honeycombs[cite: 107].
  * [cite_start]**Level 3:** 20 Regular Bees, 10 Fast Killer Bees, and 15 honeycombs[cite: 108].
  * **Level 4 (Custom Boss Level):** 20 Regular Bees, 15 Fast Killer Bees, and an advanced **Power-Up Matrix**.
* [cite_start]**Dynamic Ammo & Life System:** The spray can features 56 sprays per life[cite: 35]. [cite_start]The HUD spray level fluidly shifts color transparency based on remaining fuel[cite: 35]. 
* [cite_start]**Dynamic Grid Obstacles:** Falling bees dynamically seed and generate flower obstacles on the ground grid to restrict your lateral movement[cite: 18, 42].
* **Level 4 Power-Up Matrix:** Collect dynamic drop indicators to activate specialized states: *Speed Increases, Speed Decreases, Bullet Height Gains, and Height Penalties*. Opposite power-ups instantly cancel each other out dynamically.
* **Persistent Leaderboard:** Persistent file handling (`highscores.txt`) to automatically read, track, rank, and write the top 10 players locally.

---

## 🛠️ Prerequisites & Local Setup

To compile and run this game locally, you need to have your C++ development environment configured with SFML.

### 1. Requirements
* **IDE:** Visual Studio Code (VS Code) or Visual Studio
* **Compiler:** MinGW (GCC) for Windows
* **Library:** SFML (Graphics, Audio, System, and Window modules)

### 2. Project File Structure
For this repository to compile cleanly, ensure your project folder matches this design:
```text
├── Textures/
│   ├── Regular_bee.png
│   ├── Fast_bee.png
│   ├── honeycomb.png
│   ├── honeycomb_red.png
│   ├── bullet.png
│   └── spray.png
├── Music/
│   └── Music3.ogg
├── buzz.cpp                 # Main Source Code
├── bird.png                 # Hummingbird Sprite
├── obstacles.png            # Flower Sprite
├── Roboto-LightItalic.ttf   # Game Font
├── highscores.txt           # Generated Local Leaderboard
└── README.md

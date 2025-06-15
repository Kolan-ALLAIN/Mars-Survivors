# Mars Survivors

Mars Survivors is a tower defense game developed with Qt and C++.  
Build and upgrade buildings to defend your base against waves of enemies on Mars.

---

## Features

- Multiple building types: turrets, resource extractors, walls, and more.
- Upgrade system with increasing stats and costs.
- Resource and energy management.
- Dynamic enemy AI and combat mechanics.
- Clean, modular codebase documented with Doxygen.

---

## Project Structure


mars-survivors/
├── code/               # Source code and game logic
│   ├── buildings/      # Building classes
│   ├── enemies/        # Enemy classes and AI
│   ├── projectiles/    # Bullets and effects
│   ├── screens/        # UI and game screens
│   ├── database/       # Game data (stats, costs, etc.)
│   └── docs/           # Doxygen-generated documentation
├── images/             # Game assets (textures, sprites)
└── README.md           # This file


---

## Requirements

- Qt 6.x (tested with Qt 6.9.1)
- C++17 compatible compiler (MinGW, MSVC, etc.)

---

## How to Build

1. Open the project in Qt Creator.
2. Select the appropriate build kit (e.g., Desktop Qt 6.9.1 MinGW 64-bit).
3. Build and run the project.

> **Note:** Pre-built versions of the game are attached to the releases for easy access.

---

## Accessing Documentation

The code documentation is available in HTML format inside the `code/docs/html` folder.  
Open the `index.html` file in a web browser to browse the documentation.

---

## Gameplay Overview

* Place buildings strategically on the map.
* Use resources to build, repair, and upgrade your defenses.
* Defend your base against waves of enemies with different behaviors.
* Manage energy consumption to keep your buildings operational.
* Upgrade your arsenal to survive longer.

---

## Contribution

Feel free to submit bug reports, feature requests, or pull requests.  
Please follow the existing code style and document your changes.

---

## Contact

Created by Simon Plault.  
For any questions or suggestions, contact: Splault@etudiant.univ-lr.fr

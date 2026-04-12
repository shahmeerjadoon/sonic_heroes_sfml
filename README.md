# Sonic the Hedgehog - OOP Project

A 2D platformer game built using C++ and the SFML library. This project was created as an Object-Oriented Programming (OOP) assignment and features classic Sonic mechanics, multiple playable characters, and diverse levels.

## Features
- **3 Playable Characters**: Choose between Sonic, Tails, and Knuckles, each with their own unique abilities.
- **Multiple Levels**: Progress through carefully designed levels featuring variable movement physics.
- **Enemies and Bosses**: Dodge or defeat classic enemies like Motobug, Crabmeat, Beebot, and BatBrain, culminating in a Boss fight!
- **Collectibles & Powerups**: Gather rings, power-ups, and extra lives to boost your score and survivability.
- **Interactive UI & Menus**: Full-featured menu system with volume control, sound toggles, name input, and an in-game HUD (Score, HP, etc).
- **Clean Architecture**: Designed entirely with OOP principles including encapsulation, inheritance, and polymorphism for Entities, Players, and Game States.

## Screenshots

*(Add your screenshots to the `screenshots/` folder, making sure the names match the ones below or update the links here)*

*Placeholder for Main Menu:*
![Main Menu](screenshots/menu.png)

*Placeholder for Gameplay:*
![Gameplay Screenshot](screenshots/gameplay1.png)

*Placeholder for Boss Fight:*
![Boss Fight](screenshots/gameplay2.png)

## Requirements
- **C++ Compiler** supporting C++17
- **SFML 2.5+**: You must download and link the [SFML Library](https://www.sfml-dev.org/) manually to compile this code.

## How to Build 
Because this repository contains only the pure C++ source code and game assets, **you must connect SFML yourself** in your IDE/Compiler of choice.

1. Download the SFML library for your compiler (e.g. MSVC or MinGW GCC).
2. Clone this repository.
3. Open the folder in your IDE or code editor.
4. Add the SFML `include` folder to your project's include directories.
5. Add the SFML `lib` folder to your project's library directories.
6. Link the following SFML modules: `sfml-graphics`, `sfml-window`, `sfml-audio`, and `sfml-system`.
7. Build the project and ensure the necessary SFML DLLs are in the same folder as your generated `.exe` file before running!

## Controls
- **Movement/Menu Navigation**: Arrow Keys
- **Select/Confirm**: Enter
- **Switch Player (Sonic/Tails/Knuckles)**: Tab
- **Special Ability**: Space
- **Pause/Exit**: Escape

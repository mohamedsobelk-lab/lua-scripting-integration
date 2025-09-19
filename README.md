# Custom Lua Scripting Integration Demo

A practical demonstration of embedding a scripting language (Lua) into a C++ game engine to enable data-driven gameplay logic. This project showcases how gameplay rules, parameters, and behaviors can be offloaded from hardcoded C++ to external scripts, empowering designers and enabling rapid iteration.

## Features & Demonstrations

This project demonstrates the following engine programming concepts highly relevant to a Engine Programmer role:

| Feature Implemented | Engine Programming Concept Demonstrated | Relevance to Role (e.g., Northlight Engine) |
| :--- | :--- | :--- |
| **Lua State Management** | **Scripting System Architecture**: Initialization, lifecycle management, and shutdown of an embedded Lua VM. | Core responsibility. Engines rely on robust scripting backends for gameplay and tools. |
| **C++ <-> Lua Binding** | **Systems Integration**: Using `sol2` to seamlessly expose C++ classes, functions, and data to Lua and vice-versa. | Critical for creating the "glue" between high-performance engine systems and designer-friendly scripts. |
| **Runtime Script Execution** | **Data-Driven Design**: Loading and executing `.lua` files at runtime to control game parameters (speed, gravity) and logic (spawn rules). | Fundamental to modern workflows. Allows tuning without recompilation, a key requirement in large projects. |
| **Calling C++ from Lua** | **Engine API Exposure**: Providing a safe, controlled API (e.g., `GameInstance:spawnEnemy()`) for scripts to trigger engine functionality. | Shows understanding of how to structure engine systems for accessibility by other disciplines (Design, QA). |
| **Calling Lua from C++** | **Gameplay Logic Abstraction**: Invoking Lua functions (e.g., `UpdateSpawner()`) within the C++ game loop to delegate decision-making. | Demonstrates moving logic out of the engine core, a key step in building a flexible, scalable engine. |
| **sol2 Library Integration** | **Third-Party Library Management**: Effective use of a modern, header-only library to solve a complex problem, avoiding brittle manual binding code. | Practical experience evaluating and integrating external tech into a codebase is highly valuable. |

## Prerequisites & Dependencies

*   **Visual Studio 2022** with C++ workload
*   **SFML 2.6.0** (Graphics, Window, System modules) - [Download here](https://www.sfml-dev.org/download.php)
*   **Lua 5.4.6** (Source Code or Precompiled Library) - [Download here](https://www.lua.org/ftp/)
*   **sol2 v3.2.3** (Header-only library) - [Download here](https://github.com/ThePhD/sol2/releases)

## Project Setup & Build Instructions

### 1. Acquire Dependencies

1.  **SFML:**
    *   Download the **precompiled binaries for Visual C++ 17 (2022) - 64-bit**.
    *   Extract the SFML folder to a known location (e.g., `C:/libs/SFML-2.6.0`).

2.  **Lua:**
    *   **Option A (Recommended - Precompiled):** Download the **Windows binary** `lua-5.4.6_Win64_bin.zip`.
        *   Extract it. Inside, you will find an `include/` folder and a `lua54.lib` file.
    *   **Option B (From Source):** Download the **Windows source** `lua-5.4.6_Win64_src.zip`.
        *   Open a Visual Studio command prompt, navigate to the `src/` directory, and run `cl /MD /O2 /c /DLUA_BUILD_AS_DLL *.c`.
        *   Run `del lua.obj luac.obj` to remove the interpreter/compiler objects.
        *   Run `link /DLL /IMPLIB:lua54.lib /OUT:lua54.dll *.obj` to create the DLL and import library.
        *   You now have `lua54.dll`, `lua54.lib`, and the header files in `src/`.

3.  **sol2:**
    *   Download the latest release (`sol-3.2.3.zip`). It is a header-only library.
    *   Extract the archive. The single required header is in the `include` folder.

### 2. Visual Studio 2022 Configuration

1.  **Create a New Project:** Create a new Visual C++ **Empty Project**. Set the configuration to **x64 Release**.
2.  **Copy Source Files:** Add the provided `.h` and `.cpp` files from the `src/` folder to your project in Visual Studio.
3.  **Setup Include Directories:**
    *   Go to *Project Properties > C/C++ > General > Additional Include Directories*.
    *   Add the paths to:
        *   `$(PATH_TO_SFML)/include`
        *   `$(PATH_TO_LUA)/include` (e.g., `C:/libs/lua-5.4.6/include`)
        *   `$(PATH_TO_SOL2)/include` (e.g., `C:/libs/sol-3.2.3/include`)
        *   `./lib/sol` (if you copied sol2 into your project's `lib` folder)
4.  **Setup Library Directories:**
    *   Go to *Project Properties > Linker > General > Additional Library Directories*.
    *   Add the paths to:
        *   `$(PATH_TO_SFML)/lib` (e.g., `C:/libs/SFML-2.6.0/lib`)
        *   `$(PATH_TO_LUA)/lib` (or the folder containing `lua54.lib`)
5.  **Link Libraries:**
    *   Go to *Project Properties > Linker > Input > Additional Dependencies*.
    *   Add: `sfml-graphics.lib; sfml-window.lib; sfml-system.lib; lua54.lib;`
6.  **Copy DLLs:**
    *   Copy `sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll` from `SFML/bin` to your project's output directory (where the `.exe` is built).
    *   Copy `lua54.dll` (if you built it) to the same directory.

### 3. Project Folder Structure

Organize your project directory as follows before building:
```
Your Project Root/
├── src/           (All .h and .cpp files go here)
├── scripts/       (game_config.lua, enemy_logic.lua)
├── lib/
│   ├── sol/       (Extract sol2 here)
│   └── lua/       (Copy lua include folder and lua54.lib here)
├── assets/        (Place a font file, e.g., arial.ttf, here)
└── (Visual Studio .sln and .vcxproj files)
```

### 4. Build and Run

1.  Ensure all dependencies are correctly linked.
2.  Build the project in **Release x64** mode.
3.  Run the executable. Use **W, A, S, D** to move the blue player cube and **SPACE** to jump.
4.  **Modify `scripts/game_config.lua` or `scripts/enemy_logic.lua` while the application is running and see the changes take effect immediately upon script reload (triggered by closing and restarting the app for this demo).** Try changing `jumpForce`, `spawnInterval`, or the `message`.

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)

## License

This project is for portfolio purposes and licensed under the MIT License - see the [LICENSE](LICENSE) file for details. Also, libraries used (SFML, Lua, sol2) have their own licenses. Please respect them.

Copyright (c) 2024 Mohamed Sobhy Elkharashy

#ifndef GAME_H
#define GAME_H

//#include <SFML/Graphics.hpp>

#include "LuaManager.h"
#include "Components.h"

#include <vector>
#include <memory>


class Game {
public:
    Game();
    ~Game() = default;


    bool Initialize();
    void Run();
    void Shutdown();

    // Lua-callable functions
    void SpawnEnemy(float x, float y);

    // Public for simplicity in this demo. In a full ECS, access would be controlled.
    std::vector<std::unique_ptr<Entity>> entities;
    LuaManager luaManager;

private:

    void ProcessInput();
    void Update(float deltaTime);
    void Render();

    void LoadScripts();

    const std::string windowTitle = "Lua Scripting Integration Demo";
    sf::RenderWindow window;

    std::optional<sf::Event> globalEvent; //creates an event object, events include mouse clicks, mouse movement, keyboard presses, etc..

    std::unique_ptr<sf::Text> infoText; // Change to a pointer

    bool isRunning = false;
};

#endif // GAME_H

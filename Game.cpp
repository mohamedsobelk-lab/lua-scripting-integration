
#include "Game.h"
#include <iostream>

Game::Game() : window(sf::VideoMode({800, 600}), windowTitle, sf::Style::Close) {
    // infoText is now a unique_ptr, which is automatically initialized to nullptr
    // No need to initialize it in the constructor list
}

void Game::LoadScripts() {
    // COMMENT OUT temporarily to test if binding works without scripts

    // Execute the Lua configuration script
    luaManager.GetState().script_file("scripts/game_config.lua");
    std::cout << "Loaded game_config.lua\n";

    // Execute the Lua enemy logic script
    luaManager.GetState().script_file("scripts/enemy_logic.lua");
    std::cout << "Loaded enemy_logic.lua\n";

    std::cout << "Script loading skipped for debugging" << std::endl;
}

bool Game::Initialize() {
    std::cout << "=== Game::Initialize() START ===" << std::endl;
    isRunning = true;
    window.setFramerateLimit(60);

    // Load a font for debug text
    static sf::Font g_font; // Make static to load only once
    if (!g_font.openFromFile("C:/Windows/Fonts/Arial.ttf")) {
        std::cerr << "Error: Could not load font. Please place a font file in the 'assets' folder.\n";
        return false;
    }
    std::cout << "Font loaded" << std::endl;

    // Now initialize the infoText with the loaded font
    infoText = std::make_unique<sf::Text>(g_font); // a font is required to make a text object // Use the pre-loaded font
    infoText->setCharacterSize(16);
    infoText->setFillColor(sf::Color::White);
    infoText->setStyle(sf::Text::Bold | sf::Text::Underlined);
    infoText->setPosition({10, 10});

    // Initialize the Lua manager and bind this Game instance to it
    std::cout << "About to initialize LuaManager..." << std::endl;
    //if (!luaManager.Initialize()) {
    if (!luaManager.Initialize(this)) {
        std::cerr << "Failed to initialize Lua manager!\n";
        return false;
    }
    std::cout << "LuaManager initialized successfully" << std::endl;

    // Load and run Lua script
    try {

        // Load configuration and logic from Lua scripts
        std::cout << "About to load scripts..." << std::endl;
        LoadScripts();
        std::cout << "Lua scripts executed successfully!\n";
        //std::cout << "Scripts loaded successfully" << std::endl;

        // Create the player entity
        auto player = std::make_unique<Entity>();
        player->transform.position = sf::Vector2f(400, 300);
        player->transform.scale = sf::Vector2f(1.0f, 1.0f);
        player->sprite.shape.setSize(sf::Vector2f(30, 50));
        player->sprite.shape.setFillColor(sf::Color::Blue);
        player->sprite.shape.setOrigin({15, 25}); // Center the origin
        player->tag = "Player";
        std::cout << "Player entity created" << std::endl;

        /*
        // Test calling Lua function
        sol::function test_func = luaManager.GetState()["test_lua_version"];
        if (test_func.valid()) {
            std::string result = test_func();
            std::cout << "Lua function returned: " << result << "\n";
        }
        */

        // Get initial movement speed from Lua
        sol::table playerConfig = luaManager.GetState()["PlayerConfig"];
        player->movement.speed = playerConfig["speed"];
        player->movement.jumpForce = playerConfig["jumpForce"];

        entities.push_back(std::move(player));
    }
    catch (const sol::error& e) {
        std::cerr << "Lua error: " << e.what() << std::endl;
    }

    std::cout << "=== Game::Initialize() COMPLETE ===" << std::endl;
    std::cout << "Game Initialized Successfully. Controls: W, A, S, D to move. SPACE to jump.\n";
    return true;
}


void Game::SpawnEnemy(float x, float y) {
    auto enemy = std::make_unique<Entity>();
    enemy->transform.position = sf::Vector2f(x, y);
    enemy->transform.scale = sf::Vector2f(1.0f, 1.0f);
    enemy->sprite.shape.setSize(sf::Vector2f(25, 25));
    enemy->sprite.shape.setFillColor(sf::Color::Red);
    enemy->sprite.shape.setOrigin({12.5f, 12.5f});
    enemy->tag = "Enemy";

    // Get enemy properties from Lua
    sol::table enemyConfig = luaManager.GetState()["EnemyConfig"];
    enemy->movement.speed = enemyConfig["speed"];

    entities.push_back(std::move(enemy));
    std::cout << "Spawned enemy at (" << x << ", " << y << ")\n";
}


void Game::Run() {
    sf::Clock clock;

    while (isRunning && window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();
        ProcessInput();
        Update(deltaTime);
        Render();
    }
}

void Game::ProcessInput() {
    while (const std::optional event = window.pollEvent()) //loop that checks for events
    {
        globalEvent = event; // Copy to global

        if (globalEvent->is<sf::Event::Closed>()) //checks if window is closed
        {
            isRunning = false;
        }
    }
}

void Game::Update(float deltaTime) {
    // Update info text
    sol::table config = luaManager.GetState()["GameConfig"];
    std::string luaMessage = config["message"];
    infoText->setString("Lua-Driven Game Demo\n" + luaMessage +
        "\nEntities: " + std::to_string(entities.size()) +
        "\nDeltaTime: " + std::to_string(deltaTime));

    // Call a Lua function to handle enemy spawning logic
    sol::function spawnLogic = luaManager.GetState()["EnemyLogic"]["UpdateSpawner"];
    spawnLogic(deltaTime, entities.size()); // Pass current time and entity count

    // Update all entities (simplified update loop)
    for (auto& entity : entities) {
        // Movement input for the player - USE REAL-TIME INPUT, NOT EVENTS
        if (entity->tag == "Player") {
            // Reset velocity first
            entity->movement.velocity.x = 0.0f;
            // Don't reset Y velocity - let gravity work continuously

            // Check key states continuously (real-time input)
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A)) entity->movement.velocity.x = -entity->movement.speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D)) entity->movement.velocity.x = entity->movement.speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W)) entity->movement.velocity.y = -entity->movement.speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S)) entity->movement.velocity.y = entity->movement.speed;

            // Jump is a one-time impulse
            static bool spaceWasPressed = false;

            // REAL-TIME check for Space key (correct way)
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Space)) {
                if (!spaceWasPressed) {
                    spaceWasPressed = true;

                    //sol::state& lua = luaManager.GetState();
                    // Call a Lua function to apply jump force
                    sol::function jumpFunc = luaManager.GetState()["PlayerConfig"]["ApplyJump"]; //lua["PlayerConfig"]["ApplyJump"];

                    if (jumpFunc.valid()) {
                        std::cout << "Lua jump function found! Calling it..." << std::endl;
                        jumpFunc(std::ref(entity->movement)); // Pass the movement component to be modified by Lua
                        //luaManager.GetState()["PlayerConfig"]["ApplyJump"](std::ref(entity->movement));
                        std::cout << "entity->movement.jumpForce = " << entity->movement.jumpForce << std::endl;

                        std::cout << "Lua jump called with reference" << std::endl;
                    } else {
                        std::cout << "ERROR: Lua jump function not found!" << std::endl;
                        // Direct jump in C++ for testing
                        //entity->movement.velocity.y = -500.0f; // Simple upward force
                    }


                    std::cout << "JUMP!" << std::endl;
                }
            } else {
                spaceWasPressed = false;
            }
        }

        // Simple physics integration
        entity->transform.position += entity->movement.velocity * deltaTime;
        entity->sprite.shape.setPosition(entity->transform.position);

        // Simple "gravity" pulled from Lua
        sol::table physicsConfig = luaManager.GetState()["PhysicsConfig"];
        float gravity = physicsConfig["gravity"];
        entity->movement.velocity.y += gravity * deltaTime;
    }
}

void Game::Render() {
    window.clear(sf::Color(45, 45, 45)); // Dark gray background

    // Draw all entities
    for (auto& entity : entities) {
        window.draw(entity->sprite.shape);
    }

    window.draw(*infoText); // Dereference the pointer
    window.display();
}

void Game::Shutdown() {
    // Clean up Lua state
    luaManager.Shutdown();
    std::cout << "Game Shut Down.\n";
}

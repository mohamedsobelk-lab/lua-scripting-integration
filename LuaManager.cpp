
#include "LuaManager.h"
#include "Game.h"

LuaManager::LuaManager() : luaState() {} // Simple default construction

LuaManager::~LuaManager() {
    Shutdown();
}

bool LuaManager::Initialize(Game* gameInstance) {

    // Prevent double initialization
    static bool initialized = false;
    if (initialized) {
        std::cerr << "LuaManager already initialized!" << std::endl;
        return true;
    }
    initialized = true;

    std::cout << "LuaManager Initialize - Start" << std::endl;

    std::cout << "Creating sol state..." << std::endl;
    luaState = sol::state();
    std::cout << "sol state created" << std::endl;

    // Open standard Lua libraries
    std::cout << "Opening libraries..." << std::endl;
    luaState.open_libraries(sol::lib::base, sol::lib::package, sol::lib::math, sol::lib::table);
    std::cout << "Libraries opened" << std::endl;

    std::cout << "Registering MovementComponent..." << std::endl;

    // Register C++ types and functions with Lua

    // 1. Expose the Game class's SpawnEnemy method
    luaState.new_usertype<Game>("Game",
        "spawnEnemy", &Game::SpawnEnemy
        );
    std::cout << "Game usertype registered" << std::endl;

    luaState.new_usertype<MovementComponent>("MovementComponent",
        // Custom getter/setter for velocity Y component
        "velocityY", sol::property(
            [](MovementComponent& mc) { return mc.velocity.y; },  // Getter
            [](MovementComponent& mc, float value) { mc.velocity.y = value; }  // Setter
        ),
        "speed", &MovementComponent::speed,
        "jumpForce", &MovementComponent::jumpForce
        );
    std::cout << "MovementComponent usertype registered" << std::endl;

    // 3. Set the global game instance (the one we were passed) so Lua can call back into C++
    luaState["GameInstance"] = gameInstance;
    std::cout << "GameInstance set in Lua" << std::endl;

    std::cout << "Lua State Initialized Successfully" << std::endl;

    return true;
}

void LuaManager::Shutdown() {
    // Optional: clear the state by assigning a new one
    luaState = sol::state();
}

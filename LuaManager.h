#ifndef LUAMANAGER_H
#define LUAMANAGER_H

#include <sol/sol.hpp>

// Forward declaration to avoid circular includes
class Game;

class LuaManager {
public:
    LuaManager();
    ~LuaManager();

    //bool Initialize();
    bool Initialize(Game* gameInstance);
    void Shutdown();

    sol::state& GetState() { return luaState; }

private:
    sol::state luaState;
};

#endif // LUAMANAGER_H

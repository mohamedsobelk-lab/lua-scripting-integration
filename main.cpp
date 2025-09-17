
#include "Game.h"

int main() {
    Game game;

    if (game.Initialize()) {
        game.Run();
    }

    game.Shutdown();

    return 0;
}

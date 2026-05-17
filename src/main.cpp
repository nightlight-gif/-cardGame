#include "game.h"
#include <ctime>

int main() {
    srand(time(NULL));
    Game game;
    game.Init();
    game.Run();
    game.Cleanup();

    return 0;
}

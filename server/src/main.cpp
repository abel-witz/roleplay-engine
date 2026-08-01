#include <enet/enet.h>
#include <iostream>
#include "game/game.h"
#include <GLFW/glfw3.h>

Game game;

int main(void) {
    if (enet_initialize () != 0)
    {
        fprintf (stderr, "An error occurred while initializing ENet.\n");
        return EXIT_FAILURE;
    }
    atexit (enet_deinitialize);

    game.InitializeServer();

    while (true) {
        game.Update();
    }

    return 0;
}
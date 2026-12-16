/*
 * Entry point of the port: platform setup, then the original game.
 */
#include "hp.h"

#include <SDL3/SDL_main.h>   /* WinMain on Windows */

int main(int argc, char **argv)
{
    if (!sys_init(argc, argv))
        return 1;
    kbd_irq = keyboard_handler;
    game_main();
    sys_shutdown();
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include "engine.h"

#ifdef _WIN32
#include <conio.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

int get_char_no_enter(void) {
#ifdef _WIN32
    return _getch();
#else
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
#endif
}

void clear_screen(void) {
    printf("\033[2J\033[H");
}

void engine_loop(GameState* game) {
    while (game->is_running) {
        clear_screen();
        draw_map(game);
        printf("\n\033[1;32mHP: %d/%d\033[0m | \033[1;33mPower: %d\033[0m | \033[1;33mCoins: %d\033[0m | Floor: %d | Key: %s\n", 
               game->player.hp, game->player.max_hp, game->player.power, 
               game->player.coins, game->current_floor, game->player.has_key ? "\033[1;33mYes\033[0m" : "\033[90mNo\033[0m");
        printf("Action (W/A/S/D to move, I for inventory, Q to quit): ");
        
        int input = get_char_no_enter();
        
        switch (input) {
            case 'w': case 'W': move_player(game, 0, -1); break;
            case 's': case 'S': move_player(game, 0, 1); break;
            case 'a': case 'A': move_player(game, -1, 0); break;
            case 'd': case 'D': move_player(game, 1, 0); break;
            case 'i': case 'I': open_inventory(game); break;
            case 'q': case 'Q': game->is_running = false; break;
            default: break; // ignore invalid key
        }
        
        if (game->is_won) {
            break;
        }
    }
}

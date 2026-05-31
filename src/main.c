#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "engine.h"

int main() {
    srand((unsigned int)time(NULL));
    GameState game;
    game.is_running = true;
    game.is_won = false;
    
    init_player(&game);
    init_map(&game);
    
    clear_screen();
    printf("\033[1;36m=========================================\033[0m\n");
    printf("\033[1;33m       DUNGEON GAME ENGINE\033[0m\n");
    printf("\033[1;36m=========================================\033[0m\n");
    printf("Welcome to the Dungeon!\n");
    printf("Instructions:\n");
    printf(" - You are '\033[1;32m@\033[0m'. Find the Key ('\033[1;33mK\033[0m') on the final floor.\n");
    printf(" - Return to your starting position on Floor 0 to win.\n");
    printf(" - Use Stairs Down ('\033[1;36m>\033[0m') and Stairs Up ('\033[1;36m<\033[0m') to change floors.\n");
    printf(" - Avoid Dragons ('\033[1;35m%%\033[0m') unless you have high power.\n");
    printf(" - Fight Enemies ('\033[1;31mE\033[0m') to get coins.\n");
    printf(" - Exchange coins for Power in your Inventory ('I').\n");
    printf("\nPress any key to begin...");
    
    get_char_no_enter();
    
    engine_loop(&game);
    
    clear_screen();
    if (game.is_won) {
        printf("\n\033[1;32m*****************************************\033[0m\n");
        printf("\033[1;32m CONGRATULATIONS! YOU ESCAPED THE DUNGEON!\033[0m\n");
        printf("\033[1;32m*****************************************\033[0m\n");
    } else {
        printf("\n\033[1;31m=========================================\033[0m\n");
        printf("\033[1;31m          GAME OVER. YOU DIED.\033[0m\n");
        printf("\033[1;31m=========================================\033[0m\n");
    }
    
    return 0;
}

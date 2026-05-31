#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "engine.h"

void init_player(GameState* game) {
    game->player.x = 1;
    game->player.y = 1;
    game->initial_x = 1;
    game->initial_y = 1;
    game->player.hp = 20;
    game->player.max_hp = 20;
    game->player.power = 5 + rand() % 6; // Random between 5 and 10
    game->player.coins = 0;
    game->player.has_key = false;
}

void open_inventory(GameState* game) {
    clear_screen();
    printf("\n\033[1;36m=== INVENTORY ===\033[0m\n");
    printf("\033[1;33mCoins: %d\033[0m\n", game->player.coins);
    printf("\033[1;33mPower: %d\033[0m\n", game->player.power);
    printf("\033[1;32mHP: %d / %d\033[0m\n", game->player.hp, game->player.max_hp);
    printf("Key: %s\n", game->player.has_key ? "\033[1;33mObtained\033[0m" : "\033[90mNot Found\033[0m");
    printf("\033[1;36m=================\033[0m\n");
    
    if (game->player.coins >= 10) {
        printf("You have enough coins!\n");
        printf("Exchange 10 coins for 3 power points? (y/n): ");
        int input = get_char_no_enter();
        printf("%c\n", input);
            
        if (input == 'y' || input == 'Y') {
            game->player.coins -= 10;
            game->player.power += 3;
            printf("\033[1;32mSuccess! Your new Power is %d\033[0m\n", game->player.power);
            printf("Press any key to return to game...");
            get_char_no_enter();
            return;
        }
    } else {
        printf("Collect 10 coins to exchange for 3 power points.\n");
    }
    printf("\nPress any key to return to game...");
    get_char_no_enter();
}

void move_player(GameState* game, int dx, int dy) {
    int nx = game->player.x + dx;
    int ny = game->player.y + dy;
    
    Floor* f = &game->floors[game->current_floor];
    
    if (nx < 0 || nx >= MAP_WIDTH || ny < 0 || ny >= MAP_HEIGHT) return;
    if (f->grid[ny][nx] == TILE_WALL) return;
    
    // Check Dragons proximity first
    for (int i = 0; i < f->num_dragons; i++) {
        if (f->dragons[i].active && abs(f->dragons[i].x - nx) <= 1 && abs(f->dragons[i].y - ny) <= 1) {
            interact_dragon(game, i);
            if (f->dragons[i].active) {
                // If the dragon wasn't killed, the player is blocked from entering its area
                return;
            }
        }
    }
    
    // Check Enemies
    for (int i = 0; i < f->num_enemies; i++) {
        if (f->enemies[i].active && f->enemies[i].x == nx && f->enemies[i].y == ny) {
            combat_enemy(game, i);
            return; // Interaction consumes move
        }
    }

    game->player.x = nx;
    game->player.y = ny;
    
    if (f->grid[ny][nx] == TILE_KEY) {
        printf("\n\033[1;33m*** You picked up the KEY! Return to Floor 0 Start! ***\033[0m\n");
        game->player.has_key = true;
        f->grid[ny][nx] = TILE_FLOOR;
        printf("Press any key to continue...");
        get_char_no_enter();
    }
    
    if (f->grid[ny][nx] == TILE_STAIRS_DOWN) {
        game->current_floor++;
        game->player.x = 1;
        game->player.y = 1;
        printf("\n\033[1;36mYou descended to Floor %d.\033[0m\n", game->current_floor);
        printf("Press any key to continue...");
        get_char_no_enter();
        return;
    }
    
    if (f->grid[ny][nx] == TILE_STAIRS_UP) {
        if (game->current_floor > 0) {
            game->current_floor--;
            game->player.x = MAP_WIDTH - 2;
            game->player.y = MAP_HEIGHT - 2;
            printf("\n\033[1;36mYou ascended to Floor %d.\033[0m\n", game->current_floor);
            printf("Press any key to continue...");
            get_char_no_enter();
        }
        return;
    }
    
    // Check win condition on normal move
    if (game->current_floor == 0 && game->player.has_key && game->player.x == game->initial_x && game->player.y == game->initial_y) {
        game->is_won = true;
        game->is_running = false;
    }
}

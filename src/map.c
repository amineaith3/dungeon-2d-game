#include <stdio.h>
#include <stdlib.h>
#include "engine.h"

#define COLOR_RESET   "\033[0m"
#define COLOR_PLAYER  "\033[1;32m" // Bold Green
#define COLOR_ENEMY   "\033[1;31m" // Bold Red
#define COLOR_DRAGON  "\033[1;35m" // Bold Magenta
#define COLOR_WALL    "\033[34m"   // Blue
#define COLOR_FLOOR   "\033[90m"   // Dark Gray
#define COLOR_KEY     "\033[1;33m" // Bold Yellow
#define COLOR_STAIRS  "\033[1;36m" // Bold Cyan

void generate_floor(Floor* f, int floor_idx) {
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == 0 || x == MAP_WIDTH - 1 || y == 0 || y == MAP_HEIGHT - 1) {
                f->grid[y][x] = TILE_WALL;
            } else {
                if (rand() % 100 < 15) {
                    f->grid[y][x] = TILE_WALL;
                } else {
                    f->grid[y][x] = TILE_FLOOR;
                }
            }
        }
    }
    
    // Clear start pos for all floors
    f->grid[1][1] = TILE_FLOOR;
    f->grid[1][2] = TILE_FLOOR;
    f->grid[2][1] = TILE_FLOOR;

    f->grid[MAP_HEIGHT - 2][MAP_WIDTH - 2] = TILE_FLOOR;
    f->grid[MAP_HEIGHT - 2][MAP_WIDTH - 3] = TILE_FLOOR;
    f->grid[MAP_HEIGHT - 3][MAP_WIDTH - 2] = TILE_FLOOR;
    
    // Place Stairs Down
    if (floor_idx < MAX_FLOORS - 1) {
        f->grid[MAP_HEIGHT - 2][MAP_WIDTH - 2] = TILE_STAIRS_DOWN;
    }
    // Place Stairs Up
    if (floor_idx > 0) {
        f->grid[1][1] = TILE_STAIRS_UP;
    }

    // Place Key on last floor
    if (floor_idx == MAX_FLOORS - 1) {
        f->has_key = true;
        f->key_x = MAP_WIDTH / 2;
        f->key_y = MAP_HEIGHT / 2;
        f->grid[f->key_y][f->key_x] = TILE_KEY;
    } else {
        f->has_key = false;
    }

    // Place enemies
    f->num_enemies = 2 + rand() % 3;
    for (int i = 0; i < f->num_enemies; i++) {
        f->enemies[i].active = true;
        f->enemies[i].x = 2 + rand() % (MAP_WIDTH - 4);
        f->enemies[i].y = 2 + rand() % (MAP_HEIGHT - 4);
        f->enemies[i].max_hp = 10;
        f->enemies[i].hp = 10;
        f->enemies[i].power = 3 + rand() % 3;
    }

    // Place dragons
    f->num_dragons = 1 + rand() % 2;
    for (int i = 0; i < f->num_dragons; i++) {
        f->dragons[i].active = true;
        f->dragons[i].x = 2 + rand() % (MAP_WIDTH - 4);
        f->dragons[i].y = 2 + rand() % (MAP_HEIGHT - 4);
        f->dragons[i].power = 6 + rand() % 5; // Caps at 10
    }
}

void init_map(GameState* game) {
    for (int i = 0; i < MAX_FLOORS; i++) {
        generate_floor(&game->floors[i], i);
    }
    game->current_floor = 0;
}

void draw_map(GameState* game) {
    Floor* f = &game->floors[game->current_floor];
    
    char disp[MAP_HEIGHT][MAP_WIDTH];
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            disp[y][x] = f->grid[y][x];
        }
    }
    
    for (int i = 0; i < f->num_enemies; i++) {
        if (f->enemies[i].active) disp[f->enemies[i].y][f->enemies[i].x] = 'E';
    }
    for (int i = 0; i < f->num_dragons; i++) {
        if (f->dragons[i].active) disp[f->dragons[i].y][f->dragons[i].x] = '%';
    }
    
    disp[game->player.y][game->player.x] = '@';
    
    printf("\n\033[1;36m--- Floor %d ---\033[0m\n", game->current_floor);
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            char c = disp[y][x];
            if (c == '@') printf(COLOR_PLAYER "%c " COLOR_RESET, c);
            else if (c == 'E') printf(COLOR_ENEMY "%c " COLOR_RESET, c);
            else if (c == '%') printf(COLOR_DRAGON "%c " COLOR_RESET, c);
            else if (c == '#') printf(COLOR_WALL "%c " COLOR_RESET, c);
            else if (c == '.') printf(COLOR_FLOOR "%c " COLOR_RESET, c);
            else if (c == 'K') printf(COLOR_KEY "%c " COLOR_RESET, c);
            else if (c == '<' || c == '>') printf(COLOR_STAIRS "%c " COLOR_RESET, c);
            else printf("%c ", c);
        }
        printf("\n");
    }
}

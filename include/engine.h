#ifndef ENGINE_H
#define ENGINE_H

#include <stdbool.h>

#define MAX_FLOORS 3
#define MAP_WIDTH 20
#define MAP_HEIGHT 10

typedef enum {
    TILE_FLOOR = '.',
    TILE_WALL = '#',
    TILE_STAIRS_DOWN = '>',
    TILE_STAIRS_UP = '<',
    TILE_KEY = 'K',
    TILE_EMPTY = ' '
} TileType;

typedef struct {
    int x, y;
    int hp;
    int max_hp;
    int power;
    bool active;
} Enemy;

typedef struct {
    int x, y;
    int power;
    bool active;
} Dragon;

typedef struct {
    char grid[MAP_HEIGHT][MAP_WIDTH];
    Enemy enemies[5];
    int num_enemies;
    Dragon dragons[3];
    int num_dragons;
    bool has_key;
    int key_x, key_y;
} Floor;

typedef struct {
    int x, y;
    int hp;
    int max_hp;
    int power;
    int coins;
    bool has_key;
} Player;

typedef struct {
    Floor floors[MAX_FLOORS];
    int current_floor;
    Player player;
    bool is_running;
    bool is_won;
    int initial_x, initial_y;
} GameState;

void init_map(GameState* game);
void draw_map(GameState* game);

void init_player(GameState* game);
void move_player(GameState* game, int dx, int dy);
void open_inventory(GameState* game);

void combat_enemy(GameState* game, int enemy_idx);
void interact_dragon(GameState* game, int dragon_idx);

void engine_loop(GameState* game);

void clear_screen(void);
int get_char_no_enter(void);

#endif // ENGINE_H

#include <stdio.h>
#include <stdlib.h>
#include "engine.h"

void combat_enemy(GameState* game, int enemy_idx) {
    Enemy* e = &game->floors[game->current_floor].enemies[enemy_idx];
    printf("\n\033[1;31m>>> COMBAT! You encountered an Enemy (HP: %d, Power: %d)!\033[0m\n", e->hp, e->power);
    
    while (e->hp > 0 && game->player.hp > 0) {
        // Player attacks
        int player_roll = rand() % 20 + 1;
        int dmg = game->player.power;
        if (player_roll == 20) {
            printf("\033[1;33mCRITICAL HIT!\033[0m ");
            dmg *= 2;
        }
        e->hp -= dmg;
        printf("\033[1;32mYou attacked for %d damage.\033[0m Enemy HP is %d.\n", dmg, e->hp);
        
        if (e->hp <= 0) {
            printf("\033[1;32mYou defeated the Enemy! Gained 2 coins.\033[0m\n");
            e->active = false;
            game->player.coins += 2;
            break;
        }
        
        // Enemy attacks
        int enemy_roll = rand() % 20 + 1;
        int e_dmg = e->power;
        if (enemy_roll == 20) {
            printf("\033[1;31mEnemy CRITICAL HIT!\033[0m ");
            e_dmg *= 2;
        }
        game->player.hp -= e_dmg;
        printf("\033[1;31mEnemy attacked for %d damage.\033[0m Your HP is %d.\n", e_dmg, game->player.hp);
        
        if (game->player.hp <= 0) {
            printf("\033[1;31mYou have been slain...\033[0m\n");
            game->is_running = false;
            break;
        }
        
        printf("\nPress any key to continue combat...");
        get_char_no_enter();
        printf("\n");
    }
}

void interact_dragon(GameState* game, int dragon_idx) {
    Dragon* d = &game->floors[game->current_floor].dragons[dragon_idx];
    if (!d->active) return;
    
    printf("\n\033[1;35m>>> DRAGON ENCOUNTER! (Dragon Power: %d)\033[0m\n", d->power);
    int roll = rand() % 20 + 1;
    int total_score = roll + game->player.power;
    
    printf("You rolled %d + your power %d = %d.\n", roll, game->player.power, total_score);
    
    if (total_score > d->power) {
        printf("\033[1;32mSuccess! You overpowered the Dragon.\033[0m\n");
        printf("You gained 5 coins!\n");
        d->active = false;
        game->player.coins += 5;
    } else {
        printf("\033[1;31mFailure! The Dragon was too strong.\033[0m\n");
        printf("You took 2 damage to HP and lost 2 Power! [power-2]\n");
        game->player.hp -= 2;
        game->player.power -= 2;
        if (game->player.power < 0) game->player.power = 0;
        
        d->power -= 2;
        if (d->power < 0) d->power = 0;
        printf("The clash weakened the Dragon! Its Power dropped to %d.\n", d->power);
        
        printf("Current HP: %d | Current Power: %d\n", game->player.hp, game->player.power);
        
        if (game->player.hp <= 0) {
            printf("\033[1;31mYou have been burned to ashes by the Dragon...\033[0m\n");
            game->is_running = false;
        }
    }
    
    printf("\nPress any key to continue...");
    get_char_no_enter();
}

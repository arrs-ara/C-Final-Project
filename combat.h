#ifndef COMBAT_H
#define COMBAT_H

#include "memory_tracker.h"

typedef struct Player {
    int hp;
    int max_hp;
    int atk;
    int def;
} Player;

void init_player(Player *p, int hp, int max_hp, int atk, int def);
int use_health_potion(Player *p, int heal_value);
void equip_sword(Player *p, int atk_bonus);
int fight_enemy(Player *p, int enemy_hp, int enemy_atk);

#endif

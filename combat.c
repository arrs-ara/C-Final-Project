#include <stdio.h>
#include "memory_tracker.h"
#include "combat.h"

void init_player(Player *p, int hp, int max_hp, int atk, int def) {
    if (p == NULL) {
        return;
    }
    p->hp = hp;
    p->max_hp = max_hp;
    p->atk = atk;
    p->def = def;
}

int use_health_potion(Player *p, int heal_value) {
    int potential_hp;
    if (p == NULL) {
        return 0;
    }

    potential_hp = p->hp + heal_value;

    if (potential_hp > p->max_hp) {
        p->hp = potential_hp / 2;
        return 1;
    }

    p->hp = potential_hp;
    return 0;
}

void equip_sword(Player *p, int atk_bonus) {
    if (p == NULL) {
        return;
    }
    p->atk += atk_bonus;
}

int fight_enemy(Player *p, int enemy_hp, int enemy_atk) {
    int damage_taken;
    if (p == NULL) {
        return 0;
    }

    if (p->atk >= enemy_hp) {
        return 1;
    }

    damage_taken = enemy_atk - p->def;
    if (damage_taken < 1) {
        damage_taken = 1;
    }
    p->hp -= damage_taken;
    if (p->hp < 0) {
        p->hp = 0;
    }

    return 0;
}

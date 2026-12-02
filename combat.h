#ifndef COMBAT_H
#define COMBAT_H

#include "memory_tracker.h"

typedef struct Player{
  int hp;
  int max_hp;
  int atk;
  int def;
} Player;

void init_player(Player *p, int hp, int max_hp, int atk, int def);
void use_health_potion(Player *p, int heal_value);

#endif

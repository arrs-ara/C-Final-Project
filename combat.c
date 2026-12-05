#include <stdio.h>
#include "memory_tracker.h"
#include "combat.h"

void init_player(Player *p, int hp, int max_hp, int atk, int def){
  if(p == NULL){
    return;
  }

  p->hp = hp;
  p->max_hp = max_hp;
  p->atk = atk;
  p->def = def;
}

void use_health_potion(Player *p, int heal_value){
  int potential_hp;
  if(p == NULL){
    return;
  }

  potential_hp = p->hp + heal_value;

  if(potential_hp > p->max_hp){

    p->hp = p->hp/2;
    printf("\n[COMBAT LOG] OVERHEAL TOXICITY TRIGGERED! The potion backfired! Current HP halved to %d.n", p->hp);
  }

  else{
    p->hp = potential_hp;
    printf("\n[COMBAT LOG] You used a Health Potion. Restored %d HP. Current HP: %d/%d\n", heal_value, p->hp, p->max_hp);
  }
}





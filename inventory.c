#include <stdio.h>
#include <string.h>
#include "memory_tracker.h"
#include "inventory.h"

void init_inventory(inventory *inv, int capacity){

  if(inv == NULL) {
     return;
  }
  inv->head = NULL;
  inv->count = 0;
  inv->capacity = capacity;
}
int add_item_to_inventory(inventory *inv,
char **grid, int player_x. int player_y, const
char *name, char symbol){
 ItemNode *new_node;
 ItemNode *current;
 char dropped_symbol;



if(inv== NULL){
   return 0;
}
new_node=(ItemNode
*)MALLOC(sizeof(itemNode));
 strncpy(new_node->item_name, name,
sizeof(new_node->item_name) - 1);

new_node->item_name[sizeof(new_node->item_name)-1] ='\0';

new_node->symbol = symbol;
new_node->next =NULL;

if (inv->count>= inv->capacity){
    ItemNode *old_head;

    old_head = inv->head;
    dropped_symbol = old_head->symbol;

   grid[player_y][player_x]=
dropped_symbol;
    printf("\n[INVENTORY LOG] Inventory
full! Map-Squeezing triggered: Dropped '%s'
(%c) onto the map.\n",
         old_head->item_name,
 dropped_symbol);
}


if(inv->head == NULL) {
   inv->head = new_node;
} else {
   current = inv->head;
   while (current->next != NULL) {
     current = current->next;
   }
   current = current_>next;
}

inv-> count++;
return 1;
}

current = inv->head;
while (current !=NULL) {
  next_node = current->next;
  FREE(current);
  current = next_node;
}

inv->head = NULL;
inv->count = 0;

}

      




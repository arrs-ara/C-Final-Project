#include <stdio.h>
#include <string.h>
#include "memory_tracker.h"
#include "inventory.h"

void init_inventory(Inventory *inv, int capacity) {
      if (inv == NULL) {
          return;
      }
       inv->head = NULL;
       inv->count = 0;
       inv->capacity = capacity;
}

int add_itemm_to_inventory(Inventory *inv, char **grid, int player_x, int player_x, int player_y, const char *name , char symbol) {
      ItemNode *new_node;
      ItemNode *current;
      char dropped_symbol;
      if (inv == NULL) {
          return 0;
      }

      new_node = (ItemNode *)MALLOC(sizeof(ItemNode));
      strncpy(new_node->item_name, name, sizeof(new_node->item_name) - 1);
      new_node->item_name[sizeof(new_node_>item_name) - 1] = '\0';
      new_node->symbol = symbol;
      new_node->next = NULL;

  

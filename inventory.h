#infdef INVENTORY_H
#define INVENTORY_H

#include "memory_tracker.h"

typedef struct itemNode {
   char item_name[30];
   char symbol;
   struct itemNode *next;
} Inventory;

void init_inventory(inventory *inv, int capacity);
int add_item_to_inventory(inventory *inv,char **name, char symbol);
void free_inventory(inventory *inv);

#endif

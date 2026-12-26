#ifndef INVENTORY_H
#define INVENTORY_H

#include "memory_tracker.h"

#define MAX_INVENTORY_CAPACITY 5

typedef struct ItemNode {
    char item_name[30];
    char symbol;
    struct ItemNode *next;
} ItemNode;

typedef struct Inventory {
    ItemNode *head;
    int count;
    int capacity;
} Inventory;

void init_inventory(Inventory *inv, int capacity);
int add_item_to_inventory(Inventory *inv, char **grid, int max_rows, int max_cols,
                          int player_x, int player_y, const char *name, char symbol,
                          char *dropped_name, int dropped_buf_size, char *dropped_symbol);
int use_first_item(Inventory *inv, char *out_name, char *out_symbol);
void free_inventory(Inventory *inv);

#endif

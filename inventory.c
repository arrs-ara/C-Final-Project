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
      




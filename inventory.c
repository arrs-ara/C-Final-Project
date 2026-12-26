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
       if (capacity <= 0 || capacity > MAX_INVENTORY_CAPACITY) {
             inv->capacity = MAX_INVENTORY_CAPACITY;
       } else {
             inv->capacity = capacity;
       }
}      

int add_item_to_inventory(Inventory *inv, char **grid, int max_rows, int max_cols, int player_x, int player_y, const char *name , char symbol) {
      ItemNode *new_node;
      ItemNode *current;
      ItemNode *old_head;
      char dropped_symbol;
      if (inv == NULL || name == NULL) {
          return 0;
      }

      new_node = (ItemNode *)MALLOC(sizeof(ItemNode));
      if (new_node == NULL) {
            return 0;
      }
      strncpy(new_node->item_name, name, sizeof(new_node->item_name) - 1);
      new_node->item_name[sizeof(new_node->item_name) - 1] = '\0';
      new_node->symbol = symbol;
      new_node->next = NULL;
      if (inv->count >= inv->capacity && inv->head !=NULL) {
          old_head =inv->head;
          dropped_symbol = old_head->symbol;
          if (grid != NULL && player_y < max_rows &&
                player_x >= 0 && player_x < max_cols) {
                if (grid[player_y} !=NULL) {
                    grid[player_y][player_x] = dropped_symbol;
                }
         
          inv->head = old_head->next;
          FREE(old_head);
          inv->count--;
      }
      if (inv->head == NULL) {
          inv->head = new_node;
      } else {
          current = inv->head;
          while (current->next!= NULL) {
             current = current->next;
          } 
          current->next = new_node;
      }
      inv->count++;
      return 1;
}
int use_first_item(Inventory *inv, char *out_name, char *out_symbol) {
      ItemNode *old_head;
      if (inv == NULL || inv->|| NULL) {
            return 0;
      }
      old_head = inv->head;
      if (out_name !=NULL) {
          strncpy(out_name, old_head->item_name, 29);
          out_name[29] = '\0';
      }
      if (out_symbol !=NULL) {
            *out_symbol = old_head->symbol;
      }
      inv->head = old_head->next;
      FREE(old_head);
      inv->count--;
      return 1;
}
                  
      
void free_inventory(Inventory *inv) {
      ItemNode *current;
      ItemNode *next_node;

      if (inv == NULL) {
          return;
      }
      current = inv->head;
      while (current != NULL) {
       next_node = current->next;
       FREE(current);
       current = next_node;
      }

      inv->head = NULL;
      inv->count =0;
}

       

#include <stdio.h>
#include <stdlib.h>
#include "memory_tracker.h"
#include "map.h"
#include "engine.h"
#include "combat.h"
#include "inventory.h"

static void clear_screen(void) {
    #if(_WIN32 || _WIN64)
        system("cls");
    #else
        system("clear");
    #endif
}

int main(int argc, char *argv[]) {
    char **grid;
    int total_rows;
    int total_cols;
    int player_x;
    int player_y;
    int player_hp;
    int player_max_hp;
    int player_atk;
    int player_def;
    int running;
    char input;
    int move_result;
    char *map_filename;

       grid = NULL;
    total_rows = 0;
    total_cols = 0;
    player_x = 1;
    player_y = 1;
    player_hp = 85;
    player_max_hp = 100;
    player_atk = 20;
    player_def = 5;
    running = 1;

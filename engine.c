#include <stdio.h>
#include "memory_tracker.h"
#include "engine.h"

int process_movement(char **grid, int max_rows, int max_cols, int *player_x, int *player_y, char input)

{
    int next_x;
    int next_y;
    char target_tile;

    next_x = *player_x;
    next_y = *player_y;

     if(input == 'w' || input == 'W'){
        next_y--;
    }

    else if(input == 's' || input == 'S'){
        next_y++;
    }

    else if(input == 'a' || input == 'A'){
        next_x--;
    }

    else if(input == 'd' || input == 'D'){
        next_x++;
    }

    
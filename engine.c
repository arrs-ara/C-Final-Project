#include <stdio.h>
#include "memory_tracker.h"
#include "engine.h"

int process_movement(char **grid, int max_rows, int max_cols, int *player_x, int *player_y, char input)
{
    int next_x;
    int next_y;
    char target_tile;

    if (grid == NULL || player_x == NULL || player_y == NULL || max_rows <= 0 || max_cols <= 0) {
        return 0;
    }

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
    else{
        return 0;
    }

    if(next_x < 0 || next_x >= max_cols || next_y < 0 || next_y >= max_rows){
        return 0;
    }

    target_tile = grid[next_y][next_x];
    if(target_tile == '#') {
        return 0;
    }
     if(target_tile == 'S' || target_tile == 'M' || target_tile == 'E') {
        *player_x = next_x;
        *player_y = next_y;
        return 2;
    }

    if(target_tile == '.') {
        *player_x = next_x;
        *player_y = next_y;
        return 1;
    }

    return 0;


}
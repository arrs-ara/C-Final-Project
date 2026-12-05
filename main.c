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


      if (argc < 2) {
        map_filename = "level_1_map_file.txt"; /* Default fallback map */
    } else {
        map_filename = argv[1];
    }

    /* 2. Initialize Map */
    parse_map(map_filename, &grid, &total_rows, &total_cols);

    /* Place player 'P' on the initial coordinate if space is valid */
    if (total_rows > 0 && total_cols > 0) {
        grid[player_y][player_x] = 'P';
    }

     while (running) {
        /* Clear screen and render UI */
        clear_screen();

        printf("========================================\n");
        printf("       TERMINAL DUNGEON - LEVEL 1       \n");
        printf("========================================\n");
        printf("[STATUS] HP: %d/%d | ATK: %d | DEF: %d\n", player_hp, player_max_hp, player_atk, player_def);
        printf("----------------------------------------\n");

        /* Render Map Grid */
        printf("[MAP]\n");
        {
            int r;
            int c;
            for (r = 0; r < total_rows; r++) {
                for (c = 0; c < total_cols; c++) {
                    /* Temporarily render 'P' at current player coordinates */
                    if (r == player_y && c == player_x) {
                        putchar('P');
                    } else {
                        putchar(grid[r][c]);
                    }
                }
                putchar('\n');
            }
        }

        printf("----------------------------------------\n");
        printf("[INVENTORY] (Capacity: 0/5)\n");
        printf("(Inventory items list goes here)\n");
        printf("----------------------------------------\n");
        printf("Controls: [W] Up, [S] Down, [A] Left, [D] Right\n");
        printf("Action:   [Q] Quit\n");
        printf("\nEnter command: ");

        /* Read user input */
        input = (char)getchar();

        /* Consume trailing newline character from input buffer */
        while (getchar() != '\n');

        /* Handle Quit command */
        if (input == 'q' || input == 'Q') {
            running = 0;
            continue;
        }

        /* Process movement via engine.c */
        move_result = process_movement(grid, total_rows, total_cols, &player_x, &player_y, input);

        if (move_result == 0) {
            printf("\n[LOG] Path blocked!\n");
        } else if (move_result == 1) {
            printf("\n[LOG] You moved successfully.\n");
        } else if (move_result == 2) {
            printf("\n[LOG] Interacted with an item or enemy!\n");
        }
    }

    /* 4. Memory Cleanup Before Exit */
    free_map(grid, total_rows);

    /* Print memory tracking report to verify zero leaks */
    print_memory_report();

    return 0;
}


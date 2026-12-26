#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory_tracker.h"
#include "map.h"
#include "engine.h"
#include "combat.h"
#include "inventory.h"

#define ANSI_RESET  "\033[0m"
#define ANSI_RED    "\033[1;31m"
#define ANSI_GREEN  "\033[1;32m"
#define ANSI_YELLOW "\033[1;33m"
#define ANSI_MAG    "\033[1;35m"
#define ANSI_CYAN   "\033[1;36m"
#define ANSI_GRAY   "\033[0;90m"

static void clear_screen(void) {
#if defined(_WIN32) || defined(_WIN64)
    system("cls");
#else
    system("clear");
#endif
}

static void put_colored_tile(char ch) {
    if (ch == 'P') {
        printf("%s%c%s", ANSI_CYAN, ch, ANSI_RESET);
    } else if (ch == '#') {
        printf("%s%c%s", ANSI_GREEN, ch, ANSI_RESET);
    } else if (ch == 'S') {
        printf("%s%c%s", ANSI_YELLOW, ch, ANSI_RESET);
    } else if (ch == 'M') {
        printf("%s%c%s", ANSI_MAG, ch, ANSI_RESET);
    } else if (ch == 'E') {
        printf("%s%c%s", ANSI_RED, ch, ANSI_RESET);
    } else {
        putchar(ch);
    }
}

static void find_player_start(char **grid, int total_rows, int total_cols,
                              int *player_x, int *player_y) {
    int r;
    int c;
    for (r = 0; r < total_rows; r++) {
        for (c = 0; c < total_cols; c++) {
            if (grid[r][c] == 'P') {
                *player_x = c;
                *player_y = r;
                grid[r][c] = '.';
                return;
            }
        }
    }
    *player_x = 1;
    *player_y = 1;
    if (*player_y >= total_rows) {
        *player_y = 0;
    }
    if (*player_x >= total_cols) {
        *player_x = 0;
    }
}

static void render_ui(const Player *player, char **grid, int total_rows, int total_cols,
                      int player_x, int player_y, const Inventory *inv,
                      const char *last_log, int has_log) {
    int r;
    int c;
    int idx;
    const ItemNode *curr;

    clear_screen();
    printf("==================================================\n");
    printf("TERMINAL DUNGEON\n");
    printf("LEVEL 1\n");
    printf("==================================================\n");
    printf("[STATUS] HP: %d/%d | ATK: %d | DEF: %d\n",
           player->hp, player->max_hp, player->atk, player->def);
    printf("--------------------------------------------------\n");
    printf("[MAP]\n");

    for (r = 0; r < total_rows; r++) {
        for (c = 0; c < total_cols; c++) {
            if (r == player_y && c == player_x) {
                put_colored_tile('P');
            } else {
                put_colored_tile(grid[r][c]);
            }
        }
        if (r == 1) {
            printf("   <-- ");
            put_colored_tile('P');
            printf(" = Player");
        } else if (r == 2) {
            printf("   <-- ");
            put_colored_tile('S');
            printf(" = Sword, ");
            put_colored_tile('E');
            printf(" = Enemy, ");
            put_colored_tile('M');
            printf(" = Magic Potion");
        }
        putchar('\n');
    }

    printf("--------------------------------------------------\n");
    printf("[INVENTORY] (Capacity: %d/%d)\n", inv->count, inv->capacity);
    if (inv->head == NULL) {
        printf("(Empty)\n");
    } else {
        idx = 1;
        curr = inv->head;
        while (curr != NULL) {
            printf("%d. %s\n", idx, curr->item_name);
            curr = curr->next;
            idx++;
        }
    }

    printf("--------------------------------------------------\n");
    if (has_log) {
        if (strstr(last_log, "OVERHEAL TOXICITY") != NULL ||
            strstr(last_log, "defeated") != NULL ||
            strstr(last_log, "blocked") != NULL) {
            printf("[LOG] %s%s%s\n\n", ANSI_RED, last_log, ANSI_RESET);
        } else if (strstr(last_log, "Defeated Enemy") != NULL ||
                   strstr(last_log, "Equipped") != NULL ||
                   strstr(last_log, "Used") != NULL) {
            printf("[LOG] %s%s%s\n\n", ANSI_GREEN, last_log, ANSI_RESET);
        } else {
            printf("[LOG] %s%s%s\n\n", ANSI_YELLOW, last_log, ANSI_RESET);
        }
    }
    printf("Controls: [W] Up, [S] Down, [A] Left, [D] Right\n");
    printf("Action:   [I] Use Item, [Q] Quit\n\n");
    printf("Enter command: ");
    fflush(stdout);
}

int main(int argc, char *argv[]) {
    char **grid;
    int total_rows;
    int total_cols;
    int player_x;
    int player_y;
    int running;
    int has_log;
    int ch;
    int extra;
    int is_toxic;
    int prev_hp;
    int was_full;
    char input;
    int move_result;
    int won_battle;
    const char *map_filename;
    char last_log[200];
    char used_name[30];
    char used_symbol;
    char tile;
    char squeezed_name[30];
    char squeezed_symbol;
    Player player;
    Inventory inv;

    grid = NULL;
    total_rows = 0;
    total_cols = 0;
    player_x = 1;
    player_y = 1;
    running = 1;
    has_log = 0;
    last_log[0] = '\0';

    if (argc < 2) {
        map_filename = "level_1_map_file.txt";
    } else {
        map_filename = argv[1];
    }

    parse_map(map_filename, &grid, &total_rows, &total_cols);
    find_player_start(grid, total_rows, total_cols, &player_x, &player_y);
    init_player(&player, 85, 100, 20, 5);
    init_inventory(&inv, MAX_INVENTORY_CAPACITY);

    while (running) {
        render_ui(&player, grid, total_rows, total_cols, player_x, player_y, &inv, last_log, has_log);

        ch = getchar();
        if (ch == EOF) {
            running = 0;
            continue;
        }

        if (ch != '\n') {
            extra = getchar();
            while (extra != '\n' && extra != EOF) {
                extra = getchar();
            }
        }

        if (ch == '\n' || ch == '\r') {
            continue;
        }

        input = (char)ch;
        has_log = 1;

        if (input == 'q' || input == 'Q') {
            running = 0;
            continue;
        }

        if (input == 'i' || input == 'I') {
            if (use_first_item(&inv, used_name, &used_symbol)) {
                if (used_symbol == 'S') {
                    equip_sword(&player, 15);
                    sprintf(last_log, "Equipped %s. ATK increased to %d!", used_name, player.atk);
                } else if (used_symbol == 'M') {
                    prev_hp = player.hp;
                    is_toxic = use_health_potion(&player, 25);
                    if (is_toxic) {
                        sprintf(last_log,
                                "OVERHEAL TOXICITY! (%d + 25 > %d) Magic backfired! HP cut to %d/%d!",
                                prev_hp, player.max_hp, player.hp, player.max_hp);
                    } else {
                        sprintf(last_log, "Used %s. Current HP: %d/%d",
                                used_name, player.hp, player.max_hp);
                    }
                } else {
                    sprintf(last_log, "Used %s.", used_name);
                }
            } else {
                strcpy(last_log, "Inventory is empty.");
            }
            continue;
        }

        move_result = process_movement(grid, total_rows, total_cols, &player_x, &player_y, input);

        if (move_result == 0) {
            strcpy(last_log, "Path blocked.");
        } else if (move_result == 1) {
            if (input == 'd' || input == 'D') {
                strcpy(last_log, "You moved East.");
            } else if (input == 'a' || input == 'A') {
                strcpy(last_log, "You moved West.");
            } else if (input == 'w' || input == 'W') {
                strcpy(last_log, "You moved North.");
            } else if (input == 's' || input == 'S') {
                strcpy(last_log, "You moved South.");
            } else {
                strcpy(last_log, "You moved successfully.");
            }
        } else if (move_result == 2) {
            tile = grid[player_y][player_x];
            was_full = (inv.count >= inv.capacity) ? 1 : 0;
            if (tile == 'S') {
                if (add_item_to_inventory(&inv, grid, total_rows, total_cols,
                                          player_x, player_y, "Iron Sword", 'S',
                                          squeezed_name, sizeof(squeezed_name),
                                          &squeezed_symbol)) {
                    grid[player_y][player_x] = '.';
                    if (!was_full) {
                        strcpy(last_log, "Picked up Iron Sword.");
                    } else {
                        sprintf(last_log,
                                "Inventory full! Squeezed %s (%c) to map & picked up Iron Sword.",
                                squeezed_name, squeezed_symbol);
                    }
                }
            } else if (tile == 'M') {
                if (add_item_to_inventory(&inv, grid, total_rows, total_cols,
                                          player_x, player_y, "Magic Potion", 'M',
                                          squeezed_name, sizeof(squeezed_name),
                                          &squeezed_symbol)) {
                    grid[player_y][player_x] = '.';
                    if (!was_full) {
                        strcpy(last_log, "Picked up Magic Potion.");
                    } else {
                        sprintf(last_log,
                                "Inventory full! Squeezed %s (%c) to map & picked up Magic Potion.",
                                squeezed_name, squeezed_symbol);
                    }
                }
            } else if (tile == 'E') {
                won_battle = fight_enemy(&player, 30, 12);
                if (won_battle) {
                    grid[player_y][player_x] = '.';
                    sprintf(last_log, "Defeated Enemy! (ATK: %d, HP: %d/%d)",
                            player.atk, player.hp, player.max_hp);
                } else if (player.hp <= 0) {
                    running = 0;
                    sprintf(last_log, "You were defeated by Enemy! HP: %d/%d",
                            player.hp, player.max_hp);
                } else {
                    sprintf(last_log, "Enemy too strong (need ATK >= 30)! HP: %d/%d",
                            player.hp, player.max_hp);
                }
            } else {
                strcpy(last_log, "Interacted with tile.");
            }
        }
    }

    if (player.hp <= 0 && has_log) {
        render_ui(&player, grid, total_rows, total_cols, player_x, player_y, &inv, last_log, has_log);
        printf("\n%sGAME OVER!%s\n", ANSI_RED, ANSI_RESET);
    }

    free_inventory(&inv);
    free_map(grid, total_rows);
    print_memory_report();

    return 0;
}
#include <stdio.h>
#include <stdlib.h>
#inclide <string.h>
#inclide "memory_tracker.h"
#include "map.h"


static int is_separator(const char *line) {
    if (line[0] == '=' && line[1] == '=' && line[2] == '=') {
        return 1;
    }
    return 0;
}

void parse_map(const char *map_filename, char ***grid, int *total_rows, int *total_cols) {
    FILE *file;
    char buffer[256];
    int rows;
    int cols;
    int max_cols;
    int r;
    int c;
    char **temp_grid;


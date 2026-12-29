#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory_tracker.h"
#include "map.h"

static int is_ignored_line(const char *line) {              
    int i;
    i = 0;
    while (line[i] == ' ' || line[i] == '\t') {
        i++;
    }
    if (line[i] == '\0' || line[i] == '\n' || line[i] == '\r') {
        return 1;
    }
    if (line[i] == '#' && (line[i + 1] == ' ' || line[i + 1] == '\t' ||
        line[i + 1] == '\0' || line[i + 1] == '\n' || line[i + 1] == '\r')) {
        return 1;
    }
    return 0;
}

static int is_separator_line(const char *line) {
    int i;
    i = 0;
    while (line[i] == ' ' || line[i] == '\t') {
        i++;
    }
    if (line[i] == '=' && line[i + 1] == '=' && line[i + 2] == '=') {
        return 1;
    }
    return 0;
}

void parse_map(const char *map_filename, char ***grid, int *total_rows, int *total_cols) {
    FILE *file;
    char buffer[512];
    int rows;
    int cols;
    int max_cols;
    int r;
    int c;
    char **temp_grid;

    if (map_filename == NULL || grid == NULL || total_rows == NULL || total_cols == NULL) {
        fprintf(stderr, "Error: Invalid map parameters.\n");
        exit(1);
    }

    file = fopen(map_filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open map file %s\n", map_filename);
        exit(1);
    }

    rows = 0;
    max_cols = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (is_separator_line(buffer)) {
            break;
        }
        if (is_ignored_line(buffer)) {
            continue;
        }

        cols = 0;
        while (buffer[cols] != '\0' && buffer[cols] != '\n' && buffer[cols] != '\r') {
            cols++;
        }
        if (cols > max_cols) {
            max_cols = cols;
        }
        rows++;
    }

    if (rows <= 0 || max_cols <= 0) {
        fclose(file);
        fprintf(stderr, "Error: Map file %s is empty or invalid.\n", map_filename);
        exit(1);
    }

    *total_rows = rows;
    *total_cols = max_cols;

    temp_grid = (char **)MALLOC((size_t)rows * sizeof(char *));
    for (r = 0; r < rows; r++) {
        temp_grid[r] = (char *)MALLOC((size_t)max_cols * sizeof(char));
    }

    rewind(file);
    r = 0;
    while (fgets(buffer, sizeof(buffer), file) != NULL && r < rows) {
        if (is_separator_line(buffer)) {
            break;
        }
        if (is_ignored_line(buffer)) {
            continue;
        }
        for (c = 0; c < max_cols; c++) {
            if (buffer[c] != '\n' && buffer[c] != '\r' && buffer[c] != '\0') {
                temp_grid[r][c] = buffer[c];
            } else {
                temp_grid[r][c] = '.';
            }
        }
        r++;
    }

    fclose(file);
    *grid = temp_grid;
}

void free_map(char **grid, int total_rows) {
    int r;
    if (grid == NULL) {
        return;
    }
    for (r = 0; r < total_rows; r++) {
        FREE(grid[r]);
    }
    FREE(grid);
}

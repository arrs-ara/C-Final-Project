#ifndef MAP_H_INCLUDED
#define MAP_H_INCLUDED

#include "memory_tracker.h"


void parse_map(const char *map_filename, char ***grid, int *total_rows, int *total_cols);
void free_map(char **grid, int total_rows);

#endif // MAP_H_INCLUDED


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

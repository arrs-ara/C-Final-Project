#include <stdio.h>
#include <stdlib.h>
#include "memory_tracker.h"

static int malloc_count = 0;
static int free_count = 0;

void *tracked_malloc(size_t size,const char *file, int line) {
    void*ptr;

    ptr=malloc(size);
    if (ptr == NULL && size > 0) {
        printf(stderr, "[MEMORY ERROR] Allocation failed at %s:%d\n", file, line);
        exit(1);
    }

    malloc_count++;
    return ptr;
}
void print_memory_usage(void){
    int leak_diff;
    leak_diff = malloc_count - free_count;

    printf("\n========================================\n");
    printf("         MEMORY TRACKER REPORT          \n");
    printf("========================================\n");
    printf("Total MALLOC calls : %d\n", malloc_count);
    printf("Total FREE calls   : %d\n", free_count);
    printf("Unfreed blocks     : %d\n", leak_diff);

    if (leak_diff > 0) {
        printf("Status     :Pass(Zero Leaks)\n");
    }
    else {
        printf("Status     :Fail(Memory Leaks Detected)\n");
    }
      printf("========================================\n");
}


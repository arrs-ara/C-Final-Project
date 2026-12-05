#ifndef MEMORY_TRACKER_H
#define MEMORY_TRACKER_H
#include <stddef.h>

#define MALLOC(size) tracked_malloc((size),__File__,__Line__)
#define FREE(ptr) tracked_free((ptr),__File__,__Line__)

void *tracked_malloc(size_t size, const char *file, int line);
void *tracked_free(void*ptr, const char *file, int line);
void print_memory_report(void);

#endif
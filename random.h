#ifndef RANDOM_H
#define RANDOM_H

void random_seed(unsigned int seed);
void random_seed_from_tsc(void);
unsigned int random_u32(void);
int random_range(int min_inclusive, int max_inclusive);
int random_index(int count);
const void* random_pick_ptr(const void* const* items, int count);
const char* random_pick_str(const char* const* items, int count);

#endif

#include "random.h"

static unsigned int g_random_state = 2463534242u;

static unsigned int read_tsc_mix(void) {
    unsigned int lo;
    unsigned int hi;
    __asm__ volatile ("rdtsc" : "=a"(lo), "=d"(hi));
    return lo ^ hi;
}

void random_seed(unsigned int seed) {
    if (seed == 0) {
        seed = 0x6D2B79F5u;
    }
    g_random_state = seed;
}

void random_seed_from_tsc(void) {
    random_seed(read_tsc_mix());
}

unsigned int random_u32(void) {
    unsigned int x = g_random_state;

    if (x == 0) {
        x = 0x6D2B79F5u;
    }

    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;

    g_random_state = x;
    return x;
}

int random_range(int min_inclusive, int max_inclusive) {
    unsigned int span;
    int tmp;

    if (min_inclusive > max_inclusive) {
        tmp = min_inclusive;
        min_inclusive = max_inclusive;
        max_inclusive = tmp;
    }

    span = (unsigned int)(max_inclusive - min_inclusive) + 1u;
    return min_inclusive + (int)(random_u32() % span);
}

int random_index(int count) {
    if (count <= 0) {
        return -1;
    }
    return (int)(random_u32() % (unsigned int)count);
}

const void* random_pick_ptr(const void* const* items, int count) {
    int index;

    if (!items || count <= 0) {
        return 0;
    }

    index = random_index(count);
    if (index < 0) {
        return 0;
    }

    return items[index];
}

const char* random_pick_str(const char* const* items, int count) {
    return (const char*)random_pick_ptr((const void* const*)items, count);
}

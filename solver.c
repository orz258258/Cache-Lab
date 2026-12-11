/*
 * solver.c - Identify the geometry and policies of the simulated cache.
 */
#include "solver.h"

/* After the fill, the first miss proves that some block did not survive. */
static int all_resident(uint32_t stride, int blocks)
{
    cache_flush();
    for (int i = 0; i < blocks; ++i)
        cache_load(i * stride);
    for (int i = 0; i < blocks; ++i) {
        if (!cache_load(i * stride))
            return 0;
    }
    return 1;
}

static int replacement_policy(uint32_t stride, int ways)
{
    int saw_hit = 0, saw_miss = 0;

    if (ways == 1)
        return POLICY_LRU;
    for (int trial = 0; trial < 512; ++trial) {
        cache_flush();
        for (int i = 0; i < ways; ++i)
            cache_load(i * stride);
        /* Promote block zero, then force a replacement in the same set. */
        cache_load(0);
        cache_load(ways * stride);
        if (cache_load(0))
            saw_hit = 1;
        else
            saw_miss = 1;
        if (saw_hit && saw_miss)
            return POLICY_RANDOM;
    }
    return saw_hit ? POLICY_LRU : POLICY_FIFO;
}

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* Nine index bits is the maximum, so these blocks share a set. */
    int ways = 1;
    while (ways < 16 && all_resident(UINT32_C(1) << (b + 9), ways + 1))
        ++ways;

    /* Smaller strides spread the blocks over at least two sets. */
    int s = 1;
    while (s < 9 && all_resident(UINT32_C(1) << (b + s), ways + 1))
        ++s;

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int policy = replacement_policy(UINT32_C(1) << (b + s), ways);
    report(b, s, ways, policy, write_allocate);
}

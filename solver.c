/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

static int blocks_fit(int count, uint32_t stride)
{
    cache_flush();
    for (int i = 0; i < count; ++i) {
        cache_load(i * stride);
    }
    for (int i = 0; i < count; ++i) {
        if (!cache_load(i * stride)) return 0;
    }
    return 1;
}

static int find_policy(int ways, uint32_t stride)
{
    int candidate = -1;

    for (int trial = 0; trial < 32; ++trial) {
        cache_flush();
        for (int i = 0; i < ways; ++i) {
            cache_load(i * stride);
        }

        cache_load(0);
        cache_load(ways * stride);

        int victim = 0;
        while (victim < ways && cache_load(victim * stride)) {
            ++victim;
        }

        if (victim > 1 || (candidate >= 0 && candidate != victim)) return POLICY_RANDOM;
        candidate = victim;

        if (trial % 2 == 0) cache_load((ways + 1) * stride);
    }

    return candidate == 0 ? POLICY_FIFO : POLICY_LRU;
}

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    uint32_t same_set_stride = UINT32_C(1) << (b + 9);
    int ways = 1;
    while (ways < 16 && blocks_fit(ways + 1, same_set_stride)) {
        ++ways;
    }

    int s = 1;
    while (s < 9 && blocks_fit(ways + 1, UINT32_C(1) << (b + s))) {
        ++s;
    }

    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    int policy = ways == 1 ? POLICY_LRU : find_policy(ways, same_set_stride);
    report(b, s, ways, policy, write_allocate);
}

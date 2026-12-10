/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;

    /* Load block 0. The first power-of-two offset that misses is its size. */
    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    /* This stride maps to one set for every allowed geometry. */
    uint32_t stride = 1u << (b + 9);
    int E, s, failed;
    for (E = 1; E <= 16; ++E) {
        cache_flush();
        for (int i = 0; i <= E; ++i) cache_load(i * stride);
        failed = 0;
        for (int i = 0; i <= E; ++i)
            if (!cache_load(i * stride)) failed = 1;
        if (failed) break;
    }
    /* E+1 blocks collide exactly when the stride reaches 2^(b+s). */
    for (s = 1; s <= 9; ++s) {
        stride = 1u << (b + s);
        cache_flush();
        for (int i = 0; i <= E; ++i) cache_load(i * stride);
        failed = 0;
        for (int i = 0; i <= E; ++i)
            if (!cache_load(i * stride)) failed = 1;
        if (failed) break;
    }
    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);
    int lru = 1, fifo = 1;
    if (E > 1) {
        for (int trial = 0; trial < 64; ++trial) {
            for (int probe = 0; probe < 2; ++probe) {
                cache_flush();
                for (int i = 0; i < E; ++i) cache_load(i * stride);
                cache_load(0);
                cache_load(E * stride);
                int hit = cache_load(probe * stride);
                if (hit != (probe == 0)) lru = 0;
                if (hit != (probe == 1)) fifo = 0;
            }
        }
    }
    report(b, s, E, lru ? POLICY_LRU : fifo ? POLICY_FIFO : POLICY_RANDOM,
           write_allocate);
}

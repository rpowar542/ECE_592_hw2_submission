// cache_probe.cpp
// Compile: g++ -O2 -fno-tree-vectorize -std=c++17 -o cache_probe cache_probe.cpp -pthread
// Run:     ./cache_probe

#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>
#include <cstdint>
#include <cstdlib>

static inline uint64_t rdtsc() {
    unsigned hi, lo;
    asm volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

void pin_thread(int cpu) {
    cpu_set_t set;
    CPU_ZERO(&set);
    CPU_SET(cpu, &set);
    if (pthread_setaffinity_np(pthread_self(), sizeof(set), &set) != 0) {
        perror("pthread_setaffinity_np");
    }
}

// Build a random pointer-chase array of size n
std::vector<size_t> build_ptr_array(size_t n) {
    std::vector<size_t> perm(n);
    for (size_t i = 0; i < n; ++i) perm[i] = i;
    std::mt19937_64 rng(12345);
    for (size_t i = n - 1; i > 0; --i) {
        size_t j = rng() % (i + 1);
        std::swap(perm[i], perm[j]);
    }
    std::vector<size_t> next(n);
    for (size_t i = 0; i < n; ++i) {
        next[perm[i]] = perm[(i + 1) % n];
    }
    return next;
}

double run_chase(const std::vector<size_t>& next, size_t iterations) {
    volatile size_t idx = 0;
    for (size_t w = 0; w < 10000; ++w) idx = next[idx]; // warm-up
    uint64_t t0 = rdtsc();
    for (size_t it = 0; it < iterations; ++it) {
        idx = next[idx];
    }
    uint64_t t1 = rdtsc();
    return double(t1 - t0) / iterations; // cycles per access
}

int main() {
    // Pin to CPU 0 (change if you want another)
    pin_thread(0);

    // Working set sizes to sweep (bytes)
    std::vector<size_t> sizes = {
        4 * 1024,       
        32 * 1024,      
        48 * 1024,      
        256 * 1024,     
        1 * 1024 * 1024,
        4 * 1024 * 1024,
        16 * 1024 * 1024,
        32 * 1024 * 1024, 
        64 * 1024 * 1024,
        128 * 1024 * 1024
    };

    size_t iterations = 50'000'000; // total pointer steps

    std::cout << "Working set (bytes)\tCycles/access\n";
    for (size_t ws : sizes) {
        size_t n = ws / sizeof(size_t);
        if (n < 16) n = 16;
        auto next = build_ptr_array(n);
        // fewer iterations for huge arrays to keep runtime reasonable
        size_t iters = iterations / (std::min(n, size_t(1e6)));
        if (iters < 1e6) iters = 1e6;

        double cpa = run_chase(next, iters);
        std::cout << ws << "\t" << cpa << "\n";
    }
    return 0;
}

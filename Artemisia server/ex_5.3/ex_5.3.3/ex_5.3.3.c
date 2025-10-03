/**
 * @file hpc_cache_latency_cycles.c
 * @brief A microbenchmark to measure cache and memory latencies in CPU cycles,
 * adapted for a high core-count server.
 *
 * This version is configured for a CPU architecture with the following approximate
 * per-core cache sizes:
 * - L1d Cache: 48 KiB
 * - L2 Cache:  2 MiB
 * - L3 Cache:  ~52.5 MiB (per NUMA node)
 *
 * It uses the CPU's Time-Stamp Counter (rdtsc) for high-precision timing.
 *
 * How to compile and run:
 * gcc -o hpc_cache_latency_cycles hpc_cache_latency_cycles.c -O2
 * ./hpc_cache_latency_cycles
 *
 * For best results, pin the process to a single CPU core:
 * taskset -c 0 ./hpc_cache_latency_cycles
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

// --- Configuration for the new HPC server ---
// Test size to fit within the 48 KiB L1 Data Cache
#define L1_TEST_SIZE (24 * 1024)
// Test size to fit within the 2 MiB L2 Cache (but overflow L1)
#define L2_TEST_SIZE (1 * 1024 * 1024)
// Test size to fit within the ~52.5 MiB L3 Cache (but overflow L2)
#define L3_TEST_SIZE (16 * 1024 * 1024)
// Test size to overflow the L3 Cache and force main memory access
#define MEM_TEST_SIZE (256 * 1024 * 1024)

// Number of memory accesses to perform for the measurement.
#define NUM_ACCESSES (200 * 1000 * 1000)

/**
 * @brief Reads the CPU's Time-Stamp Counter (TSC).
 * @return The current value of the TSC as a 64-bit integer.
 */
static inline unsigned long long read_cpu_cycles() {
    unsigned int lo, hi;
    __asm__ volatile("rdtsc" : "=a" (lo), "=d" (hi));
    return ((unsigned long long)hi << 32) | lo;
}

/**
 * @brief Shuffles an array of integers using the Fisher-Yates algorithm.
 * This creates a pseudo-random memory access pattern to defeat prefetchers.
 * @param array The array to shuffle.
 * @param n The number of elements in the array.
 */
void shuffle(int *array, size_t n) {
    if (n > 1) {
        for (size_t i = 0; i < n - 1; i++) {
            size_t j = i + rand() / (RAND_MAX / (n - i) + 1);
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

/**
 * @brief Measures the average memory access latency for a given buffer size.
 * @param buffer_size_bytes The size of the memory region to test.
 * @return The average latency per access in CPU cycles.
 */
double measure_latency(size_t buffer_size_bytes) {
    const size_t num_elements = buffer_size_bytes / sizeof(uintptr_t);
    uintptr_t *buffer = malloc(buffer_size_bytes);
    if (!buffer) {
        perror("Failed to allocate buffer");
        exit(EXIT_FAILURE);
    }

    int *indices = malloc(num_elements * sizeof(int));
    if (!indices) {
        perror("Failed to allocate indices");
        free(buffer);
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < num_elements; ++i) {
        indices[i] = i;
    }

    shuffle(indices, num_elements);

    // Build the "linked list" for pointer-chasing.
    for (size_t i = 0; i < num_elements - 1; ++i) {
        buffer[indices[i]] = (uintptr_t)&buffer[indices[i+1]];
    }
    buffer[indices[num_elements - 1]] = (uintptr_t)&buffer[indices[0]];

    // --- Measurement ---
    volatile uintptr_t *p = buffer;
    unsigned long long start_cycles, end_cycles;

    // Warm-up run
    for (size_t i = 0; i < num_elements * 2; ++i) {
        p = (uintptr_t *)*p;
    }

    // Actual measurement
    start_cycles = read_cpu_cycles();
    for (int i = 0; i < NUM_ACCESSES; ++i) {
        p = (uintptr_t *)*p;
    }
    end_cycles = read_cpu_cycles();

    // Cleanup
    free(indices);
    free(buffer);

    return (double)(end_cycles - start_cycles) / NUM_ACCESSES;
}

int main() {
    srand(time(NULL));

    printf("HPC Multi-Level Cache Latency Benchmark (in CPU Cycles)\n");
    printf("Targeting L1d=48KB, L2=2MB, L3=~52.5MB\n");
    printf("----------------------------------------\n");
    printf("Performing %d million memory accesses per test.\n\n", NUM_ACCESSES / 1000000);

    // --- L1 Cache ---
    double l1_latency = measure_latency(L1_TEST_SIZE);
    printf("L1 Cache Hit (working set: %d KB): %.2f cycles\n", L1_TEST_SIZE / 1024, l1_latency);

    // --- L2 Cache ---
    double l2_latency = measure_latency(L2_TEST_SIZE);
    printf("L2 Cache Hit (working set: %d MB): %.2f cycles\n", L2_TEST_SIZE / (1024 * 1024), l2_latency);

    // --- L3 Cache ---
    double l3_latency = measure_latency(L3_TEST_SIZE);
    printf("L3 Cache Hit (working set: %d MB): %.2f cycles\n", L3_TEST_SIZE / (1024 * 1024), l3_latency);

    // --- Main Memory ---
    double mem_latency = measure_latency(MEM_TEST_SIZE);
    printf("Main Memory Hit (working set: %d MB): %.2f cycles\n", MEM_TEST_SIZE / (1024 * 1024), mem_latency);

    printf("\n--- Estimated Miss Penalties (in CPU Cycles) ---\n");
    printf("L1 Miss Penalty (L2 Hit - L1 Hit):   %.2f cycles\n", l2_latency - l1_latency);
    printf("L2 Miss Penalty (L3 Hit - L2 Hit):   %.2f cycles\n", l3_latency - l2_latency);
    printf("L3 Miss Penalty (Mem Hit - L3 Hit):  %.2f cycles\n", mem_latency - l3_latency);

    return 0;
}

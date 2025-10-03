#define _GNU_SOURCE
#include <iostream>
#include <vector>
#include <thread>
#include <atomic>
#include <algorithm> // For std::sort
#include <numeric>   // For std::accumulate
#include <pthread.h>
#include <x86intrin.h>

// A shared memory address and synchronization flags
alignas(4096) volatile char target_address = 0;
std::atomic<bool> ready_flag(false);
std::atomic<bool> done_flag(false);

// Function to pin the current thread to a specific CPU core
void pin_thread_to_cpu(int cpu_num) {
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(cpu_num, &cpuset);
    if (pthread_setaffinity_np(pthread_self(), sizeof(cpu_set_t), &cpuset) != 0) {
        std::cerr << "Error setting thread affinity" << std::endl;
    }
}

// Simple function to measure access time to a volatile address
uint64_t time_access(volatile char* addr) {
    unsigned int junk;
    uint64_t start_time = __rdtscp(&junk);
    (void)*addr; // Volatile read
    uint64_t end_time = __rdtscp(&junk);
    _mm_lfence(); // Prevent reordering
    return end_time - start_time;
}

// Core 2: The "Evictor" thread
void evictor_thread() {
    pin_thread_to_cpu(2);

    // MODIFICATION #1: Set LLC size to your new configuration of 60 MiB.
    const size_t llc_size_bytes = 60 * 1024 * 1024;
    const size_t eviction_buffer_size = llc_size_bytes * 2; // Buffer is 2x LLC size
    std::vector<char> eviction_buffer(eviction_buffer_size);

    while (!ready_flag.load(std::memory_order_acquire)) {} // Wait for signal

    // Thrash the cache to evict the target address from the shared LLC
    for (size_t i = 0; i < eviction_buffer.size(); i += 64) {
        eviction_buffer[i]++;
    }
    _mm_mfence(); // Ensure writes are complete

    done_flag.store(true, std::memory_order_release); // Signal completion
}

int main() {
    const int num_trials = 1000;
    std::vector<uint64_t> results;
    results.reserve(num_trials);

    std::cout << "### Step 1: Establishing Baselines ###" << std::endl;

    // --- Measure Main Memory Latency (Cache Miss) ---
    (void)target_address; // Load into cache
    _mm_mfence();
    _mm_clflush((void*)&target_address); // Flush from all cache levels
    uint64_t miss_latency = time_access(&target_address);
    std::cout << "Baseline - Main Memory Access (L1/L2/L3 Miss): " << miss_latency << " cycles" << std::endl;

    // --- Measure LLC Hit Latency ---
    // MODIFICATION #2: Your per-core L2 is 256 KiB. This 512 KiB buffer
    // helps evict the target from L1/L2 to better measure an L3 hit.
    std::vector<char> l2_evict(512 * 1024); 
    for(size_t i = 0; i < l2_evict.size(); i += 64) { l2_evict[i]++; }
    (void)target_address; // Access target to ensure it's in L3
    uint64_t hit_latency = time_access(&target_address);
    std::cout << "Baseline - Cache Access (Likely L3 Hit):       " << hit_latency << " cycles" << std::endl;
    std::cout << "\n### Step 2: Running Cross-Core Eviction Test ###" << std::endl;
    std::cout << "Performing " << num_trials << " trials..." << std::endl;


    for (int i = 0; i < num_trials; ++i) {
        ready_flag.store(false);
        done_flag.store(false);

        // 1. Victim (main thread) loads the address
        pin_thread_to_cpu(1);
        (void)target_address;
        _mm_mfence();

        // 2. Start the evictor thread
        std::thread t2(evictor_thread);

        // 3. Signal evictor to start
        ready_flag.store(true, std::memory_order_release);

        // 4. Wait for evictor to finish
        while (!done_flag.load(std::memory_order_acquire)) {}
        t2.join();

        // 5. Time the final re-access
        results.push_back(time_access(&target_address));
    }

    std::cout << "\n### Step 3: Analyzing Results ###" << std::endl;

    // --- Analysis ---
    std::sort(results.begin(), results.end());
    uint64_t median_time = results[results.size() / 2];

    std::cout << "Median re-access time after LLC eviction: " << median_time << " cycles" << std::endl;

    // --- Conclusion ---
    // A simple threshold: if the median is less than halfway to a full memory miss,
    // it's a cache hit.
    uint64_t threshold = (hit_latency + miss_latency) / 2;
    std::cout << "Decision Threshold (midpoint): " << threshold << " cycles" << std::endl;

    std::cout << "\n## Conclusion ##" << std::endl;
    if (median_time < threshold) {
        std::cout << "Result: The median time is close to the cache hit baseline." << std::endl;
        std::cout << "This means the data remained in a private cache (L1/L2) after LLC eviction." << std::endl;
        std::cout << "Verdict: Your LLC is NON-INCLUSIVE." << std::endl;
    } else {
        std::cout << "Result: The median time is close to the main memory baseline." << std::endl;
        std::cout << "This means the data was evicted from private caches when evicted from the LLC." << std::endl;
        std::cout << "Verdict: Your LLC is INCLUSIVE." << std::endl;
    }

    return 0;
}
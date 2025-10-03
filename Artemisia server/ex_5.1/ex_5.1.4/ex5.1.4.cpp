#include <iostream>
#include <cstdint>
#include <thread>
#include <sched.h>

static inline uint64_t rdtsc(){
    unsigned hi, lo;
    asm volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

int main() {
    const size_t N = 500'000'000;  // larger loop to reduce noise

    // Pin thread to CPU 0 for consistent measurements
    cpu_set_t set;
    CPU_ZERO(&set);
    CPU_SET(0, &set);
    pthread_setaffinity_np(pthread_self(), sizeof(set), &set);

    volatile uint64_t x = 0;               // Dependent chain
    volatile uint64_t a = 0, b = 0, c = 0, d = 0; // Independent chain

    // --- Dependent chain with forced dependency ---
    uint64_t t0 = rdtsc();
    for(size_t i = 0; i < N; ++i){
        x = (x + 1) ^ (x << 1);  // force each instruction to depend on previous
        x = (x + 2) ^ (x >> 1);
        x = (x + 3) ^ (x << 2);
        x = (x + 4) ^ (x >> 2);
    }
    uint64_t t1 = rdtsc();
    double dependent_cycles = double(t1 - t0)/(N*4);
    std::cout << "Dependent chain cycles/instruction: " << dependent_cycles << "\n";

    // --- Independent chain ---
    t0 = rdtsc();
    for(size_t i = 0; i < N; ++i){
        a = a + 1;
        b = b + 1;
        c = c + 1;
        d = d + 1;
    }
    t1 = rdtsc();
    double independent_cycles = double(t1 - t0)/(N*4);
    std::cout << "Independent chain cycles/instruction: " << independent_cycles << "\n";

    // Print dependent variable to prevent optimization
    std::cout << "Sink values: " << x << ", " << a << ", " << b << ", " << c << ", " << d << "\n";

    return 0;
}

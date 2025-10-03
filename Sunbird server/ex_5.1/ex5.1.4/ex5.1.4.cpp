#include <iostream>
#include <cstdint>

static inline uint64_t rdtsc(){
    unsigned hi, lo;
    asm volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

int main() {
    const size_t N = 100'000'000;
    volatile uint64_t x = 0;
    volatile uint64_t a = 0, b = 0, c = 0, d = 0;

    // --- Dependent chain ---
    uint64_t t0 = rdtsc();
    for(size_t i = 0; i < N; ++i){
        x = x + 1;
        x = x + 1;
        x = x + 1;
        x = x + 1;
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

    return 0;
}

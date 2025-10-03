#include <iostream>
#include <cstdint>
#include <iomanip> // For setting precision

// A large number of iterations
const long long NUM_OPS = 300000000;
// Unroll 8 operations per loop to reduce loop overhead
const int OPS_PER_LOOP = 8;
const long long NUM_LOOPS = NUM_OPS / OPS_PER_LOOP;

int main() {
    uint64_t start_cycles, end_cycles;
    uint64_t overhead_start_cycles, overhead_end_cycles;

    // --- Part 1: Measure the loop WITH the dependency chain ---
    asm volatile (
        // Initialize registers
        "vpxor %%ymm0, %%ymm0, %%ymm0\n\t"
        "vpxor %%ymm1, %%ymm1, %%ymm1\n\t"

        // Serialize and get start time
        "cpuid\n\t"
        "rdtsc\n\t"
        "movq %%rax, %0\n\t"

        // The main measurement loop
        "movq %2, %%rcx\n\t"
        "latency_loop_start:\n\t"

        // --- 8 Dependent VPXOR instructions ---
        // Each instruction depends on the result of the one before it.
        "vpxor %%ymm1, %%ymm0, %%ymm0\n\t"
        "vpxor %%ymm1, %%ymm0, %%ymm0\n\t"
        "vpxor %%ymm1, %%ymm0, %%ymm0\n\t"
        "vpxor %%ymm1, %%ymm0, %%ymm0\n\t"
        "vpxor %%ymm1, %%ymm0, %%ymm0\n\t"
        "vpxor %%ymm1, %%ymm0, %%ymm0\n\t"
        "vpxor %%ymm1, %%ymm0, %%ymm0\n\t"
        "vpxor %%ymm1, %%ymm0, %%ymm0\n\t"

        "dec %%rcx\n\t"
        "jnz latency_loop_start\n\t"

        // Serialize and get end time
        "cpuid\n\t"
        "rdtsc\n\t"
        "movq %%rax, %1\n\t"

        : "=m" (start_cycles), "=m" (end_cycles)
        : "r" (NUM_LOOPS)
        : "rax", "rbx", "rcx", "rdx", "ymm0", "ymm1", "memory"
    );

    // --- Part 2: Measure the EMPTY loop to find the overhead ---
    asm volatile (
        "cpuid\n\t"
        "rdtsc\n\t"
        "movq %%rax, %0\n\t"

        "movq %2, %%rcx\n\t"
        "overhead_loop_start:\n\t"
        // This loop is identical but has NO vpxor instructions.
        "dec %%rcx\n\t"
        "jnz overhead_loop_start\n\t"

        "cpuid\n\t"
        "rdtsc\n\t"
        "movq %%rax, %1\n\t"

        : "=m" (overhead_start_cycles), "=m" (overhead_end_cycles)
        : "r" (NUM_LOOPS)
        : "rax", "rbx", "rcx", "rdx", "memory"
    );

    uint64_t total_cycles = end_cycles - start_cycles;
    uint64_t overhead_cycles = overhead_end_cycles - overhead_start_cycles;
    uint64_t net_cycles = total_cycles - overhead_cycles;
    
    double latency = static_cast<double>(net_cycles) / NUM_OPS;

    std::cout << std::fixed << std::setprecision(5);
    std::cout << "--- AVX2 VPXOR Latency ---" << std::endl;
    std::cout << "Total Operations:       " << NUM_OPS << std::endl;
    std::cout << "Total Cycles (w/ ops):  " << total_cycles << std::endl;
    std::cout << "Loop Overhead Cycles:   " << overhead_cycles << std::endl;
    std::cout << "Net Cycles (for ops):   " << net_cycles << std::endl;
    std::cout << "---------------------------------" << std::endl;
    std::cout << "Latency (Cycles/Op):  " << latency << std::endl;

    return 0;
}
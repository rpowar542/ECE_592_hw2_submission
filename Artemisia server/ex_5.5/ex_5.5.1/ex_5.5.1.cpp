// #include <iostream>
// #include <cstdint>

// // Read TSC
// inline uint64_t rdtscp() {
//     uint32_t lo, hi;
//     asm volatile("rdtscp" : "=a"(lo), "=d"(hi) :: "rcx");
//     return ((uint64_t)hi << 32) | lo;
// }

// int main() {
//     const long long REPEATS = 10000000;          // outer loop count
//     const int INSTRUCTIONS_PER_LOOP = 16;        // unrolled vpaddq per iteration
//     const long long TOTAL_INSTRUCTIONS = REPEATS * INSTRUCTIONS_PER_LOOP;

//     // zero accumulators
//     asm volatile (
//         "vpxor %%ymm0, %%ymm0, %%ymm0\n\t"
//         "vpxor %%ymm1, %%ymm1, %%ymm1\n\t"
//         "vpxor %%ymm2, %%ymm2, %%ymm2\n\t"
//         "vpxor %%ymm3, %%ymm3, %%ymm3\n\t"
//         "vpxor %%ymm4, %%ymm4, %%ymm4\n\t"
//         "vpxor %%ymm5, %%ymm5, %%ymm5\n\t"
//         "vpxor %%ymm6, %%ymm6, %%ymm6\n\t"
//         "vpxor %%ymm7, %%ymm7, %%ymm7\n\t"
//         : : : "ymm0","ymm1","ymm2","ymm3","ymm4","ymm5","ymm6","ymm7");

//     uint64_t start = rdtscp();

//     for (long long i = 0; i < REPEATS; ++i) {
//         asm volatile (
//             // 16 independent vpaddq instructions (8 streams *2)
//             "vpaddq %%ymm8, %%ymm0, %%ymm0\n\t"
//             "vpaddq %%ymm9, %%ymm1, %%ymm1\n\t"
//             "vpaddq %%ymm10, %%ymm2, %%ymm2\n\t"
//             "vpaddq %%ymm11, %%ymm3, %%ymm3\n\t"
//             "vpaddq %%ymm12, %%ymm4, %%ymm4\n\t"
//             "vpaddq %%ymm13, %%ymm5, %%ymm5\n\t"
//             "vpaddq %%ymm14, %%ymm6, %%ymm6\n\t"
//             "vpaddq %%ymm15, %%ymm7, %%ymm7\n\t"
//             "vpaddq %%ymm8, %%ymm0, %%ymm0\n\t"
//             "vpaddq %%ymm9, %%ymm1, %%ymm1\n\t"
//             "vpaddq %%ymm10, %%ymm2, %%ymm2\n\t"
//             "vpaddq %%ymm11, %%ymm3, %%ymm3\n\t"
//             "vpaddq %%ymm12, %%ymm4, %%ymm4\n\t"
//             "vpaddq %%ymm13, %%ymm5, %%ymm5\n\t"
//             "vpaddq %%ymm14, %%ymm6, %%ymm6\n\t"
//             "vpaddq %%ymm15, %%ymm7, %%ymm7\n\t"
//             :
//             :
//             : "ymm0","ymm1","ymm2","ymm3","ymm4","ymm5","ymm6","ymm7");
//     }

//     uint64_t end = rdtscp();
//     uint64_t total_cycles = end - start;

//     double cpi = static_cast<double>(total_cycles) / TOTAL_INSTRUCTIONS;
//     double ipc = static_cast<double>(TOTAL_INSTRUCTIONS) / total_cycles;

//     std::cout << "Total Instructions: " << TOTAL_INSTRUCTIONS << "\n";
//     std::cout << "Total Cycles:       " << total_cycles << "\n";
//     std::cout << "---------------------------------\n";
//     std::cout << "Saturated CPI: " << cpi << "\n";
//     std::cout << "Saturated IPC: " << ipc << "\n";
// }

#include <iostream>
#include <cstdint>

// A large number of iterations to ensure the measurement is stable
const long long NUM_OPS = 300000000; // 300 Million operations

int main() {
    // We will perform 16 independent vpxor operations per loop iteration (unrolled)
    // to saturate the CPU. This provides 8 independent streams.
    // e.g., ymm0 ^= ymm1, ymm2 ^= ymm3, ...
    const int OPS_PER_LOOP = 16;
    const long long NUM_LOOPS = NUM_OPS / OPS_PER_LOOP;

    uint64_t start_cycles, end_cycles;
    
    // Using volatile assembly prevents the compiler from optimizing our benchmark away.
    // The "memory" clobber tells the compiler that memory might change, which helps
    // enforce ordering around the asm block.
    asm volatile (
        // Initialize all YMM registers to a known state (e.g., all zeros)
        "vpxor %%ymm0, %%ymm0, %%ymm0\n\t"
        "vmovaps %%ymm0, %%ymm1\n\t"
        "vmovaps %%ymm0, %%ymm2\n\t"
        "vmovaps %%ymm0, %%ymm3\n\t"
        "vmovaps %%ymm0, %%ymm4\n\t"
        "vmovaps %%ymm0, %%ymm5\n\t"
        "vmovaps %%ymm0, %%ymm6\n\t"
        "vmovaps %%ymm0, %%ymm7\n\t"
        "vmovaps %%ymm0, %%ymm8\n\t"
        "vmovaps %%ymm0, %%ymm9\n\t"
        "vmovaps %%ymm0, %%ymm10\n\t"
        "vmovaps %%ymm0, %%ymm11\n\t"
        "vmovaps %%ymm0, %%ymm12\n\t"
        "vmovaps %%ymm0, %%ymm13\n\t"
        "vmovaps %%ymm0, %%ymm14\n\t"
        "vmovaps %%ymm0, %%ymm15\n\t"
        
        // Serialize execution to ensure all previous instructions are complete
        "cpuid\n\t"
        
        // Read the Time Stamp Counter for the start time
        "rdtsc\n\t"
        "movq %%rax, %0\n\t" // Store the low 32 bits of the cycle count
        
        // The main measurement loop
        "movq %2, %%rcx\n\t" // Load loop counter
        "loop_start:\n\t"
        
        // --- 16 Independent VPXOR instructions (unrolled) ---
        // This provides 8 dependency chains, e.g., ymm0 depends on its previous value.
        // But ymm0 is independent of ymm2, ymm4, etc.
        "vpxor %%ymm1, %%ymm0, %%ymm0\n\t"
        "vpxor %%ymm3, %%ymm2, %%ymm2\n\t"
        "vpxor %%ymm5, %%ymm4, %%ymm4\n\t"
        "vpxor %%ymm7, %%ymm6, %%ymm6\n\t"
        "vpxor %%ymm9, %%ymm8, %%ymm8\n\t"
        "vpxor %%ymm11, %%ymm10, %%ymm10\n\t"
        "vpxor %%ymm13, %%ymm12, %%ymm12\n\t"
        "vpxor %%ymm15, %%ymm14, %%ymm14\n\t"
        // Repeat to have a total of 16 ops per loop to further reduce overhead
        "vpxor %%ymm1, %%ymm0, %%ymm0\n\t"
        "vpxor %%ymm3, %%ymm2, %%ymm2\n\t"
        "vpxor %%ymm5, %%ymm4, %%ymm4\n\t"
        "vpxor %%ymm7, %%ymm6, %%ymm6\n\t"
        "vpxor %%ymm9, %%ymm8, %%ymm8\n\t"
        "vpxor %%ymm11, %%ymm10, %%ymm10\n\t"
        "vpxor %%ymm13, %%ymm12, %%ymm12\n\t"
        "vpxor %%ymm15, %%ymm14, %%ymm14\n\t"

        "dec %%rcx\n\t"      // Decrement loop counter
        "jnz loop_start\n\t" // Jump if not zero
        
        // Read the Time Stamp Counter for the end time
        "rdtsc\n\t"
        "movq %%rax, %1\n\t" // Store the end cycle count
        
        // Serialize execution again to ensure the measurement loop is complete
        "cpuid\n\t"
        
        : "=m" (start_cycles), "=m" (end_cycles) // Output operands
        : "r" (NUM_LOOPS)                       // Input operands
        : "rax", "rbx", "rcx", "rdx", "ymm0", "ymm1", "ymm2", "ymm3", "ymm4", "ymm5", 
          "ymm6", "ymm7", "ymm8", "ymm9", "ymm10", "ymm11", "ymm12", "ymm13", "ymm14", "ymm15", "memory" // Clobbered registers
    );

    uint64_t total_cycles = end_cycles - start_cycles;
    double cpi = static_cast<double>(total_cycles) / NUM_OPS;
    double ipc = 1.0 / cpi;

    std::cout << "--- AVX2 VPXOR Throughput ---" << std::endl;
    std::cout << "Total Operations: " << NUM_OPS << std::endl;
    std::cout << "Total Cycles:     " << total_cycles << std::endl;
    std::cout << "---------------------------------" << std::endl;
    std::cout << "CPI (Cycles Per Instruction): " << cpi << std::endl;
    std::cout << "IPC (Instructions Per Cycle): " << ipc << std::endl;

    return 0;
}
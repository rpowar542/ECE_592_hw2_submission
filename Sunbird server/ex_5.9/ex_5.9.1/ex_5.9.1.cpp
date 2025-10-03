#include <iostream>
#include <chrono>
#include <iomanip>

// A large number of iterations for the outer loop
const long long ITERATIONS = 10'000'000;

// CORRECTED: UNROLL_FACTOR must be a #define to be used in the stringizing macro.
#define UNROLL_FACTOR 256

// Helper macros to correctly convert a macro's value to a string literal
#define STRINGIFY(x) #x
#define TOSTRING(x) STRINGIFY(x)

// This macro creates a function with a massively unrolled loop of NOPs.
#define UNROLLED_NOP_LOOP(N) \
void loop_unrolled_##N() { \
    for (long long i = 0; i < ITERATIONS; ++i) { \
        asm volatile ( \
            /* \
             * This inner .rept directive repeats the NOP block UNROLL_FACTOR times. \
             * The TOSTRING helper correctly converts the UNROLL_FACTOR value to "256". \
            */ \
            ".rept " TOSTRING(UNROLL_FACTOR) "\n\t" \
            ".rept " #N "\n\t" \
            "nop\n\t" \
            ".endr\n\t" \
            ".endr" \
            : \
            : \
            : "memory" \
        ); \
    } \
}

// Generate test functions for 1 to 16 NOPs per block
UNROLLED_NOP_LOOP(1)
UNROLLED_NOP_LOOP(2)
UNROLLED_NOP_LOOP(3)
UNROLLED_NOP_LOOP(4)
UNROLLED_NOP_LOOP(5)
UNROLLED_NOP_LOOP(6)
UNROLLED_NOP_LOOP(7)
UNROLLED_NOP_LOOP(8)
UNROLLED_NOP_LOOP(9)
UNROLLED_NOP_LOOP(10)
UNROLLED_NOP_LOOP(11)
UNROLLED_NOP_LOOP(12)
UNROLLED_NOP_LOOP(13)
UNROLLED_NOP_LOOP(14)
UNROLLED_NOP_LOOP(15)
UNROLLED_NOP_LOOP(16)


// An array of function pointers to call our generated loops
void (*loops[])() = {
    loop_unrolled_1, loop_unrolled_2, loop_unrolled_3, loop_unrolled_4,
    loop_unrolled_5, loop_unrolled_6, loop_unrolled_7, loop_unrolled_8,
    loop_unrolled_9, loop_unrolled_10, loop_unrolled_11, loop_unrolled_12,
    loop_unrolled_13, loop_unrolled_14, loop_unrolled_15, loop_unrolled_16
};

int main() {
    std::cout << "Starting benchmark to find true processor fetch width...\n";
    std::cout << "(This uses a large loop body to bypass the uop cache)\n";
    std::cout << "------------------------------------------------------------\n";
    std::cout << std::left << std::setw(15) << "# NOPs"
              << std::setw(25) << "ns per NOP block" << std::endl;
    std::cout << "------------------------------------------------------------\n";


    for (int n = 1; n <= 16; ++n) {
        auto start = std::chrono::high_resolution_clock::now();
        
        loops[n - 1]();
        
        auto end = std::chrono::high_resolution_clock::now();
        
        auto duration_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        // We divide by ITERATIONS * UNROLL_FACTOR to get the time for a single block of N NOPs.
        double ns_per_block = static_cast<double>(duration_ns) / (ITERATIONS * UNROLL_FACTOR);
        
        std::cout << std::left << std::setw(15) << n
                  << std::fixed << std::setprecision(3) << std::setw(25) << ns_per_block
                  << std::endl;
    }

    std::cout << "------------------------------------------------------------\n";

    return 0;
}


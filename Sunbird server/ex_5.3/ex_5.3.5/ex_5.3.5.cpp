#include <iostream>
#include <vector>
#include <numeric>
#include <x86intrin.h>

// Use this function to prevent the compiler from optimizing away the loop
void escape(void* p) {
    asm volatile("" : : "g"(p) : "memory");
}

int main() {
    // Number of accesses to average over for each test
    const long long num_accesses = 2000000;

    std::cout << "ArraySize(KB),Stride(Bytes),Latency(cycles)" << std::endl;

    // Loop through different array sizes (powers of 2, from 4KB to 128MB)
    for (size_t size_kb = 4; size_kb <= 128 * 1024; size_kb *= 2) {
        size_t current_size = size_kb * 1024;
        std::vector<char> buffer(current_size);
        
        // Loop through different strides (powers of 2, from 64B to 2MB)
        for (size_t stride = 64; stride <= 2 * 1024 * 1024; stride *= 2) {
            // Use a mask to ensure accesses wrap around within the buffer
            size_t mask = current_size - 1;
            unsigned int junk = 0;

            // Warm up the cache for this configuration
            for (long long i = 0; i < num_accesses; ++i) {
                buffer[(i * stride) & mask]++;
            }

            uint64_t start = __rdtscp(&junk);
            for (long long i = 0; i < num_accesses; ++i) {
                buffer[(i * stride) & mask]++;
            }
            uint64_t end = __rdtscp(&junk);
            
            escape(buffer.data());

            double latency_per_access = static_cast<double>(end - start) / num_accesses;
            std::cout << size_kb << "," << stride << "," << latency_per_access << std::endl;
        }
    }

    return 0;
}
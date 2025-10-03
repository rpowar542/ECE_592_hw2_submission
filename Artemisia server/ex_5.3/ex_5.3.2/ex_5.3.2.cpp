#include <iostream>
#include <vector>
#include <chrono>
#include <numeric>

// A function to prevent the compiler from optimizing away memory accesses
void escape(void* p) {
    asm volatile("" : : "g"(p) : "memory");
}

int main() {
    // A large array to ensure our accesses don't get too localized.
    // 32MB should be larger than most L2/L3 caches.
    const int array_size = 32 * 1024 * 1024;
    std::vector<char> data(array_size);

    // Number of accesses to perform for each stride test
    const long long num_accesses = 10000000;

    std::cout << "Stride (Bytes),Latency (ns)" << std::endl;

    // Test strides from 1 byte up to 512 bytes, doubling each time
    for (int stride = 1; stride <= 512; stride *= 2) {
        // Use a mask to keep our accesses within the array bounds
        int mask = array_size - 1;

        // Start timing
        auto start = std::chrono::high_resolution_clock::now();

        for (long long i = 0; i < num_accesses; ++i) {
            // Access the array using the current stride
            data[(i * stride) & mask]++;
        }

        // Stop timing
        auto end = std::chrono::high_resolution_clock::now();

        auto duration_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        double latency_per_access = static_cast<double>(duration_ns) / num_accesses;

        std::cout << stride << "," << latency_per_access << std::endl;

        escape(data.data());
    }

    return 0;
}
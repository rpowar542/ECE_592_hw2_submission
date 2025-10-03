#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <random>
#include <string>
#include <cstdlib> // For posix_memalign and free

#ifdef _MSC_VER
#include <intrin.h>
#define rdtsc __rdtsc
#else
#include <x86intrin.h>
#define rdtsc __rdtsc
#endif

// Black hole function to prevent compiler optimization
void escape(void* p) {
    asm volatile("" : : "g"(p) : "memory");
}

// --- Configuration ---
// We will test up to this many "ways" in a single TLB set.
const int MAX_WAYS_TO_TEST = 32; 
const long TRAVERSALS = 100000;

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <page_size_in_bytes> <stride_in_bytes>" << std::endl;
        return 1;
    }
    
    long long page_size = std::stoll(argv[1]);
    long long stride = std::stoll(argv[2]);

    // Allocate enough memory to accommodate the maximum number of strided accesses.
    size_t allocation_size = static_cast<size_t>(MAX_WAYS_TO_TEST) * stride;
    char* memory_buffer;
    if (posix_memalign((void**)&memory_buffer, page_size, allocation_size) != 0) {
        std::cerr << "Failed to allocate aligned memory." << std::endl;
        return 1;
    }

    std::cout << "# Testing TLB Associativity" << std::endl;
    std::cout << "# Page Size: " << page_size << " bytes, Stride: " << stride << " bytes" << std::endl;
    std::cout << "Ways, Avg Latency (cycles)" << std::endl;

    for (int num_ways = 1; num_ways <= MAX_WAYS_TO_TEST; ++num_ways) {
        // Ensure we don't access memory beyond our allocation. This is a safety check.
        if (static_cast<size_t>(num_ways -1) * stride >= allocation_size) {
            break;
        }

        // Create a list of indices 0, 1, 2, ..., num_ways-1
        std::vector<int> indices(num_ways);
        std::iota(indices.begin(), indices.end(), 0);
        
        // Shuffle the indices to create a random traversal order to defeat prefetchers.
        std::random_device rd;
        std::mt19937 g(rd()); 
        std::shuffle(indices.begin(), indices.end(), g);

        // --- Build the pointer-chasing linked list using the STRIDE ---
        for (int i = 0; i < num_ways - 1; ++i) {
            // Address of current page = buffer_start + index[i] * stride
            char** current_page_ptr = reinterpret_cast<char**>(&memory_buffer[static_cast<size_t>(indices[i]) * stride]);
            // Address of next page = buffer_start + index[i+1] * stride
            char* next_page_addr = &memory_buffer[static_cast<size_t>(indices[i+1]) * stride];
            *current_page_ptr = next_page_addr;
        }
        // Link the last page back to the first page to create a cycle.
        char** last_page_ptr = reinterpret_cast<char**>(&memory_buffer[static_cast<size_t>(indices[num_ways - 1]) * stride]);
        char* first_page_addr = &memory_buffer[static_cast<size_t>(indices[0]) * stride];
        *last_page_ptr = first_page_addr;

        // --- Perform the timing measurement ---
        volatile char* p = memory_buffer + static_cast<size_t>(indices[0]) * stride; // Start at the first page in the shuffled list
        
        unsigned long long start_time = rdtsc();
        for (long i = 0; i < TRAVERSALS; ++i) {
            p = *(reinterpret_cast<volatile char**>(const_cast<char*>(p)));
        }
        unsigned long long end_time = rdtsc();
        
        escape((void*)p); // Prevent the loop from being optimized away.

        double avg_latency = static_cast<double>(end_time - start_time) / TRAVERSALS;
        std::cout << num_ways << "," << avg_latency << std::endl;
    }

    free(memory_buffer);
    return 0;
}
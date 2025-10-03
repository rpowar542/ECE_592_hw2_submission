#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>
#include <random>
#include <string>

#ifdef _MSC_VER
#include <intrin.h>
#define rdtsc __rdtsc
#else
#include <x86intrin.h>
#define rdtsc __rdtsc
#endif

// --- NEW: Black hole function to prevent compiler optimization ---
// This uses inline assembly to create a compiler barrier.
// It tells the compiler that the pointer 'p' is being used in a way
// it cannot analyze, forcing it to compute the value of 'p'.
void escape(void* p) {
    asm volatile("" : : "g"(p) : "memory");
}

// --- Configuration ---
const int MAX_PAGES = 4096;
const long TRAVERSALS = 100000;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <page_size_in_bytes>" << std::endl;
        return 1;
    }
    
    long long page_size = std::stoll(argv[1]);
    size_t allocation_size = static_cast<size_t>(MAX_PAGES) * page_size;
    // Use posix_memalign to ensure the buffer is page-aligned, which is good practice.
    char* memory_buffer;
    if (posix_memalign((void**)&memory_buffer, page_size, allocation_size) != 0) {
        std::cerr << "Failed to allocate aligned memory." << std::endl;
        return 1;
    }

    std::cout << "# Testing Page Size: " << page_size << " bytes with smart stepping" << std::endl;
    std::cout << "Pages, Avg Latency (cycles)" << std::endl;

    for (int num_pages = 1; num_pages <= MAX_PAGES; ) {
        if (static_cast<size_t>(num_pages) * page_size > allocation_size) break;

        std::vector<int> indices(num_pages);
        std::iota(indices.begin(), indices.end(), 0);
        std::random_device rd;
        std::mt19937 g(rd()); 
        std::shuffle(indices.begin(), indices.end(), g);

        for (int i = 0; i < num_pages - 1; ++i) {
            char** current_page_ptr = reinterpret_cast<char**>(&memory_buffer[static_cast<size_t>(indices[i]) * page_size]);
            char* next_page_addr = &memory_buffer[static_cast<size_t>(indices[i+1]) * page_size];
            *current_page_ptr = next_page_addr;
        }
        char** last_page_ptr = reinterpret_cast<char**>(&memory_buffer[static_cast<size_t>(indices[num_pages - 1]) * page_size]);
        char* first_page_addr = &memory_buffer[static_cast<size_t>(indices[0]) * page_size];
        *last_page_ptr = first_page_addr;

        volatile char* p = memory_buffer;
        unsigned long long start_time = rdtsc();
        for (long i = 0; i < TRAVERSALS; ++i) {
            char* non_volatile_p = const_cast<char*>(p);
            p = *(reinterpret_cast<volatile char**>(non_volatile_p));
        }
        unsigned long long end_time = rdtsc();
        
        // --- THE NEW FIX ---
        // Pass the pointer to the black hole function.
        escape((void*)p);

        double avg_latency = static_cast<double>(end_time - start_time) / TRAVERSALS;
        std::cout << num_pages << "," << avg_latency << std::endl;
        
        if (num_pages < 128) num_pages += 1;
        else if (num_pages < 2048) num_pages += 8;
        else num_pages += 32;
    }

    free(memory_buffer); // Use free for memory allocated with posix_memalign
    return 0;
}
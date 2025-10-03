#include <iostream>
#include <vector>
#include <chrono>
#include <numeric>
#include <algorithm>
#include <random>

// Function to run the core test loop
void run_test(const std::vector<int>& data, const char* test_name) {
    long long sum = 0;
    long long count = 0; // Add a second variable
    const int threshold = 128;

    auto start_time = std::chrono::high_resolution_clock::now();

    for (int r = 0; r < 100; ++r) {
        for (int x : data) {
            // The branch we are testing
            if (x < threshold) {
                sum += x;
                // Add a second, dependent operation to make it too complex for a cmov
                count++; 
            }
        }
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count();

    std::cout << "Test: " << test_name << "\tTime: " << duration_ms << " ms" << std::endl;
    // Use the results to prevent the compiler from optimizing the loop away
    volatile long long sink = sum + count; 
}

int main() {
    const size_t array_size = 32768;
    std::vector<int> data(array_size);

    std::mt19937 rng(123);
    std::uniform_int_distribution<int> dist(0, 255);
    for (size_t i = 0; i < array_size; ++i) {
        data[i] = dist(rng);
    }

    // --- Predictable Test (Sorted Data) ---
    std::sort(data.begin(), data.end());
    run_test(data, "Predictable (Sorted)");

    // --- Unpredictable Test (Shuffled Data) ---
    std::shuffle(data.begin(), data.end(), rng);
    run_test(data, "Unpredictable (Shuffled)");
    
    return 0;
}
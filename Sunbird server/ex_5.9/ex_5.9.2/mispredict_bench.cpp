#define _GNU_SOURCE
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstdint>
#include <sched.h>
#include <unistd.h>
#include <x86intrin.h>

#define NUM_NODES (1 << 16)
#define ACCESSES_PER_RUN (1 << 20)

// The Node structure remains the same as in the C version.
struct Node {
    Node *next;
    int payload;
};

// The shuffle function (Fisher-Yates shuffle) is also directly translated.
void shuffle(int *array, size_t n) {
    if (n > 1) {
        for (size_t i = n - 1; i > 0; i--) {
            size_t j = rand() % (i + 1);
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }
}

int main() {
    // --- Setup ---

    // 1. Pin to a single core to ensure consistent measurements.
    cpu_set_t cpuset;
    CPU_ZERO(&cpuset);
    CPU_SET(1, &cpuset);
    if (sched_setaffinity(0, sizeof(cpu_set_t), &cpuset) == -1) {
        perror("sched_setaffinity");
        return 1;
    }

    // 2. Allocate memory using C++ `new` operator.
    Node* nodes = new Node[NUM_NODES];
    int* indices = new int[NUM_NODES];
    for (int i = 0; i < NUM_NODES; i++) {
        indices[i] = i;
    }

    // 3. Set up the circular linked list sequentially.
    for (int i = 0; i < NUM_NODES - 1; i++) {
        nodes[indices[i]].next = &nodes[indices[i+1]];
        nodes[indices[i]].payload = rand();
    }
    nodes[indices[NUM_NODES - 1]].next = &nodes[indices[0]];
    nodes[indices[NUM_NODES - 1]].payload = rand();

    unsigned int junk;
    uint64_t start, end;
    
    // --- 1. Measure Baseline (Pointer Chasing) ---
    // This loop measures the time to traverse the linked list without any
    // unpredictable branches, establishing a baseline.
    volatile Node *current = &nodes[0];
    
    // Warmup phase to bring data into cache and prime the branch predictor.
    for(int i = 0; i < ACCESSES_PER_RUN; i++) {
        current = current->next;
    }
    
    start = __rdtscp(&junk);
    for(int i = 0; i < ACCESSES_PER_RUN; i++) {
        current = current->next;
    }
    end = __rdtscp(&junk);
    double baseline_cycles = static_cast<double>(end - start) / ACCESSES_PER_RUN;

    // Note: This shuffle call from the original code does not affect the
    // already-built linked list's structure.
    shuffle(indices, NUM_NODES);
    
    // --- 2. Measure Mispredicted Branch ---
    // This loop includes a data-dependent branch (`if`) that is hard for the
    // CPU's branch predictor to guess correctly.
    current = &nodes[0];
    volatile int dummy = 0;

    // Warmup phase for the second measurement.
    for(int i = 0; i < ACCESSES_PER_RUN; i++) {
        if (current->payload & 1) dummy++;
        current = current->next;
    }

    start = __rdtscp(&junk);
    for(int i = 0; i < ACCESSES_PER_RUN; i++) {
        if (current->payload & 1) dummy++;
        current = current->next;
    }
    end = __rdtscp(&junk);
    double mispredicted_cycles = static_cast<double>(end - start) / ACCESSES_PER_RUN;
    
    // --- 3. Calculate and Print the Penalty ---
    double misprediction_penalty = mispredicted_cycles - baseline_cycles;
    
    std::cout << std::fixed; // Use fixed-point notation for floating-point numbers.
    std::cout << "--- Pipeline Depth Estimation ---\n";
    std::cout << std::setprecision(2) << "Cycles per mispredicted iteration: " << mispredicted_cycles << "\n";
    std::cout << std::setprecision(2) << "Measured baseline for correct prediction:  " << baseline_cycles << "\n";
    std::cout << "-----------------------------------------\n";
    std::cout << std::setprecision(0) << "Estimated Branch Misprediction Penalty: " << misprediction_penalty << " cycles\n";
    std::cout << "-----------------------------------------\n";

    // Clean up memory using C++ `delete[]`.
    delete[] indices;
    delete[] nodes;
    
    return 0;
}

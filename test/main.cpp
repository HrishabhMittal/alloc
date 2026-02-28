#include "heap.hpp"
#include <iostream>
#include <vector>
#include <random>
#include <iomanip>

// gpt ahh test file
void check_heap_health() {
    if (!heap::heap) {
        std::cout << "Heap is uninitialized." << std::endl;
        return;
    }
    size_t forward_count = 0;
    size_t backward_count = 0;
    size_t total_computed_size = 0;
    size_t free_chunks = 0;
    size_t allocated_chunks = 0;
    heap::heap_chunk_t* current = heap::heap;
    heap::heap_chunk_t* last = nullptr;
    while (current != nullptr) {
        forward_count++;
        total_computed_size += current->raw_size(); 
        if (current->occupied) { 
            allocated_chunks++;
        } else {
            free_chunks++;
        }
        last = current;
        current = current->next; 
    }
    current = last;
    while (current != nullptr) {
        backward_count++;
        current = current->prev; 
    }
    size_t expected_size = HEAP_SIZE * 8; 
    bool is_size_valid = (total_computed_size == expected_size);
    bool is_chain_valid = (forward_count == backward_count);
    double fragmentation_ratio = 0.0;
    if (allocated_chunks > 0) {
        fragmentation_ratio = static_cast<double>(free_chunks) / allocated_chunks;
    }
    std::cout << "=== Heap Health Check ===" << std::endl;
    std::cout << "Forward chunks counted : " << forward_count << std::endl;
    std::cout << "Backward chunks counted: " << backward_count << std::endl;
    std::cout << "Doubly-linked valid    : " << (is_chain_valid ? "PASS" : "FAIL") << std::endl;
    std::cout << "Calculated Total Size  : " << total_computed_size << " bytes" << std::endl;
    std::cout << "Expected Total Size    : " << expected_size << " bytes" << std::endl;
    std::cout << "Size Validation        : " << (is_size_valid ? "PASS" : "FAIL") << std::endl;
    std::cout << "Allocated chunks       : " << allocated_chunks << std::endl;
    std::cout << "Free chunks            : " << free_chunks << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    if (allocated_chunks == 0) {
        std::cout << "Free/Allocated Ratio   : N/A (No allocated chunks)" << std::endl;
    } else {
        std::cout << "Free/Allocated Ratio   : " << fragmentation_ratio << " to 1" << std::endl;
    }
    std::cout << "=========================\n";
}
int main() {
    void* init_ptr = heap::malloc(8);
    heap::free(init_ptr);
    std::cout << "start: " << heap::heap->get_pointer() << std::endl;
    std::cout << "heap size: " << HEAP_SIZE * 8 << std::endl;
    std::cout << "heap header size: " << sizeof(heap::heap_chunk_t) << std::endl;
    std::vector<void*> allocated_ptrs;
    std::mt19937 rng(1337);
    std::uniform_int_distribution<int> action_dist(0, 99); 
    std::uniform_int_distribution<size_t> size_dist(8, 4096);
    const int TOTAL_ITERATIONS = 1000;
    for (int i = 1; i <= TOTAL_ITERATIONS; ++i) {
        bool do_allocate = (action_dist(rng) < 60) || allocated_ptrs.empty();
        if (do_allocate) {
            size_t bytes_to_alloc = size_dist(rng);
            void* ptr = heap::malloc(bytes_to_alloc);
            if (ptr != nullptr) {
                allocated_ptrs.push_back(ptr);
            } else {
                std::cout << "OOM on iteration " << i << " for size " << bytes_to_alloc << "\n";
            }
        } else {
            std::uniform_int_distribution<size_t> index_dist(0, allocated_ptrs.size() - 1);
            size_t index_to_free = index_dist(rng);
            void* ptr_to_free = allocated_ptrs[index_to_free];
            heap::free(ptr_to_free);
            allocated_ptrs[index_to_free] = allocated_ptrs.back();
            allocated_ptrs.pop_back();
        }
        if (i % 100 == 0) {
            std::cout << "\n>>> Health Check at Iteration " << i << " <<<\n";
            check_heap_health();
        }
    }
    std::cout << "\nStress test loop completed." << std::endl;
    std::cout << "Remaining allocated pointers to clean up: " << allocated_ptrs.size() << "\n";
    for (void* ptr : allocated_ptrs) {
        heap::free(ptr);
    }
    allocated_ptrs.clear();
    std::cout << "\n>>> Final Health Check (Everything freed) <<<\n";
    check_heap_health();
    return 0;
}

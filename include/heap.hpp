#include <cstddef>
constexpr size_t MAGIC_CONSTANT = 0xf96c0e247d57fc89;
constexpr size_t HEAP_SIZE = 1<<20;
namespace heap {
    struct heap_chunk_t;
    extern heap_chunk_t* const heap;
    void* malloc(size_t bytes);
    void free(void* ptr);
    struct heap_chunk_t {
        size_t magic_constant=MAGIC_CONSTANT;
        heap_chunk_t *prev,*next;
        bool occupied;
        void split(size_t first);
        void occupy();
        void coalesce();
        heap_chunk_t(bool occupied=0,heap_chunk_t* prev=nullptr,heap_chunk_t* next=nullptr);
        void free();
        void* take(size_t bytes);
        void* get_raw_pointer();
        void* get_pointer();
        size_t raw_size();
        size_t size();
        heap_chunk_t(const heap_chunk_t&) = delete;
        // heap_chunk_t& operator=(const heap_chunk_t&) = delete;
        struct Iterator {
            heap_chunk_t* current;
            Iterator(heap_chunk_t* cur): current(cur) {}
            bool operator!=(const Iterator& other) const { 
                return current!=other.current; 
            }
            heap_chunk_t& operator*() const { 
                return *current; 
            }
            Iterator& operator++() {
                if (current) current=current->next;
                return *this;
            }
        };
        Iterator begin();
        Iterator end();
    };
}

#include <heap.hpp>
#include <cstdint>
namespace heap {
    constexpr size_t MIN_CHUNK_SIZE = (1<<5)+sizeof(heap_chunk_t);
    constexpr size_t CHUNK_SIZE = (1<<8)+sizeof(heap_chunk_t);

    uint64_t arr[HEAP_SIZE];
    heap_chunk_t* const heap=reinterpret_cast<heap_chunk_t*>(arr);
    static bool heap_init=0;
    static void init_heap() {
        if (!heap_init) {
            heap_init=true;
            *heap=heap_chunk_t();
        }
    }
    static void align(size_t &first) {
        size_t align=first&7;
        if (align) align=8-align;
        first+=align;
    }


    // api
    void* malloc(size_t bytes) {
        if (!heap_init) {
            init_heap();
        }
        for (auto& i:*heap) {
            void* ptr=i.take(bytes);
            if (ptr) return ptr;
        }
        return nullptr;
    }
    void free(void* ptr) {
        if (!heap_init) {
            init_heap();
        }
        if (ptr==nullptr) return;
        heap_chunk_t* pt=reinterpret_cast<heap_chunk_t*>(ptr);
        pt--;
        if (pt->magic_constant==MAGIC_CONSTANT) pt->free();
    }


    // heap_chunk
    //
    heap_chunk_t::heap_chunk_t(bool occupied,heap_chunk_t* prev,heap_chunk_t* next): occupied(occupied),prev(prev),next(next) {
        if (!heap_init) {
            init_heap();
        }
    }
    heap_chunk_t::Iterator heap_chunk_t::begin() {
        return this;
    }
    heap_chunk_t::Iterator heap_chunk_t::end() {
        return nullptr;
    }
    void heap_chunk_t::occupy() {
        occupied=true;
    }
    void heap_chunk_t::free() {
        occupied=false;
        coalesce();
    }
    void* heap_chunk_t::take(size_t bytes) {
        align(bytes);
        if (size()<bytes) return nullptr;
        if (occupied) return nullptr;
        split(bytes);
        if (size()==bytes) {
            occupy();
            return get_pointer();
        }
        return nullptr;
    }
    size_t heap_chunk_t::size() {
        if (next==nullptr) {
            return static_cast<size_t>(reinterpret_cast<char*>(&arr[HEAP_SIZE])-reinterpret_cast<char*>(this)-sizeof(heap_chunk_t));
        }
        return static_cast<size_t>(reinterpret_cast<char*>(next)-reinterpret_cast<char*>(this)-sizeof(heap_chunk_t));
    }
    size_t heap_chunk_t::raw_size() {
        if (next==nullptr) {
            return static_cast<size_t>(reinterpret_cast<char*>(&arr[HEAP_SIZE])-reinterpret_cast<char*>(this));
        }
        return static_cast<size_t>(reinterpret_cast<char*>(next)-reinterpret_cast<char*>(this));
    }
    void* heap_chunk_t::get_pointer() {
        return reinterpret_cast<void*>(this+1);
    }
    void* heap_chunk_t::get_raw_pointer() {
        return reinterpret_cast<void*>(this);
    }
    void heap_chunk_t::split(size_t first) {
        size_t s=size();
        align(first);
        size_t left=s-first;
        if (left<MIN_CHUNK_SIZE) {
            return;
        }
        heap_chunk_t* n=reinterpret_cast<heap_chunk_t*>(reinterpret_cast<char*>(this)+sizeof(heap_chunk_t)+first);
        *n=heap_chunk_t(0,this,next);
        if (next) next->prev=n;
        next=n;
    }
    void heap_chunk_t::coalesce() {
        if (prev&&!prev->occupied) {
            prev->next=next;
            prev->coalesce();
            return;
        } else while (next&&!next->occupied) {
            next=next->next;
        }
        if (next) next->prev=this;
    }
}

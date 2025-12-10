#pragma once
#pragma once

#ifndef nostd_align_allocator_H
#define nostd_align_allocator_H 
namespace mm {

    template < std::size_t sizeAllocate = 128, std::size_t Align=16>
    struct heap_allocator {
        const static std::size_t _max_node_size = sizeAllocate;
        const static  std::size_t _alignment_size = Align;
        constexpr std::size_t max_node_size() { return _max_node_size; }
        constexpr std::size_t max_alignement() { return _alignment_size; }
     //   heap_allocator() {}
        explicit heap_allocator( ) {}
        void* allocate(size_t nelements, size_t alignment = Align) {
           
            auto mem =  _aligned_malloc(nelements * sizeAllocate, alignment);
            if(mem){
                return mem;
            }


            throw std::bad_alloc();;
            return  nullptr ;
        }
        void deallocate(void *ptr ) {
            _aligned_free(ptr); 
        }
    };
} // namespace mem 


#endif
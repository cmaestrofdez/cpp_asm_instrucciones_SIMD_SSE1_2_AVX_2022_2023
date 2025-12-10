// Copyright (C) 2025 cmf
// 
// This file is part of cpp_asm_instrucciones_SIMD_SSE1_2_AVX_2022_2023.
// 
// cpp_asm_instrucciones_SIMD_SSE1_2_AVX_2022_2023 is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// cpp_asm_instrucciones_SIMD_SSE1_2_AVX_2022_2023 is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// 
// You should have received a copy of the GNU General Public License
// along with cpp_asm_instrucciones_SIMD_SSE1_2_AVX_2022_2023.  If not, see <https://www.gnu.org/licenses/>.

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
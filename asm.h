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
#ifndef ASM_H
#define ASM_H

#include <immintrin.h>
#include <random>
#include <numeric>
#include <algorithm>
#include <vector>
#include <math.h>
#include <fstream>
#include <iostream>
#include  <cstddef>
#include <vector>
#include <bitset>
#include <array>
#include <string>
#include <intrin.h>
#include <xmmintrin.h>
#include <variant>
#include <glm/mat4x4.hpp> // glm::mat4
#include <sstream>
#include <glm/gtc/matrix_access.hpp> // glm::mat4
#include <glm/gtc/matrix_transform.hpp> // translate, rotate, scale, perspective
#include <glm/gtc/type_ptr.hpp> // value_ptr
#include <chrono>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <execution>
#include <intrin.h>
//#include <list>
#include <unordered_set>
#include "asm_raster.h"
#include "nostd_align_allocator.h"
//
//using tile = typename std::tuple<int32_t, int32_t, int32_t, int32_t>;
//
using namespace mm;







class InstructionSet
{
    // forward declarations
    class InstructionSet_Internal;

public:
    // getters
    static std::string Vendor(void) { return CPU_Rep.vendor_; }
    static std::string Brand(void) { return CPU_Rep.brand_; }

    static bool SSE3(void) { return CPU_Rep.f_1_ECX_[0]; }
    static bool PCLMULQDQ(void) { return CPU_Rep.f_1_ECX_[1]; }
    static bool MONITOR(void) { return CPU_Rep.f_1_ECX_[3]; }
    static bool SSSE3(void) { return CPU_Rep.f_1_ECX_[9]; }
    static bool FMA(void) { return CPU_Rep.f_1_ECX_[12]; }
    static bool CMPXCHG16B(void) { return CPU_Rep.f_1_ECX_[13]; }
    static bool SSE41(void) { return CPU_Rep.f_1_ECX_[19]; }
    static bool SSE42(void) { return CPU_Rep.f_1_ECX_[20]; }
    static bool MOVBE(void) { return CPU_Rep.f_1_ECX_[22]; }
    static bool POPCNT(void) { return CPU_Rep.f_1_ECX_[23]; }
    static bool AES(void) { return CPU_Rep.f_1_ECX_[25]; }
    static bool XSAVE(void) { return CPU_Rep.f_1_ECX_[26]; }
    static bool OSXSAVE(void) { return CPU_Rep.f_1_ECX_[27]; }
    static bool AVX(void) { return CPU_Rep.f_1_ECX_[28]; }
    static bool F16C(void) { return CPU_Rep.f_1_ECX_[29]; }
    static bool RDRAND(void) { return CPU_Rep.f_1_ECX_[30]; }

    static bool MSR(void) { return CPU_Rep.f_1_EDX_[5]; }
    static bool CX8(void) { return CPU_Rep.f_1_EDX_[8]; }
    static bool SEP(void) { return CPU_Rep.f_1_EDX_[11]; }
    static bool CMOV(void) { return CPU_Rep.f_1_EDX_[15]; }
    static bool CLFSH(void) { return CPU_Rep.f_1_EDX_[19]; }
    static bool MMX(void) { return CPU_Rep.f_1_EDX_[23]; }
    static bool FXSR(void) { return CPU_Rep.f_1_EDX_[24]; }
    static bool SSE(void) { return CPU_Rep.f_1_EDX_[25]; }
    static bool SSE2(void) { return CPU_Rep.f_1_EDX_[26]; }

    static bool FSGSBASE(void) { return CPU_Rep.f_7_EBX_[0]; }
    static bool BMI1(void) { return CPU_Rep.f_7_EBX_[3]; }
    static bool HLE(void) { return CPU_Rep.isIntel_ && CPU_Rep.f_7_EBX_[4]; }
    static bool AVX2(void) { return CPU_Rep.f_7_EBX_[5]; }
    static bool BMI2(void) { return CPU_Rep.f_7_EBX_[8]; }
    static bool ERMS(void) { return CPU_Rep.f_7_EBX_[9]; }
    static bool INVPCID(void) { return CPU_Rep.f_7_EBX_[10]; }
    static bool RTM(void) { return CPU_Rep.isIntel_ && CPU_Rep.f_7_EBX_[11]; }
    static bool AVX512F(void) { return CPU_Rep.f_7_EBX_[16]; }
    static bool RDSEED(void) { return CPU_Rep.f_7_EBX_[18]; }
    static bool ADX(void) { return CPU_Rep.f_7_EBX_[19]; }
    static bool AVX512PF(void) { return CPU_Rep.f_7_EBX_[26]; }
    static bool AVX512ER(void) { return CPU_Rep.f_7_EBX_[27]; }
    static bool AVX512CD(void) { return CPU_Rep.f_7_EBX_[28]; }
    static bool SHA(void) { return CPU_Rep.f_7_EBX_[29]; }

    static bool PREFETCHWT1(void) { return CPU_Rep.f_7_ECX_[0]; }

    static bool LAHF(void) { return CPU_Rep.f_81_ECX_[0]; }
    static bool LZCNT(void) { return CPU_Rep.isIntel_ && CPU_Rep.f_81_ECX_[5]; }
    static bool ABM(void) { return CPU_Rep.isAMD_ && CPU_Rep.f_81_ECX_[5]; }
    static bool SSE4a(void) { return CPU_Rep.isAMD_ && CPU_Rep.f_81_ECX_[6]; }
    static bool XOP(void) { return CPU_Rep.isAMD_ && CPU_Rep.f_81_ECX_[11]; }
    static bool TBM(void) { return CPU_Rep.isAMD_ && CPU_Rep.f_81_ECX_[21]; }

    static bool SYSCALL(void) { return CPU_Rep.isIntel_ && CPU_Rep.f_81_EDX_[11]; }
    static bool MMXEXT(void) { return CPU_Rep.isAMD_ && CPU_Rep.f_81_EDX_[22]; }
    static bool RDTSCP(void) { return CPU_Rep.isIntel_ && CPU_Rep.f_81_EDX_[27]; }
    static bool _3DNOWEXT(void) { return CPU_Rep.isAMD_ && CPU_Rep.f_81_EDX_[30]; }
    static bool _3DNOW(void) { return CPU_Rep.isAMD_ && CPU_Rep.f_81_EDX_[31]; }

private:
    static const InstructionSet_Internal CPU_Rep;

    class InstructionSet_Internal
    {
    public:
        InstructionSet_Internal()
            : nIds_{ 0 },
            nExIds_{ 0 },
            isIntel_{ false },
            isAMD_{ false },
            f_1_ECX_{ 0 },
            f_1_EDX_{ 0 },
            f_7_EBX_{ 0 },
            f_7_ECX_{ 0 },
            f_81_ECX_{ 0 },
            f_81_EDX_{ 0 },
            data_{},
            extdata_{}
        {
            //int cpuInfo[4] = {-1};
            std::array<int, 4> cpui;

            // Calling __cpuid with 0x0 as the function_id argument
            // gets the number of the highest valid function ID.
            __cpuid(cpui.data(), 0);
            nIds_ = cpui[0];

            for (int i = 0; i <= nIds_; ++i)
            {
                __cpuidex(cpui.data(), i, 0);
                data_.push_back(cpui);
            }

            // Capture vendor string
            char vendor[0x20];
            memset(vendor, 0, sizeof(vendor));
            *reinterpret_cast<int*>(vendor) = data_[0][1];
            *reinterpret_cast<int*>(vendor + 4) = data_[0][3];
            *reinterpret_cast<int*>(vendor + 8) = data_[0][2];
            vendor_ = vendor;
            if (vendor_ == "GenuineIntel")
            {
                isIntel_ = true;
            }
            else if (vendor_ == "AuthenticAMD")
            {
                isAMD_ = true;
            }

            // load bitset with flags for function 0x00000001
            if (nIds_ >= 1)
            {
                f_1_ECX_ = data_[1][2];
                f_1_EDX_ = data_[1][3];
            }

            // load bitset with flags for function 0x00000007
            if (nIds_ >= 7)
            {
                f_7_EBX_ = data_[7][1];
                f_7_ECX_ = data_[7][2];
            }

            // Calling __cpuid with 0x80000000 as the function_id argument
            // gets the number of the highest valid extended ID.
            __cpuid(cpui.data(), 0x80000000);
            nExIds_ = cpui[0];

            char brand[0x40];
            memset(brand, 0, sizeof(brand));

            for (int i = 0x80000000; i <= nExIds_; ++i)
            {
                __cpuidex(cpui.data(), i, 0);
                extdata_.push_back(cpui);
            }

            // load bitset with flags for function 0x80000001
            if (nExIds_ >= 0x80000001)
            {
                f_81_ECX_ = extdata_[1][2];
                f_81_EDX_ = extdata_[1][3];
            }

            // Interpret CPU brand string if reported
            if (nExIds_ >= 0x80000004)
            {
                memcpy(brand, extdata_[2].data(), sizeof(cpui));
                memcpy(brand + 16, extdata_[3].data(), sizeof(cpui));
                memcpy(brand + 32, extdata_[4].data(), sizeof(cpui));
                brand_ = brand;
            }
        };

        int nIds_;
        int nExIds_;
        std::string vendor_;
        std::string brand_;
        bool isIntel_;
        bool isAMD_;
        std::bitset<32> f_1_ECX_;
        std::bitset<32> f_1_EDX_;
        std::bitset<32> f_7_EBX_;
        std::bitset<32> f_7_ECX_;
        std::bitset<32> f_81_ECX_;
        std::bitset<32> f_81_EDX_;
        std::vector<std::array<int, 4>> data_;
        std::vector<std::array<int, 4>> extdata_;
    };
};

// Initialize static member data
//const InstructionSet::InstructionSet_Internal InstructionSet::CPU_Rep;


extern "C" int jumpFunction( );
extern "C" int someFunction();
extern "C" int callme(int, int, int, int);
extern "C" int callmefloat(int, int, int, int);
class Cobj {
public:
    int rcx;  
    int rdx;;  
    int r9; 
    int r8; 
    Cobj() {
        rcx=  22  ;
        rdx = 22;


    }
};
extern "C" int callmeobj(Cobj v);
extern "C" float callmeobj_return_float();
extern "C" int callmeobjptr(Cobj* v);
extern "C" Cobj* callmeobjptr_return(Cobj * v);
extern "C" int  loopandbranches();
extern "C" int macro_subroutines();
extern "C" int macro_subroutines_1();
extern "C" int macro_subroutines_args(int, int, int,int);//  macro_subroutines_args(1,2,3,4);
extern "C" int macro_subroutines_args_arry(int* );
extern "C" int macro_subroutines_args_arry_1(int*, int array_size);
extern "C" int macro_subroutines_args_arry_2_args(int*, int* ,int*, int array_size);
extern "C" int macro_subroutines_args_arry_3_args(int*, int*, int*, int array_size);
extern "C" int macro_subroutines_args_compare_array(const int*, const int*, long long array_size);
extern "C" int macro_subroutines_args_reverse_array(int*, const int*, long long array_size);
extern "C" int modernx86_64_cha2_calc_array_sum(const int*, long long array_size);
extern "C" int  modernx86_64_cha2_calc_array_values(long long *,const int*, short array_size_y, short array_size);
extern "C" int  modernx86_64_cha2_calc_matrix_square(long long*, const int*, short nrows, short ncols);
extern "C" int  modernx86_64_cha2_count_chars(const char*cs, char selectChar);
extern "C" float  modernx86_64_cha5_convert_fahranheit_to_celsius_s(float deg);
extern "C" double modernx86_64_cha5_convert_fahranheit_to_celsius_d(double deg,double *d);
extern "C" double modernx86_64_cha5_convert_calculate_dist_d(double x1, double y1, int x,  double *res);
extern "C" double modernx86_64_cha5_convert_calculate_array(double *  x1 , double * res);
extern "C" int modernx86_64_cha5_stack(int , int, int, int , int*, int);
extern "C" int modernx86_64_cha5_stack_ptrs( float,    float*);
extern "C" int modernx86_64_cha6_packed(float*, const float*, int n);
extern "C" int modernx86_64_cha6_packed_transpose(float*, const float*, int n);
extern "C" int modernx86_64_cha6_packed_mult_mat4_mat4(const float*, const float*, float*res);
extern "C" int modernx86_64_cha7_add_sub(const uint16_t*, uint64_t*);
extern "C" int modernx86_64_cha7_min_max_img(const uint8_t* , uint32_t );
extern "C" int modernx86_64_cha7_calc_mean_img(const uint8_t*, uint32_t);
extern "C" int modernx86_64_cha7_calc_uint8_to_f32(const uint8_t*, float * );
extern "C" int modernx86_64_cha6_calc_min(const uint8_t*, float*, double*);
extern "C" int modernx86_64_cha7_convertu8tof32(const uint8_t*, float*, int );
extern "C" int modernx86_64_cha7_convertf32tou8(const  float*, uint8_t * ,int);
extern "C" int modernx86_64_cha7_histogram(const uint8_t* data, uint32_t *  histogram);
extern "C" int modernx86_64_cha9_02_calcsphere(const float* r, float * sa);
extern "C" int modernx86_64_cha9_04_coef(const double* xx, const double* yy,int);
extern "C" int modernx86_64_cha9_05_transpose(const double* xx, const double* yy, int);
extern "C" int modernx86_64_cha10_05_minmax(const uint8_t* xx, uint8_t* yy);
//extern "C" int ex_mat4x4_transpose(const float* matrix, float* matrixres);

extern "C" int ex_mat4x4_vec(const float* matrix, const float* v4, float* vres);

extern "C" int ex_mat4x4_vec_pd(const double* matrix, const double* v4, double* vres);
extern "C" int ex_mat4x4_transpose_pd(const double* matrix, double* matrixres);
extern "C" int  ex_mat4x4_mul_pd(const double* A,const double* B, double* C);
extern "C" int ex_mat4x4_inverse_pd_1(const double* matrix, double* matrixres);
extern "C" int ex_mat4x4_trace_pd(const double* matrix, double* r);
extern "C" float  g_max_f = std::numeric_limits<float>::min();
extern "C" float  g_min_f = std::numeric_limits<float>::max();



struct alignas(32)rgb {
    uint8_t d[3];
};
void
PrintVec3( glm::vec3 vec , std::string slogan = "" )
{
    fprintf(stderr, slogan.c_str());
    fprintf( stderr,  "  %7.2f %7.2f %7.2f\n", vec[0], vec[1], vec[2] );
}
void
PrintVec4( glm::vec4 vec ,   std::string slogan = "" )
{
    fprintf(stderr, slogan.c_str());
    fprintf( stderr, "  %7.2f %7.2f %7.2f %7.2f\n", vec[0], vec[1], vec[2], vec[3]  );
}

void
PrintMat4( glm::mat4 mat )
{
    for( int col = 0; col < 4; col++ )
    {
        // transpose the matrix here:
        fprintf( stderr, "  %7.2f %7.2f %7.2f %7.2f\n",
            mat[0][col], mat[1][col], mat[2][col], mat[3][col] );
    }
}












namespace test_simple {
    struct triangle {
        glm::vec4 v0;
        glm::vec4 v1;
        glm::vec4 v2;
        glm::vec4 c0{1.0,0,0,0};
        glm::vec4 c1{0.f,1.f,0,0};
        glm::vec4 c2{0,0.0,1.f,0};
        glm::vec4& operator[](uint32_t i){
            if (i == 0) { return v0; }
            else if(i == 1){ return v1; }
            else  { return v2; };
        }

        friend std::ostream& operator << (std::ostream& out, triangle  const& triangle);
    };
    std::ostream& operator << (std::ostream& out, triangle  const& triangle) {
        out << "v0" << " ";
        out << triangle.v0[0] << " ";
        out << triangle.v0[1] << " ";
        out << triangle.v0[2] << " ";
        out << triangle.v0[3] << " \n";
        out << "v1" << " ";
        out << triangle.v1[0] << " ";
        out << triangle.v1[1] << " ";
        out << triangle.v1[2] << " ";
        out << triangle.v1[3] << " \n";
        out << "v2" << " ";
        out << triangle.v2[0] << " ";
        out << triangle.v2[1] << " ";
        out << triangle.v2[2] << " ";
        out << triangle.v2[3] << " \n";
        return out;
    }

    void main();
     
}

#endif
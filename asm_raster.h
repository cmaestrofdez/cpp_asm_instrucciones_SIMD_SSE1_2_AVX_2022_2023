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

#ifndef asm_raster_H
#define asm_raster_H 
#include <tuple>

#include <immintrin.h>
#include <random>
#include <numeric>
#include <algorithm>
#include <vector>
#include <list>

#include <math.h>
#include <fstream>
//#include <iostream>
#include  <cstddef>
#include <vector>
#include <bitset>
#include <array>
#include <string>
#include <intrin.h>
#include <xmmintrin.h>
#include <variant>
#include <glm/mat4x4.hpp> // glm::mat4
//#include <sstream>
#include <glm/gtc/matrix_access.hpp> // glm::mat4
#include <glm/gtc/matrix_transform.hpp> // translate, rotate, scale, perspective
#include <glm/gtc/type_ptr.hpp> // value_ptr
#include <cstdint>
#include <execution>
#include <intrin.h> 
#include "nostd_align_allocator.h"
#include <iostream>
extern "C" int add_offset_triangle_ps(  float * ptrp0x ,  float * ptrp1x,  float * ptrp2x , const float *foffset , std::size_t lenoffet=1 );
//extern "C" int fun_edge_ps(float * ptrax,float * ptray, float * ptrbx, float * ptrby, float *p);
// NOTE: for use this method view the  call in main_test_simple4_asm()
extern "C" int fun_edge_ps(float * ret , const float*, const  float*, const  float*,const  float*,const  float*,const  float*  );
// NOTE: for use this method view the  call in main_test_simple4_asm()
extern "C" int fun_area_ps(float * ret , const float*, const  float*, const  float*,const  float*,const  float*,const  float*  );
//extern "C" int fun_edge_ps_1( int* out, const float , const float , const float ,const float );

extern "C" int fun_edge_128_ps(float * ret , const float*, const  float*, const  float*,const  float*,const  float*,const  float*  );
// NOTE: for use this method view the  call in main_test_simple4_asm()
extern "C" int fun_area_128_ps(float * ret , const float*, const  float*, const  float*,const  float*,const  float*,const  float*  );


extern "C" int fun_edge_256_ps(float * ret , const float*, const  float*, const  float*,const  float*,const  float*,const  float*  );
// NOTE: for use this method view the  call in main_test_simple4_asm()
extern "C" int fun_area_256_ps(float * ret , const float*, const  float*, const  float*,const  float*,const  float*,const  float*  );


//return booleans
extern "C" int  fun_edge_256_all_ps(float * ret , const float*  , const float*, const float*);
// retturn areas as weights
/*
    re turn values  : a 24 floats  . the weights from triangle edges
    retbool: pixel which is passed the test. for 0xfffffffff for every weight is positive, and 0x00000000 is negative. in this pixel the triangle has not passed the test
    triangle buffer aos .
    float [8] px
    float [8] py
*/
extern "C" int fun_edge_256_all_areas_ps(float * ret , float*retbool , const float* buffertriangles  , const float* posx, const float* posy);
// rcx : frame buffer store data . input 8 bytes*nchannels of memory. 
// rdx :nchannels : stride of buffer
// r8: area_w_all_255 : [0:256] en 32bits :0xffffffff,0x00000000
//  r9:pixels info 
template<class T , std::size_t N, std::size_t Align> 
struct alignas(Align) PxInfo {
    std::uint32_t w{};
    std::uint32_t h{};
    //alignas(Align)   T * pxcoords ;
};
using PxInfo_256_ps = PxInfo<float, 16, 32>;
 

extern "C" int  fb_store_256_all_ps(uint8_t * buffer_out ,  float *  area_w_all_255, const float* ,  const PxInfo_256_ps&   );



constexpr double Pi = 3.141592653589793238462643383279502884L;
constexpr double TwoPi = 2.0*3.141592653589793238462643383279502884L;














namespace test_simple2 {
    using tile = typename std::tuple<int32_t, int32_t, int32_t, int32_t>;
//#pragma pack(1)
    struct bound2f{
        glm::vec2 pmin = {std::numeric_limits<uint32_t>::max(), std::numeric_limits<uint32_t>::max()};
        glm::vec2 pmax = {std::numeric_limits<uint32_t>::min(), std::numeric_limits<uint32_t>::min()};
        void max3(const glm::vec4& p0,const glm::vec4& p1,const glm::vec4& p2) {
            pmax = {std::max(std::max(p0.x, p1.x), p2.x),std::max(std::max(p0.y, p1.y), p2.y)};
        }
        void min3(const glm::vec4& p0,const glm::vec4& p1,const glm::vec4& p2) {
            pmin = {std::min(std::min(p0.x, p1.x), p2.x),std::min(std::min(p0.y, p1.y), p2.y)};
        }

        void max(const glm::vec4 &p){

            pmax.x = std::max(std::ceil(p.x), pmax.x);
            pmax.y = std::max(std::ceil(p.y), pmax.y);
        }
        void min(const glm::vec4 &p){
            pmin.x = std::min(std::floor(p.x), pmin.x);
            pmin.y = std::min(std::floor(p.y), pmin.y);
        }
        inline int area()const{
            return (pmax.x - pmin.x)* (pmax.y - pmin.y);
        }
        inline
            bool isInInterval(float amin, float bmax, float p){
            return  p >= amin && bmax >= p;
        }

       
        bool isInsideOfTile(const tile& t) {

            int32_t tileminx = std::get<0>(t); 
            int32_t tileminy = std::get<1>(t);
            int32_t tilemaxx = std::get<2>(t); 
            int32_t tilemaxy = std::get<3>(t); 
            // --pminx--------------
            bool bx0 = isInInterval(pmin.x, pmax.x, tileminx); 
            bool bx1 =isInInterval(pmin.x, pmax.x, tilemaxx);
            bool by0 =isInInterval(pmin.y, pmax.y, tileminy);
            bool by1=isInInterval(pmin.y, pmax.y, tilemaxy);

            bool bxa = isInInterval(tileminx, tilemaxx , pmin.x);
            bool bxb = isInInterval(tileminx, tilemaxx , pmax.x);
            bool bya = isInInterval(tileminy, tilemaxy , pmin.y);
            bool byb = isInInterval(tileminy, tilemaxy , pmax.y);
            bool somept = (bxa && bya) || (bxb && byb);
            return   somept ||  (bx0 || bx1 )&&(by0 || by1 );//&& c&& c1;

        }
        friend std::ostream& operator << (std::ostream& out, bound2f  const& b);
    };
//#pragma pack(pop)
   /* std::ostream& operator << (std::ostream& out, bound2f  const& b) {
        out << "pmin" << " ";
        out << b.pmin[0] << " ";
        out << b.pmin[1] << " ";
        out << b.pmin[2] << " ";
        out << "pmax" << " ";
        out << b.pmax[0] << " ";
        out << b.pmax[1] << " ";
        out << b.pmax[2] << " ";
        return out;
    }*/

    class triangle {
    public: 
        using attr = std::variant<float, std::tuple<float, float>, std::tuple<float, float, float>>;

        glm::vec4 v0;
        glm::vec4 v1;
        glm::vec4 v2;
        bound2f bound;
        glm::vec4 c0{1.0,0,0,0};
        glm::vec4 c1{0.f,1.f,0,0};
        glm::vec4 c2{0,0.0,1.f,0};
        std::vector<attr> attrs{ std::make_tuple(1.0,0 ),std::make_tuple(0.f,1.f), std::make_tuple(0,0.0 ) };
        glm::vec4& operator[](uint32_t i){
            if (i == 0) { return v0; }
            else if(i == 1){ return v1; }
            else  { return v2; };
        }
        glm::vec4 get_attr(uint32_t i){
            if (i == 0) { return c0; }
            else if(i == 1){ return c1; }
            else  { return c2; };
        }
        const bound2f& get_bounds() {
         
            bound.max3(v0, v1, v2);
            bound.min3(v0, v1, v2);
            return bound;

        }
        friend std::ostream& operator << (std::ostream& out, triangle  const& triangle);
        float * to_lineal() {
            float * d = new float[16]{ v0[0], v1[0],  v2[0],    v0[1], v1[1],  v2[1],   v0[2], v1[2],  v2[2],  v0[3], v1[3],  v2[3], };
            return d;
        }

    };


   /* std::ostream& operator << (std::ostream& out, triangle  const& triangle) {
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
    }*/



    template<typename T>
    inline
        T clamp(const T &x , const T& low, const T &hight) {
        return    x < low ? low : x > hight ? hight : x;
    }



    template<class T>
    inline
        void clamp3(std::pair<uint32_t, uint32_t> d,  T  * t ){
        const uint32_t w = std::get<0>(d);
        const uint32_t h = std::get<1>(d);
        t->v0.x =  test_simple2::clamp(t->v0.x, 0.0f, float(w));
        t-> v1.x = test_simple2::clamp(t->v1.x, 0.0f, float(w));
        t->v2.x = test_simple2::clamp(t->v2.x, 0.0f, float(w));
        t->v0.y = test_simple2::clamp(t->v0.y, 0.0f, float(h));
        t->v1.y = test_simple2::clamp(t->v1.y, 0.0f, float(h));
        t->v2.y =  test_simple2::clamp(t->v2.y, 0.0f, float(h)); 
    }

    namespace tiles {

        //xmin ymin     xmax     ymax

        auto min3 = [](float x, float y, float z) {
            std::min(std::min(x, y), z);
        };
        auto max_between_min_xyz = [](float p0, float p1, float p2, float t) {
            return std::max(std::min(std::min(p0, p1), p2), t);
        };
        auto min_between_max_xyz = [](float x, float y, float z, float t) {
            return std::min(std::max(std::max(x, y), z), t);
        };
        inline 
        std::tuple<int32_t, int32_t, int32_t, int32_t> fitting_triangle(test_simple2::triangle triangle,tile tile) {
            int32_t tileminx = std::get<0>(tile); 
            int32_t tileminy = std::get<1>(tile);
            int32_t tilemaxx = std::get<2>(tile); 
            int32_t tilemaxy = std::get<3>(tile);
            int32_t pminx = max_between_min_xyz(triangle.v0.x, triangle.v1.x, triangle.v2.x, tileminx);
            int32_t pminy = max_between_min_xyz(triangle.v0.y, triangle.v1.y, triangle.v2.y, tileminy);
            int32_t pmaxx = min_between_max_xyz(triangle.v0.x, triangle.v1.x, triangle.v2.x, tilemaxx);
            int32_t pmaxy = min_between_max_xyz(triangle.v0.y, triangle.v1.y, triangle.v2.y, tilemaxy);
            return std::make_tuple(pminx,pminy,pmaxx,pmaxy);

        };
        inline
        void TEST_fitting_triangle() {

            tile t00 = std::make_tuple(4,4,16,16);
            test_simple2::triangle triangle = { {0,0,0,0},{100,0,0,0}, {0,110,0,0} };
            tile t = fitting_triangle(triangle, t00);


            assert(std::get<0>(t)==4);
            assert(std::get<1>(t)==4);
            assert(std::get<2>(t)==16);
            assert(std::get<3>(t)==16);
            test_simple2::triangle triangle1 = { {5,0,0,0},{7,0,0,0}, {5,10,0,0} };
            tile t1 = fitting_triangle(triangle1, t00);
            assert(std::get<0>(t1)==5);
            assert(std::get<1>(t1)==4);
            assert(std::get<2>(t1)==7);
            assert(std::get<3>(t1)==10); /**/
        }
        namespace detail {
            static inline uint32_t smallestPowerOfTwo32(uint32_t v){ 

                v--;
                v |= v >> 1;
                v |= v >> 2;
                v |= v >> 4;
                v |= v >> 8;
                v |= v >> 16;
                v++;
                return v;

            }
            static inline uint64_t smallestPowerOfTwo64(uint64_t x){ return 1 << (64 - __lzcnt(x - 1));}
            template<class ItTups>
            void tiles_generate( ItTups begin , uint32_t w, uint32_t h , uint32_t ngridx, uint32_t ngridy){
                uint32_t x = 0;
                uint32_t y = 0;
                uint32_t xsize = w / ngridx;
                uint32_t ysize = h / ngridy;
                for (int iy = 0; iy < ngridy; iy ++) {
                    for (int ix = 0; ix < ngridx; ix++) {
                        int xx =  ix* xsize;
                        int yy =   iy* ysize;
                        int xxw =  ix* xsize + xsize;
                        int yyh = iy* ysize + ysize;
                        *begin++=std::make_tuple(xx, yy, xxw, yyh);
                    }
                }

            }
        }

        template<class T>
        struct  BinInfo {
            /*  using citerator_triangle_list_type = typename std::list<std::unique_ptr<test_simple2::triangle>>::const_iterator;
            std::list<std::unique_ptr<test_simple2::triangle>> l{};*/
            /*   using citerator_triangle_umap_type = typename std::unordered_set<std::unique_ptr<test_simple2::triangle>>::const_iterator;*/
            //  std::unordered_set<std::unique_ptr<test_simple2::triangle>> l ;
            using citerator_triangle_list_type = typename std::list<  T  >::const_iterator;
            std::list< T > l{}; 
            int cnt{  0 };
            tile refinetile;
            BinInfo(){}
            BinInfo(const BinInfo&) = default;
        };
        template<class T>
        inline 
        bool overlaps_strict(const T &t, const tile  &til) {
            /*(b1.pMax.x >= b2.pMin.x) && (b1.pMin.x <= b2.pMax.x);
            (b1.pMax.y >= b2.pMin.y) && (b1.pMin.y <= b2.pMax.y);*/
            int32_t tileminx = std::get<0>(til); 
            int32_t tileminy = std::get<1>(til);
            int32_t tilemaxx = std::get<2>(til); 
            int32_t tilemaxy = std::get<3>(til);
            bool x = (t.bound.pmax.x >= tileminx) && (t.bound.pmin.x <= tilemaxx);
            bool y = (t.bound.pmax.y >= tileminy) && (t.bound.pmin.y <= tilemaxy);
            return x && y;
        };
        template<class T>
        inline 
        bool overlaps_nostrict  (const T &t,const tile  &til) {
            /*(b1.pMax.x >= b2.pMin.x) && (b1.pMin.x <= b2.pMax.x);
            (b1.pMax.y >= b2.pMin.y) && (b1.pMin.y <= b2.pMax.y);*/
            int32_t tileminx = std::get<0>(til); 
            int32_t tileminy = std::get<1>(til);
            int32_t tilemaxx = std::get<2>(til); 
            int32_t tilemaxy = std::get<3>(til);
            bool x = (t.bound.pmax.x >= tileminx) && (t.bound.pmin.x <= tilemaxx);
            bool y = (t.bound.pmax.y >= tileminy) && (t.bound.pmin.y <= tilemaxy);
            return x ||  y;
        };
        inline
        void TEST_overlap() {

            test_simple2::triangle tria= { {0,0,0,0},{512  ,0,0,0}, {0, 512  ,0,0} };
            bound2f box =  tria.get_bounds();

            assert(test_simple2::tiles::overlaps_strict(tria, std::make_tuple(1110, 1110, 11110, 11110))==false);
            assert(test_simple2::tiles::overlaps_strict(tria, std::make_tuple(110, 110, 11110, 11110))==true);
            assert(test_simple2::tiles::overlaps_strict(tria, std::make_tuple(512, 512, 11110, 11110))==true);
            assert(test_simple2::tiles::overlaps_strict(tria, std::make_tuple(513, 513, 11110, 11110))==false);
            assert(test_simple2::tiles::overlaps_strict(tria, std::make_tuple(0, 0, 1, 1))==true);
            assert(test_simple2::tiles::overlaps_strict(tria, std::make_tuple(110, 110, 111, 111))==true);
            assert(test_simple2::tiles::overlaps_strict(tria, std::make_tuple(1110, 1110, 1111, 1111))==false);
        }

        inline
        std::vector< BinInfo<test_simple2::triangle>>
            main_generate(const std::vector< test_simple2::triangle>& vtriangles, uint32_t w = 256*2 ,uint32_t  h = 256*2,uint32_t ngridx= 2,uint32_t ngridy = 2){
            uint32_t wfinal = detail::smallestPowerOfTwo32(w);
            uint32_t  hfinal = detail::smallestPowerOfTwo32(h);
            uint32_t xsize = wfinal / ngridx;
            uint32_t ysize = hfinal / ngridy;

            using ItTup = typename std::vector<std::tuple<uint32_t, uint32_t,uint32_t, uint32_t>>::iterator;
            std::vector<std::tuple<uint32_t, uint32_t,uint32_t, uint32_t>> itTuples( ngridx*ngridy);
            detail:: tiles_generate(itTuples.begin(),wfinal,hfinal, ngridx, ngridy);

            std::vector< BinInfo<test_simple2::triangle>> binGrid(ngridx* ngridx, BinInfo<test_simple2::triangle>{});




            for (size_t i = 0; i < vtriangles.size(); i++) {
                test_simple2::triangle tria = vtriangles[i];
                /* std::unordered_set<std::unique_ptr<test_simple2::triangle>> listuniq;
                auto ptr =  std::make_unique<test_simple2::triangle>(tria);
                listuniq.insert(std::move(ptr));*/
                //test_simple2::clamp3({ w, h }, &tria);
                tria.get_bounds();


                std::for_each(std::execution::par,itTuples.begin(), itTuples.end(), [&](const auto &tup) {
                    const bool binside =   test_simple2::tiles::overlaps_strict(tria, tup);
                    



                    if (binside) {
                        uint32_t xx =  std::get<0>(tup) / xsize;
                        uint32_t yy =  std::get<1>(tup) / ysize;

                        uint32_t idx = yy * ngridx + xx ;
                        tile newtile = fitting_triangle(tria, tup);
                        //auto ptr =  std::make_unique<test_simple2::triangle>(tria);

                        binGrid[idx].cnt++;
                        binGrid[idx].l.emplace_front(tria);
                        binGrid[idx].refinetile = tup; /*     */
                    }

                    });
            }

            binGrid.erase( std::remove_if(binGrid.begin(), binGrid.end(),[&](auto &bininfo) ->bool{
                return bininfo.cnt == 0;
                }), binGrid.end());
            /* std::sort(binGrid.begin(), binGrid.end(), [](const BinInfo& bin0, const BinInfo& bin1) {
            return   bin0.l.size() > bin1.l.size();
            });*/
            return binGrid;
        }

    }












    inline
    void perspective( float & r,float &l, float &t, float &b , float angleRadfov=90.0, float aspect =1.0 , float n=0.1, float f=10.0 ){
        float scale = std::tan(Pi / 180.0 * 0.5 * angleRadfov)* n;
        r = scale * aspect;
        l = -r;
        t = scale;
        b = -t;
    } 
    inline
    glm::mat4& fustrum(float  r,float  l, float  t, float  b, float n , float f ){
        float a00 = (  2.0 * n )/ (r - l);
        float a02 =  (  r +  l )/ (r - l);
        float a10 = (  2.0 * n )/ (t - b);
        float a12 =  (t + b)    / (t - b);
        float A =  -(f + n)     / (f - n);
        float B= -2.0*(f * n)   / (f - n);
        glm::mat4 rmat(glm::vec4(a00, 0, 0, 0), glm::vec4(0, a10, 0,0), glm::vec4(a02,a12,A,-1.0), glm::vec4(0,0,B,0));
        //  PrintMat4(rmat);
        return rmat;
    }
    /*   { return (c[0] - a[0]) * (b[1] - a[1]) - (c[1] - a[1]) * (b[0] - a[0]); }*/
    auto funEdge=[](const glm::vec4 &a, const  glm::vec4 &b, const glm::vec4 &p) {
        //    return  (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
        return (p.x - a.x) * (b.y - a.y) - (p.y - a.y) * (b.x - a.x);

    };
 /*   auto edgeSetupFun(const float & a, const float & b )  {
        return   a - b;
    };*/
    auto raster_bounds=[&]( triangle&raster_triagle, unsigned char * buffer,int w, int h,const   uint32_t ch = 3) {

        if (raster_triagle.bound.area() <= 0.0) return;
        float area = funEdge(raster_triagle[0], raster_triagle[1],raster_triagle[2]);
        if (area <= 0.0) return;
        for (int iy = raster_triagle.bound.pmin.y; iy < raster_triagle.bound.pmax.y; iy++) {
            for (int ix = raster_triagle.bound.pmin.x; ix < raster_triagle.bound.pmax.x; ix++) {
                glm::vec4 p{ix + 0.5f , iy +0.5,0,0};

                float w0 = funEdge(raster_triagle[1], raster_triagle[2], p);
                float w1 = funEdge(raster_triagle[2], raster_triagle[0], p);
                float w2 =  funEdge(raster_triagle[0], raster_triagle[1], p);

                if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                    w0 /= area;
                    w1 /= area;
                    w2 /= area;
                    //perspective
                    float z =  1.0 / (raster_triagle[0][2] * w0 + raster_triagle[1][2] * w1 + raster_triagle[2][2] * w2);

                    //z = std::abs(z);
                    std::uint8_t r = (w0 *    raster_triagle.c0[0] + w1 *   raster_triagle.c1[0] + w2 *    raster_triagle.c2[0])  * 255.0;
                    std::uint8_t g = (w1 *    raster_triagle.c0[1] + w1 *    raster_triagle.c1[1] + w2 *    raster_triagle.c2[1])  * 255.0;
                    std::uint8_t b = (w2 *    raster_triagle.c0[2] + w1 *    raster_triagle.c1[2] + w2 *    raster_triagle.c2[2])  * 255.0;
                    buffer[uint32_t ( iy ) * w * ch + ix * ch] =  r*z ;
                    buffer[uint32_t(  iy  ) * w * ch + ix * ch + 1] =  g*z ;
                    buffer[uint32_t(  iy  ) * w * ch + ix * ch + 2] =  b*z;

                }
            } 

        }
    };
    auto raster_bounds_with_tiles = [&]( std::vector<tiles::BinInfo<test_simple2::triangle>> &binInfo, unsigned char* buffer, int w, int h, const   uint32_t ch = 3) {

        //for (size_t i = 0; i < binInfo.size(); i++)
        for (size_t i = 0; i < binInfo.size(); i++)
        {
            tiles::BinInfo<test_simple2::triangle> &bin = binInfo[i];
            if (bin.cnt == 0) { continue; }
            int32_t tileminx = std::get<0>(bin.refinetile); 
            int32_t tileminy = std::get<1>(bin .refinetile);
            int32_t tilemaxx = std::get<2>(bin .refinetile); 
            int32_t tilemaxy = std::get<3>(bin .refinetile); 
            using IterType = tiles::BinInfo<test_simple2::triangle>::citerator_triangle_list_type;
            IterType citer = binInfo[i].l.cbegin();

            for (IterType it = citer; it != binInfo[i].l.cend(); it++ ) {
                test_simple2::triangle raster_triagle =  (*it);
                for (size_t iy = tileminy; iy < tilemaxy; iy++)
                {
                    for (size_t ix = tileminx; ix < tilemaxx; ix++)
                    {
                        glm::vec4 p{ ix + 0.5f , iy + 0.5,0,0 };
                        float w0 = funEdge(raster_triagle[0], raster_triagle[2], p);
                        float w1 = funEdge(raster_triagle[2], raster_triagle[1], p);
                        float w2 = funEdge(raster_triagle[1], raster_triagle[0], p);
                        if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                            *(buffer + (h - iy - 1) * w * ch + ix * ch) = *(new unsigned char[3]{ 255,244,1 });

                            //  unsigned char * p  =  buffer[(h - iy - 1) * w * ch + ix * ch];
                            /* buffer[   (h-iy-1)   * w * ch + ix * ch + 1] = 255;
                            buffer[  ( h-iy -1)    * w * ch + ix * ch + 2] =  255; */
                        }

                    }

                } 
            }

        }
    };

    auto  raster_without_bounds = [&](triangle& raster_triagle, unsigned char* buffer,int w, int h,const   uint32_t ch = 3) {
        float area = funEdge(raster_triagle[0], raster_triagle[1], raster_triagle[2]);
        if (area <= 0.0) return;
        for (int iy = 0; iy <= h; iy++) {
            for (int ix = 0; ix <= w; ix++) {
                glm::vec4 p{ ix + 0.5f , iy + 0.5,0,0 };

                float w0 = funEdge(raster_triagle[1], raster_triagle[2], p);
                float w1 = funEdge(raster_triagle[2], raster_triagle[0], p);
                float w2 = funEdge(raster_triagle[0], raster_triagle[1], p);
                if (ix== 0 && iy ==255){
                    int jj = 0;
                }
                if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                    w0 /= area;
                    w1 /= area;
                    w2 /= area;
                    //perspective
                    float z = 1.0 / (raster_triagle[0].z * w0 + raster_triagle[1].z * w1 + raster_triagle[2].z * w2);

                    //      std::cout<< "x: " <<ix<<"y: "<< iy <<" z:"<< z << std::endl;
                    std::uint8_t r = (w0 * raster_triagle.c0[0] + w1 * raster_triagle.c1[0] + w2 * raster_triagle.c2[0]) * 255.0;
                    std::uint8_t g = (w1 * raster_triagle.c0[1] + w1 * raster_triagle.c1[1] + w2 * raster_triagle.c2[1]) * 255.0;
                    std::uint8_t b = (w2 * raster_triagle.c0[2] + w1 * raster_triagle.c1[2] + w2 * raster_triagle.c2[2]) * 255.0;
                    buffer[uint32_t ( iy ) * w * ch + ix * ch] =  r*z ;
                    buffer[uint32_t(  iy  ) * w * ch + ix * ch + 1] =  g*z ;
                    buffer[uint32_t(  iy  ) * w * ch + ix * ch + 2] =  b*z;

                }
            }
        }

    };

    auto  raster_without_bounds_with_zbuffer= [&](triangle& raster_triagle, unsigned char* buffer  ,float* zbuffer,int w, int h,const   uint32_t ch = 3) {
        float area = funEdge(raster_triagle[0], raster_triagle[1], raster_triagle[2]);
        if (area <= 0.0) return;
        for (int iy = 0; iy <= h; iy++) {
            for (int ix = 0; ix <= w; ix++) {
                glm::vec4 p{ ix + 0.5f , iy + 0.5,0,0 };

                float w0 = funEdge(raster_triagle[1], raster_triagle[2], p);
                float w1 = funEdge(raster_triagle[2], raster_triagle[0], p);
                float w2 = funEdge(raster_triagle[0], raster_triagle[1], p);
                if (ix== 0 && iy ==255){
                    int jj = 0;
                }
                if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                    w0 /= area;
                    w1 /= area;
                    w2 /= area;
                    //perspective
                    float prez =(raster_triagle[0].z* w0 + raster_triagle[1].z * w1 + raster_triagle[2].z * w2);
                    float z = 1.0 / (raster_triagle[0].z * w0 + raster_triagle[1].z * w1 + raster_triagle[2].z * w2);
                    float zb = zbuffer[iy * w + ix];
                    if(z<zbuffer[iy * w + ix ]){
                        zbuffer[iy * w + ix] = z;
                        std::uint8_t r = (w0 * raster_triagle.c0[0] + w1 * raster_triagle.c1[0] + w2 * raster_triagle.c2[0]) * 255.0;
                        std::uint8_t g = (w1 * raster_triagle.c0[1] + w1 * raster_triagle.c1[1] + w2 * raster_triagle.c2[1]) * 255.0;
                        std::uint8_t b = (w2 * raster_triagle.c0[2] + w1 * raster_triagle.c1[2] + w2 * raster_triagle.c2[2]) * 255.0;
                        buffer[uint32_t(iy ) * w * ch + ix * ch] =  r*z;
                        buffer[uint32_t(  iy  ) * w * ch + ix * ch + 1] =  g*z ;
                        buffer[uint32_t(  iy  ) * w * ch + ix * ch + 2] =  b*z;
                    }
                    //      std::cout<< "x: " <<ix<<"y: "<< iy <<" z:"<< z << std::endl;


                }
            }
        }

    };
    auto  raster_with_bounds_with_zbuffer = [&](triangle& raster_triagle, unsigned char* buffer, float* zbuffer, int w, int h, const   uint32_t ch = 3) {
        if (raster_triagle.bound.area() <= 0.0) return;
        float area = funEdge(raster_triagle[0], raster_triagle[1],raster_triagle[2]);
        if (area <= 0.0) return;

        for (int iy = raster_triagle.bound.pmin.y; iy <= raster_triagle.bound.pmax.y; iy++) {
            for (int ix = raster_triagle.bound.pmin.x; ix <= raster_triagle.bound.pmax.x; ix++) {
                glm::vec4 p{ix + 0.5f , iy +0.5,0,0};

                float w0 = funEdge(raster_triagle[1], raster_triagle[2], p);
                float w1 = funEdge(raster_triagle[2], raster_triagle[0], p);
                float w2 =  funEdge(raster_triagle[0], raster_triagle[1], p);

                if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                    w0 /= area;
                    w1 /= area;
                    w2 /= area;
                    //perspective
                    float prez =(raster_triagle[0].z* w0 + raster_triagle[1].z * w1 + raster_triagle[2].z * w2);
                    float z = 1.0 / (raster_triagle[0].z * w0 + raster_triagle[1].z * w1 + raster_triagle[2].z * w2);
                    float zb = zbuffer[iy * w + ix];
                    if(z<zbuffer[iy * w + ix ]){
                        zbuffer[iy * w + ix] = z;
                        //if (std::holds_alternative<std::tuple<float, float>>((raster_triagle.attrs[0]))) {
                        //    using UV = std::tuple<float, float>;
                        //     auto  interpolate = [&](triangle raster_triagle )->std::tuple<float, float>{
                        //        UV uv0 =   std::get<std::tuple<float,   float>>(raster_triagle.attrs[0]);
                        //        UV uv1 =   std::get<std::tuple<float,   float>>(raster_triagle.attrs[1]);
                        //        UV uv2 =   std::get<std::tuple<float,   float>>(raster_triagle.attrs[2]);
                        //         float u0 =  std::get<0>(uv0);
                        //         float u1 =  std::get<0>(uv1);
                        //         float u2 =  std::get<0>(uv2);
                        //         float v0 =  std::get<1>(uv0);
                        //         float v1 =  std::get<1>(uv1);
                        //         float v2 =  std::get<1>(uv2);
                        //         return std::make_tuple (w0*  u0 + w1 * u1 + w2 * u1, w0*  v0 + w1 * v1 + w2 * v1   );
                        //        //  float v =  std::get<1>(uv);
                        //    };
                        //   UV uv0 =   std::get<std::tuple<float,   float>>(raster_triagle.attrs[0]);
                        //    UV uv1 =   std::get<std::tuple<float,   float>>(raster_triagle.attrs[1]);
                        //    UV uv2 =   std::get<std::tuple<float,   float>>(raster_triagle.attrs[2]);
                        //  
                        //    
                        //}

                        std::uint8_t r = (w0 * raster_triagle.c0[0] + w1 * raster_triagle.c1[0] + w2 * raster_triagle.c2[0]) * 255.0;
                        std::uint8_t g = (w1 * raster_triagle.c0[1] + w1 * raster_triagle.c1[1] + w2 * raster_triagle.c2[1]) * 255.0;
                        std::uint8_t b = (w2 * raster_triagle.c0[2] + w1 * raster_triagle.c1[2] + w2 * raster_triagle.c2[2]) * 255.0;
                        buffer[uint32_t(iy ) * w * ch + ix * ch] =  r*z;
                        buffer[uint32_t(  iy  ) * w * ch + ix * ch + 1] =  g*z ;
                        buffer[uint32_t(  iy  ) * w * ch + ix * ch + 2] =  b*z;
                    }

                }
            } 

        }
    };
    auto  raster_with_bounds_with_zbuffer_antialiasing = [&](triangle& raster_triagle, unsigned char* buffer, float* zbuffer, int w, int h,    uint32_t ch , float* pattern, size_t sizepattern) {
        if (raster_triagle.bound.area() <= 0.0) return;
        float area = funEdge(raster_triagle[0], raster_triagle[1], raster_triagle[2]);
        if (area <= 0.0) return;
        for (int iy = raster_triagle.bound.pmin.y; iy <= raster_triagle.bound.pmax.y; iy++) {
            for (int ix = raster_triagle.bound.pmin.x; ix <= raster_triagle.bound.pmax.x; ix++) {
                for (uint32_t ip = 0; ip < sizepattern; ip++) {
                    float dpx = pattern[ip * 2];
                    float dpy = pattern[ip * 2+1];
                    glm::vec4 p{ix + dpx , iy+dpy,0,0};

                    float w0 = funEdge(raster_triagle[1], raster_triagle[2], p);
                    float w1 = funEdge(raster_triagle[2], raster_triagle[0], p);
                    float w2 =  funEdge(raster_triagle[0], raster_triagle[1], p);
                    float  r = 0; float g = 0; float  b = 0;
                    uint16_t pixelhits = 0;
                    if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                        pixelhits++;
                        w0 /= area;
                        w1 /= area;
                        w2 /= area;
                        //perspective
                        float prez =(raster_triagle[0].z* w0 + raster_triagle[1].z * w1 + raster_triagle[2].z * w2);
                        float z = 1.0 / (raster_triagle[0].z * w0 + raster_triagle[1].z * w1 + raster_triagle[2].z * w2);
                        // puedo hacerlo en uint16 no hay overload es 255*4 = 255<<2

                        r += (w0 * raster_triagle.c0[0] + w1 * raster_triagle.c1[0] + w2 * raster_triagle.c2[0]) * 255.0*z;
                        g += (w1 * raster_triagle.c0[1] + w1 * raster_triagle.c1[1] + w2 * raster_triagle.c2[1]) * 255.0*z;
                        b += (w2 * raster_triagle.c0[2] + w1 * raster_triagle.c1[2] + w2 * raster_triagle.c2[2]) * 255.0*z;

                    }
                    r /= float(pixelhits);
                    g /= float(pixelhits);
                    b /= float(pixelhits);
                    buffer[uint32_t(iy ) * w * ch + ix * ch] =  r;
                    buffer[uint32_t(  iy  ) * w * ch + ix * ch + 1] =  g ;
                    buffer[uint32_t(  iy  ) * w * ch + ix * ch + 2] =  b ;
                }
            }
        }


    };
    template <typename Tfrom=double, typename T1to=uint32_t, size_t dp=16>
    struct fp {
    public:
        /*T t{ 0 };
        constexpr fp() = default;
        constexpr fp(T1to to) {
        T(d * double(to << dp) + (d >= 0.0 ? 0.5 : -0.5);
        }*/
        /*
        constexpr static T1to to_fp(Tfrom d){
        return T1to(d * double(1 << dp) + (d >= 0.0 ? 0.5 : -0.5));
        }

        constexpr static Tfrom from_fp(T1to d){
        return  double(d) / (1 << dp);
        }
        constexpr static T1to mult(T1to a, T1to b) {
        return (uint64_t(a) * uint64_t(b)) >> dp;
        }
        constexpr static T1to div(T1to a, T1to b){
        return (uint64_t(a) << dp )/ uint64_t(b) ;
        }


        */

        static T1to to_fp(Tfrom d){
            return T1to(d * double(1 << dp) + (d >= 0.0 ? 0.5 : -0.5));
        }

        static Tfrom from_fp(T1to d){
            return  double(d) / (1 << dp);
        }
        static T1to mult(T1to a, T1to b) {
            return (int64_t(a) * int64_t(b)) >> dp;
        }
        static T1to div(T1to a, T1to b){
            return (int64_t(a) << dp )/ int64_t(b) ;
        }

        // static const  T1to one = fp<Tfrom, T1to>::to_fp(1.0);

    };


    struct  vec_int64{
        int64_t x;
        int64_t y;
        int64_t z;
        int64_t w;
        int64_t   operator[](uint32_t i){
            if (i == 0) { return x; }
            else if(i == 1){ return y; }
            else if(i == 2) { return z; }
            else { return w; };
        }
        int64_t   operator[](uint32_t i)const{
            if (i == 0) { return x; }
            else if(i == 1){ return y; }
            else if(i == 2) { return z; }
            else { return w; };
        }



    };
    ////using trianglevec_uint64 =  vec_uint64[3];
    struct trianglevec_uint64 {
        vec_int64 p0;
        vec_int64 p1;
        vec_int64 p2;

    };
    auto  raster_with_bounds_with_edge_fun_zbuffer= [&](triangle& raster_triagle, unsigned char* buffer, float* zbuffer, int w, int h,    uint32_t ch  ) {
        auto funEdge1=[](const glm::vec4 &a, const  glm::vec4 &b, const glm::vec4 &p) { 
            return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);

        };
        auto funEdgeVec_int64=[](const  vec_int64 &a, const  vec_int64 &b,  vec_int64 &p)-> uint64_t  { 
            //  return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);

            int64_t t0 =    fp<double, int64_t>::mult((b[0] - a[0]), (p[1] - a[1]));
            int64_t t1 =   fp<double, int64_t>::mult((b[1] - a[1]), (p[0] - a[0]));

            return t0 - t1;
        };
        auto edgeSetup_uint64=[](const int64_t & a, const int64_t & b )->int64_t{
            return   a - b;
        };
        auto vec4_to_vec4int64=[](const glm::vec4& a)  {
            return vec_int64{ fp<double, int64_t>::to_fp(a.x),fp<double, int64_t>::to_fp(a.y),fp<double, int64_t>::to_fp(a.z),0 };
        };

        //
        auto trianglevec_uint64_to_vec4uint64=[&](triangle& raster_triagle )  {
            trianglevec_uint64 t{
                vec4_to_vec4int64(raster_triagle[0]),
                vec4_to_vec4int64(raster_triagle[1]),
                vec4_to_vec4int64(raster_triagle[2])
            };     
            return  t; 
        };


        if (raster_triagle.bound.area() <= 0.0) return;
        //   float area = funEdge1(raster_triagle[0], raster_triagle[2], raster_triagle[1]);

        trianglevec_uint64   t =  trianglevec_uint64_to_vec4uint64(raster_triagle);
        int64_t rarea = funEdgeVec_int64(t.p0, t.p2, t.p1);

        if (rarea <= 0.0) return;




        glm::vec4 pinit{raster_triagle.bound.pmin.x + 0.5f , raster_triagle.bound.pmin.y+0.5,0,0};
        vec_int64 pinitui64 =  vec4_to_vec4int64(pinit);


        int64_t  w0_start_i64 = funEdgeVec_int64(t.p0, t.p2,  pinitui64);
        int64_t  w1_start_i64 = funEdgeVec_int64(t.p2, t.p1,  pinitui64);
        int64_t  w2_start_i64 = funEdgeVec_int64(t.p1, t.p0,  pinitui64);






        int64_t a12_w0_i64 =  edgeSetup_uint64(t.p0[1], t.p2[1]);
        int64_t a20_w1_i64 = edgeSetup_uint64(t.p2[1], t.p1[1]);
        int64_t a01_w2_i64 = edgeSetup_uint64(t.p1[1], t.p0[1]);



        int64_t b12_w0_i64 = edgeSetup_uint64(t.p0[0], t.p2[0]);
        int64_t b20_w1_i64 = edgeSetup_uint64(t.p2[0], t.p1[0]);
        int64_t b01_w2_i64 =edgeSetup_uint64(t.p1[0], t.p0[0]); 
        for (int iy = raster_triagle.bound.pmin.y; iy <= raster_triagle.bound.pmax.y; iy++) { 
            int64_t  w0_row_i64 = w0_start_i64;
            int64_t  w1_row_i64 = w1_start_i64;
            int64_t  w2_row_i64 = w2_start_i64; 
            for (int ix = raster_triagle.bound.pmin.x; ix <= raster_triagle.bound.pmax.x; ix++) {




                glm::vec4 p{ix + 0.5f , iy+0.5,0,0};


                vec_int64 pinitui64 =  vec4_to_vec4int64({ix + 0.5f , iy+0.5,0,0});
                int64_t  w0_i64 = funEdgeVec_int64(t.p0, t.p2,  pinitui64);
                int64_t  w1_i64 = funEdgeVec_int64(t.p2, t.p1,  pinitui64);
                int64_t  w2_i64 = funEdgeVec_int64(t.p1, t.p0,  pinitui64);

                bool bhit = w0_i64 >= 0 && w1_i64 >= 0 && w2_i64 >= 0;
                //    bool bhit1 = (w0 >= 0 && w1 >= 0 && w2 >= 0 );


                float  r = 0; float g = 0; float  b = 0;
                uint16_t pixelhits = 0;
                if (bhit) {
                    pixelhits++;
                    /* w0 /= area;
                    w1 /= area;
                    w2 /= area;*/
                    w0_i64 = fp<double, int64_t>::div(w0_i64, rarea);
                    w1_i64 = fp<double, int64_t>::div(w1_i64, rarea);
                    w2_i64 = fp<double, int64_t>::div(w2_i64, rarea);
                    /*  double wa =  fp<double, int64_t>::from_fp(w0_i64);
                    double wb =  fp<double, int64_t>::from_fp(w1_i64);
                    double wc=  fp<double, int64_t>::from_fp(w2_i64);*/

                    //perspective
                    /*float prez =(raster_triagle[0].z* w0 + raster_triagle[1].z * w1 + raster_triagle[2].z * w2);
                    float z = 1.0 / (raster_triagle[0].z * w0 + raster_triagle[1].z * w1 + raster_triagle[2].z * w2);*/

                    int64_t prez_ui64    =fp<double, int64_t>::mult(t.p0[2], w0_i64)+fp<double, int64_t>::mult(t.p1[2], w1_i64)+fp<double, int64_t>::mult(t.p2[2], w2_i64);
                    prez_ui64 = fp<double, int64_t>::div(fp<double, int64_t>::to_fp(1.0), prez_ui64);
                    double  dprez_ui64 = fp<double, int64_t>::from_fp(prez_ui64);
                    uint8_t ui8f = dprez_ui64 * 255.0;

                    buffer[ iy      * w * ch + ix * ch] =  ui8f;
                    buffer[   iy    * w * ch + ix * ch + 1] = ui8f ;
                    buffer[   iy    * w * ch + ix * ch + 2] =  ui8f ;
                    /*   r += (w0 * raster_triagle.c0[0] + w1 * raster_triagle.c1[0] + w2 * raster_triagle.c2[0]) * 255.0*z;
                    g += (w1 * raster_triagle.c0[1] + w1 * raster_triagle.c1[1] + w2 * raster_triagle.c2[1]) * 255.0*z;
                    b += (w2 * raster_triagle.c0[2] + w1 * raster_triagle.c1[2] + w2 * raster_triagle.c2[2]) * 255.0*z;*/

                }

                /* w0_row += a12_w0;
                w1_row += a20_w1;
                w2_row += a01_w2;*/


                w0_row_i64 += a12_w0_i64;
                w1_row_i64 += a20_w1_i64;
                w2_row_i64 +=a01_w2_i64;



            }
            /* w0_start += b12_w0;
            w1_start += b20_w1;
            w2_start += b01_w2;*/

            w0_start_i64 += b12_w0_i64;
            w1_start_i64 += b20_w1_i64;
            w2_start_i64 += b01_w2_i64;



        }


    };

    auto raster_bounds_with_tiles_fp = []( std::vector<test_simple2::tiles::BinInfo<test_simple2::triangle>> &binInfo, unsigned char* buffer, int w, int h, const   uint32_t ch = 3) {
        auto funEdge1=[](const glm::vec4 &a, const  glm::vec4 &b, const glm::vec4 &p) { 
            return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);

        };
        using test_simple2::vec_int64;
        auto funEdgeVec_int64=[](const   vec_int64 &a,const   vec_int64 &b, const   vec_int64 &p)-> int64_t  { 
            //  return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);

            int64_t t0 =    fp<double, int64_t>::mult((b[0] - a[0]), (p[1] - a[1]));
            int64_t t1 =   fp<double, int64_t>::mult((b[1] - a[1]), (p[0] - a[0]));

            return  t0 - t1;
        };
        auto edgeSetup_uint64=[](const int64_t & a, const int64_t & b )->int64_t{
            return   a - b;
        };
        auto vec4_to_vec4int64=[](const glm::vec4& a)  {
            return vec_int64{ fp<double, int64_t>::to_fp(a.x),fp<double, int64_t>::to_fp(a.y),fp<double, int64_t>::to_fp(a.z),0 };
        };

        ////
        auto trianglevec_uint64_to_vec4uint64=[&](triangle& raster_triagle )  {
            trianglevec_uint64 t{
                vec4_to_vec4int64(raster_triagle[0]),
                vec4_to_vec4int64(raster_triagle[1]),
                vec4_to_vec4int64(raster_triagle[2])
            };     
            return  t; 
        };
        for (size_t i = 0; i < binInfo.size(); i++)
        {
            tiles::BinInfo<test_simple2::triangle>&bin = binInfo[i];
            if (bin.cnt == 0) { continue; }

            using IterType = tiles::BinInfo<test_simple2::triangle>::citerator_triangle_list_type;
            IterType citer = binInfo[i].l.cbegin();
            int32_t tileminx = std::get<0>(binInfo[i].refinetile); 
            int32_t tileminy = std::get<1>(binInfo[i] .refinetile);
            int32_t tilemaxx = std::get<2>(binInfo[i] .refinetile); 
            int32_t tilemaxy = std::get<3>(binInfo[i] .refinetile); 
            for (IterType it = citer; it != binInfo[i].l.cend(); it++) {
                test_simple2::triangle raster_triagle = (*it);



                trianglevec_uint64   t = trianglevec_uint64_to_vec4uint64(raster_triagle);
                int64_t rarea = funEdgeVec_int64(t.p0, t.p2, t.p1);

                if (rarea < 0)continue;

                glm::vec4 pinit{ tileminx + 0.5f , tileminy + 0.5,0,0 };
                vec_int64 pinitui64 = vec4_to_vec4int64(pinit);


                int64_t  w0_start_i64 = funEdgeVec_int64(t.p0, t.p2, pinitui64);
                int64_t  w1_start_i64 = funEdgeVec_int64(t.p2, t.p1, pinitui64);
                int64_t  w2_start_i64 = funEdgeVec_int64(t.p1, t.p0, pinitui64);


                int64_t a12_w0_i64 = edgeSetup_uint64(t.p0[1], t.p2[1]);
                int64_t a20_w1_i64 = edgeSetup_uint64(t.p2[1], t.p1[1]);
                int64_t a01_w2_i64 = edgeSetup_uint64(t.p1[1], t.p0[1]);



                int64_t b12_w0_i64 = edgeSetup_uint64(t.p0[0], t.p2[0]);
                int64_t b20_w1_i64 = edgeSetup_uint64(t.p2[0], t.p1[0]);
                int64_t b01_w2_i64 = edgeSetup_uint64(t.p1[0], t.p0[0]);
                for (int iy = tileminy; iy <= tilemaxy; iy++) {
                    int64_t  w0_row_i64 = w0_start_i64;
                    int64_t  w1_row_i64 = w1_start_i64;
                    int64_t  w2_row_i64 = w2_start_i64;
                    for (int ix = tileminx; ix <= tilemaxx; ix++) {
                        glm::vec4 p{ ix + 0.5f , iy + 0.5,0,0 };


                        vec_int64 pinitui64 = vec4_to_vec4int64({ ix + 0.5f , iy + 0.5,0,0 });
                        int64_t  w0_i64 = funEdgeVec_int64(t.p0, t.p2, pinitui64);
                        int64_t  w1_i64 = funEdgeVec_int64(t.p2, t.p1, pinitui64);
                        int64_t  w2_i64 = funEdgeVec_int64(t.p1, t.p0, pinitui64);

                        bool bhit = w0_i64 >= 0 && w1_i64 >= 0 && w2_i64 >= 0;
                        if (bhit) {

                            w0_i64 = fp<double, int64_t>::div(w0_i64, rarea);
                            w1_i64 = fp<double, int64_t>::div(w1_i64, rarea);
                            w2_i64 = fp<double, int64_t>::div(w2_i64, rarea);

                            // buffer[iy * w * ch + ix * ch] = 255;
                            /*        buffer[   iy    * w * ch + ix * ch + 1] = ui8f ;
                            buffer[   iy    * w * ch + ix * ch + 2] =  ui8f ;*/
                        }
                    }// end ix
                }// end iy
            };//itertiles

        }// for bin infos
    };

} // end test_simple2




namespace test_simple3 {

    using test_simple2::bound2f;
    using test_simple2::tiles::BinInfo;
    using  namespace test_simple2::tiles::detail;
    //using   test_simple2::edgeSetupFun;
    using     test_simple2::funEdge;


#pragma pack(1)
    struct triangles_align32 {
        glm::vec4 v0;
        glm::vec4 v1;
        glm::vec4 v2;
        bound2f bound{};
        const bound2f& get_bounds() {
            bound.max3(v0, v1, v2);
            bound.min3(v0, v1, v2);
            return bound;

        }
    };
    inline
    std::vector<std::tuple<uint32_t, uint32_t,uint32_t, uint32_t>> 
        tiles_generate( uint32_t w  , uint32_t  h  , uint32_t ngridx  , uint32_t ngridy  ) { 
        std::vector<std::tuple<uint32_t, uint32_t,uint32_t, uint32_t>> itTuples( ngridx*ngridy);
        test_simple2::tiles::detail::tiles_generate(itTuples.begin(),w,h, ngridx, ngridy);
        return itTuples;
    }
    inline
    std::vector< BinInfo<triangles_align32>> 
        main_generate1(const std::vector<  triangles_align32>& vtriangles,
            std::vector<std::tuple<uint32_t, uint32_t, uint32_t, uint32_t>> itTuples,
            uint32_t w , uint32_t  h , uint32_t ngridx , uint32_t ngridy ) {
        uint32_t wfinal = test_simple2::tiles::detail::smallestPowerOfTwo32(w);
        uint32_t  hfinal =  test_simple2::tiles::detail::smallestPowerOfTwo32(w);
        uint32_t xsize = wfinal / ngridx;
        uint32_t ysize = hfinal / ngridy;

        std::vector< BinInfo<triangles_align32>> binGrid(ngridx* ngridx, BinInfo<triangles_align32>{});
        for (size_t i = 0; i < vtriangles.size(); i++) {
            triangles_align32 tria = vtriangles[i];
            tria.get_bounds();
            std::for_each(std::execution::par,itTuples.begin(), itTuples.end(), [&](const auto &tup) {
                const bool binside =   test_simple2::tiles::overlaps_strict(tria, tup); 
                if (binside) {
                    uint32_t xx =  std::get<0>(tup) / xsize;
                    uint32_t yy =  std::get<1>(tup) / ysize;

                    uint32_t idx = yy * ngridx + xx ;
                    //tile newtile = fitting_triangle(tria, tup);
                    //auto ptr =  std::make_unique<test_simple2::triangle>(tria);

                    binGrid[idx].cnt++;
                    binGrid[idx].l.emplace_front(tria);
                    binGrid[idx].refinetile = tup; /*     */
                }

                });
        }
        binGrid.erase( std::remove_if(binGrid.begin(), binGrid.end(),[&](auto &bininfo) ->bool{
            return bininfo.cnt == 0;
            }), binGrid.end());
        /* std::sort(binGrid.begin(), binGrid.end(), [](const BinInfo& bin0, const BinInfo& bin1) {
        return   bin0.l.size() > bin1.l.size();
        });*/
        return binGrid; 
    }
    auto raster_bounds_with_tiles = [&]( std::vector<BinInfo<triangles_align32>> &binInfo, unsigned char* buffer, int w, int h, const   uint32_t ch = 3) {

        //for (size_t i = 0; i < binInfo.size(); i++)
        for (size_t i = 0; i < binInfo.size(); i++)
        {
            BinInfo<triangles_align32> &bin = binInfo[i];
            if (bin.cnt == 0) { continue; }
            int32_t tileminx = std::get<0>(bin.refinetile); 
            int32_t tileminy = std::get<1>(bin .refinetile);
            int32_t tilemaxx = std::get<2>(bin .refinetile); 
            int32_t tilemaxy = std::get<3>(bin .refinetile); 
            using IterType =  BinInfo<triangles_align32> ::citerator_triangle_list_type;
            IterType citer = binInfo[i].l.cbegin();

            for (IterType it = citer; it != binInfo[i].l.cend(); it++ ) {
                triangles_align32 raster_triagle =  (*it);
                for (size_t iy = tileminy; iy < tilemaxy; iy++)
                {
                    for (size_t ix = tileminx; ix < tilemaxx; ix++)
                    {
                        glm::vec4 p{ ix + 0.5f , iy + 0.5,0,0 };

                        /*  float w0 = funEdge(raster_triagle[0], raster_triagle[2], p);
                        float w1 = funEdge(raster_triagle[2], raster_triagle[1], p);
                        float w2 = funEdge(raster_triagle[1], raster_triagle[0], p);*/
                        float w0 = funEdge(raster_triagle.v0, raster_triagle.v2, p);
                        float w1 = funEdge(raster_triagle.v2, raster_triagle.v1, p);
                        float w2 = funEdge(raster_triagle.v1, raster_triagle.v0, p); 
                        if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                            *(buffer + (h - iy - 1) * w * ch + ix * ch) = *(new unsigned char[3]{ 255,244,1 });

                            //  unsigned char * p  =  buffer[(h - iy - 1) * w * ch + ix * ch];
                            /* buffer[   (h-iy-1)   * w * ch + ix * ch + 1] = 255;
                            buffer[  ( h-iy -1)    * w * ch + ix * ch + 2] =  255; */
                        }

                    }

                } 
            }

        }
    };



    auto raster_bounds_with_tiles_fp = []( std::vector<test_simple2::tiles::BinInfo<triangles_align32>> &binInfo, unsigned char* buffer, int w, int h, const   uint32_t ch = 3) {
        using test_simple2::fp;
        using test_simple2::trianglevec_uint64;



        auto funEdge1=[](const glm::vec4 &a, const  glm::vec4 &b, const glm::vec4 &p) { 
            return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);

        };
        using test_simple2::vec_int64;
        auto funEdgeVec_int64=[](const   vec_int64 &a,const   vec_int64 &b, const   vec_int64 &p)-> int64_t  { 
            //  return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);

            int64_t t0 =   test_simple2:: fp<double, int64_t>::mult((b[0] - a[0]), (p[1] - a[1]));
            int64_t t1 =  test_simple2:: fp<double, int64_t>::mult((b[1] - a[1]), (p[0] - a[0]));

            return  t0 - t1;
        };
        auto edgeSetup_uint64=[](const int64_t & a, const int64_t & b )->int64_t{
            return   a - b;
        };
        auto vec4_to_vec4int64=[](const glm::vec4& a)  {
            return vec_int64{  test_simple2:: fp<double, int64_t>::to_fp(a.x),  test_simple2::fp<double, int64_t>::to_fp(a.y),  test_simple2::fp<double, int64_t>::to_fp(a.z),0 };
        };

        ////
        auto trianglevec_uint64_to_vec4uint64=[&](triangles_align32& raster_triagle )  {
            trianglevec_uint64 t{
                vec4_to_vec4int64(raster_triagle.v0),
                vec4_to_vec4int64(raster_triagle.v1),
                vec4_to_vec4int64(raster_triagle.v2)
            };     
            return  t; 
        };
        for (size_t i = 0; i < binInfo.size(); i++)
        {
            BinInfo< triangles_align32 >&bin = binInfo[i];
            if (bin.cnt == 0) { continue; }

            using IterType =  BinInfo<triangles_align32>::citerator_triangle_list_type;
            IterType citer = binInfo[i].l.cbegin();
            int32_t tileminx = std::get<0>(binInfo[i].refinetile); 
            int32_t tileminy = std::get<1>(binInfo[i] .refinetile);
            int32_t tilemaxx = std::get<2>(binInfo[i] .refinetile); 
            int32_t tilemaxy = std::get<3>(binInfo[i] .refinetile); 
            for (IterType it = citer; it != binInfo[i].l.cend(); it++) {
                triangles_align32 raster_triagle = (*it);



                trianglevec_uint64   t = trianglevec_uint64_to_vec4uint64(raster_triagle);
                int64_t rarea = funEdgeVec_int64(t.p0, t.p2, t.p1);

                if (rarea < 0)continue;

                glm::vec4 pinit{ tileminx + 0.5f , tileminy + 0.5,0,0 };
                vec_int64 pinitui64 = vec4_to_vec4int64(pinit);


                int64_t  w0_start_i64 = funEdgeVec_int64(t.p0, t.p2, pinitui64);
                int64_t  w1_start_i64 = funEdgeVec_int64(t.p2, t.p1, pinitui64);
                int64_t  w2_start_i64 = funEdgeVec_int64(t.p1, t.p0, pinitui64);


                int64_t a12_w0_i64 = edgeSetup_uint64(t.p0[1], t.p2[1]);
                int64_t a20_w1_i64 = edgeSetup_uint64(t.p2[1], t.p1[1]);
                int64_t a01_w2_i64 = edgeSetup_uint64(t.p1[1], t.p0[1]);



                int64_t b12_w0_i64 = edgeSetup_uint64(t.p0[0], t.p2[0]);
                int64_t b20_w1_i64 = edgeSetup_uint64(t.p2[0], t.p1[0]);
                int64_t b01_w2_i64 = edgeSetup_uint64(t.p1[0], t.p0[0]);
                for (int iy = tileminy; iy <= tilemaxy; iy++) {
                    int64_t  w0_row_i64 = w0_start_i64;
                    int64_t  w1_row_i64 = w1_start_i64;
                    int64_t  w2_row_i64 = w2_start_i64;
                    for (int ix = tileminx; ix <= tilemaxx; ix++) {
                        glm::vec4 p{ ix + 0.5f , iy + 0.5,0,0 };


                        vec_int64 pinitui64 = vec4_to_vec4int64({ ix + 0.5f , iy + 0.5,0,0 });
                        int64_t  w0_i64 = funEdgeVec_int64(t.p0, t.p2, pinitui64);
                        int64_t  w1_i64 = funEdgeVec_int64(t.p2, t.p1, pinitui64);
                        int64_t  w2_i64 = funEdgeVec_int64(t.p1, t.p0, pinitui64);

                        bool bhit = w0_i64 >= 0 && w1_i64 >= 0 && w2_i64 >= 0;
                        if (bhit) {

                            w0_i64 =   test_simple2::fp<double, int64_t>::div(w0_i64, rarea);
                            w1_i64 =   test_simple2::fp<double, int64_t>::div(w1_i64, rarea);
                            w2_i64 =   test_simple2::fp<double, int64_t>::div(w2_i64, rarea);

                            buffer[iy * w * ch + ix * ch] = 255;
                            /*        buffer[   iy    * w * ch + ix * ch + 1] = ui8f ;
                            buffer[   iy    * w * ch + ix * ch + 2] =  ui8f ;*/
                        }
                    }// end ix
                }// end iy
            };//itertiles

        }// for bin infos
    };

}; // test_simple3

 
namespace test_simple4_asm {
     
    template <class T, size_t N>
    struct  buffer {
        inline static size_t size  = N;
        T data[N];
    };
    template <class T=float, size_t N=8>
    struct triangle_128 { 
        buffer<T, N> _buffer_x;
        buffer<T, N> _buffer_y;
        triangle_128(const std::vector<test_simple2::triangle>&v){
            //tengo que encontrar la manera de pasarlos a os buffer x, y, z
            //std::memcpy(_buffer.data, v.data(), v.size() * sizeof(T));
        }
    };
   


    struct Tag8{
        static const std::size_t sizeAllocate = 256;
        static const std::size_t alignOfAllocation = 32;
        static const std::size_t align = 32;
        static const std::size_t n_components = 8;
    };
    struct Tag4 {
        static const std::size_t sizeAllocate = 128;
        static const std::size_t alignOfAllocation = 16;
        static const std::size_t align = 16;
        static const std::size_t n_components = 4;
    };

    namespace detail{
        template <typename T , typename Tag  >
        struct buffer {
            alignas(Tag::align) T* ptr { nullptr };
            static const std::size_t size = Tag::n_components ;
            buffer(){}
            T* operator[](std::uint32_t i) {
                return   ptr + i * size;
            };
            T* operator[](std::uint32_t i) const {
                return   ptr + i * size;
            };
        };
        template<typename T>
        struct detail_is_tag{
            static auto is_tag_fn(Tag8 t)->std::true_type;
            static auto is_tag_fn(Tag4 t)->std::false_type;
            static auto is_tag_fn(...)->std::false_type;
        };
        template<typename T>
        struct is_tag {
            using type = decltype( detail_is_tag<T>::is_tag_fn(std::declval<T>()));
        };
    }
    
    template <typename T ,typename Tag = Tag8 , class allocator_type=  mm::heap_allocator<Tag::sizeAllocate, Tag::alignOfAllocation>,typename F   = typename detail::is_tag<Tag>::type>
    class triangle_aos_t;
    template <typename T  , typename Tag   , class allocator_type>
    class triangle_aos_t<T , Tag, allocator_type , std::true_type>{
    public:
        allocator_type _alloc;
        static const std::size_t nelements = 8; 
        static const std::size_t ncomponents = 3;
        static const std::size_t nverticespertriangle= 3;
        static const std::size_t size =  nelements * ncomponents* nverticespertriangle;
        using buffer = typename detail::buffer<T, Tag>;
        buffer  _bff;
        triangle_aos_t()  noexcept = default;
        triangle_aos_t(const std::vector<test_simple2::triangle > &v)  noexcept : _alloc(allocator_type()) {
            assert(v.size(), nelements);
            T databuffer[size] = {
                v[0].v0[0],v[1].v0[0],v[2].v0[0],v[3].v0[0],   v[4].v0[0],v[5].v0[0],v[6].v0[0],v[7].v0[0],
                v[0].v0[1],v[1].v0[1],v[2].v0[1],v[3].v0[1],   v[4].v0[1],v[5].v0[1],v[6].v0[1],v[7].v0[1],
                v[0].v0[2],v[1].v0[2],v[2].v0[2],v[3].v0[2],   v[4].v0[2],v[5].v0[2],v[6].v0[2],v[7].v0[2],

                v[0].v1[0],v[1].v1[0],v[2].v1[0],v[3].v1[0],   v[4].v1[0],v[5].v1[0],v[6].v1[0],v[7].v1[0],
                v[0].v1[1],v[1].v1[1],v[2].v1[1],v[3].v1[1],   v[4].v1[1],v[5].v1[1],v[6].v1[1],v[7].v1[1],
                v[0].v1[2],v[1].v1[2],v[2].v1[2],v[3].v1[2],   v[4].v1[2],v[5].v1[2],v[6].v1[2],v[7].v1[2],

                v[0].v2[0],v[1].v2[0],v[2].v2[0],v[3].v2[0],   v[4].v2[0],v[5].v2[0],v[6].v2[0],v[7].v2[0],
                v[0].v2[1],v[1].v2[1],v[2].v2[1],v[3].v2[1],   v[4].v2[1],v[5].v2[1],v[6].v2[1],v[7].v2[1],
                v[0].v2[2],v[1].v2[2],v[2].v2[2],v[3].v2[2],   v[4].v2[2],v[5].v2[2],v[6].v2[2],v[7].v2[2],
            };
            assert(sizeof(databuffer) / 256 == 1);
            _bff.ptr = reinterpret_cast<T*>( _alloc.allocate(2));
            std::memcpy(reinterpret_cast<void*>(_bff.ptr), databuffer, sizeof databuffer);
        };
        triangle_aos_t(test_simple2::triangle& t)  noexcept : _alloc(allocator_type()) {
            T databuffer[size] = {
                t.v0[0],t.v0[0],t.v0[0],t.v0[0],   t.v0[0],t.v0[0],t.v0[0],t.v0[0],
                t.v0[1],t.v0[1],t.v0[1],t.v0[1],   t.v0[1],t.v0[1],t.v0[1],t.v0[1],
                t.v0[2],t.v0[2],t.v0[2],t.v0[2],   t.v0[2],t.v0[2],t.v0[2],t.v0[2],

                t.v1[0],t.v1[0],t.v1[0],t.v1[0],   t.v1[0],t.v1[0],t.v1[0],t.v1[0],
                t.v1[1],t.v1[1],t.v1[1],t.v1[1],   t.v1[1],t.v1[1],t.v1[1],t.v1[1],
                t.v1[2],t.v1[2],t.v1[2],t.v1[2],   t.v1[2],t.v1[2],t.v1[2],t.v1[2],

                t.v2[0],t.v2[0],t.v2[0],t.v2[0],   t.v2[0],t.v2[0],t.v2[0],t.v2[0],
                t.v2[1],t.v2[1],t.v2[1],t.v2[1],   t.v2[1],t.v2[1],t.v2[1],t.v2[1],
                t.v2[2],t.v2[2],t.v2[2],t.v2[2],   t.v2[2],t.v2[2],t.v2[2],t.v2[2],
            };
            assert(sizeof(databuffer) / 256 == 1);
            _bff.ptr = reinterpret_cast<T*>( _alloc.allocate(2));
            std::memcpy(reinterpret_cast<void*>(_bff.ptr), databuffer, sizeof databuffer);
        }
        ~triangle_aos_t(){ 
            _alloc.deallocate(_bff.ptr);

        }
        inline  T* get_v0x()const { return _bff[0]; }
       
        inline  T* get_v0y()const { return _bff[1]; }
        inline  T* get_v0z()const { return _bff[2]; }
        inline  T* get_v1x()const { return _bff[3]; }
        inline  T* get_v1y()const { return _bff[4]; }
        inline  T* get_v1z()const { return _bff[5]; }
        inline  T* get_v2x()const { return _bff[6]; }
        inline  T* get_v2y()const { return _bff[7]; }
        inline  T* get_v2z()const { return _bff[8]; }

        inline  T* get_v0x(){ return _bff[0]; }
        inline  T* get_v0y(){ return _bff[1]; }
        inline  T* get_v0z(){ return _bff[2]; }
        inline  T* get_v1x(){ return _bff[3]; }
        inline  T* get_v1y(){ return _bff[4]; }
        inline  T* get_v1z(){ return _bff[5]; }
        inline  T* get_v2x(){ return _bff[6]; }
        inline  T* get_v2y(){ return _bff[7]; }
        inline  T* get_v2z(){ return _bff[8]; }
         
    };
    template <typename T , typename Tag, class allocator_type  >
    class triangle_aos_t<T , Tag, allocator_type, std::false_type>{
    public:
        allocator_type _alloc ;
        static const std::size_t nelements = 4;
        static const std::size_t ncomponents = 3;
        static const std::size_t nverticespertriangle= 3;
        static const std::size_t size =  nelements * ncomponents* nverticespertriangle;
        using buffer = typename detail::buffer<T, Tag>;
        buffer  _bff;
        triangle_aos_t()  noexcept {};
        triangle_aos_t(const std::vector<test_simple2::triangle > &v)noexcept : _alloc(allocator_type())   {
            assert(v.size(), nelements);
           // tengo que meter esto en algun sitio para poder sacarlo... quizas un operator 

            T databuffer[size] = {
                v[0].v0[0],v[1].v0[0],v[2].v0[0],v[3].v0[0],
                v[0].v0[1],v[1].v0[1],v[2].v0[1],v[3].v0[1],
                v[0].v0[2],v[1].v0[2],v[2].v0[2],v[3].v0[2],

                v[0].v1[0],v[1].v1[0],v[2].v1[0],v[3].v1[0],
                v[0].v1[1],v[1].v1[1],v[2].v1[1],v[3].v1[1],
                v[0].v1[2],v[1].v1[2],v[2].v1[2],v[3].v1[2],

                v[0].v2[0],v[1].v2[0],v[2].v2[0],v[3].v2[0],
                v[0].v2[1],v[1].v2[1],v[2].v2[1],v[3].v2[1],
                v[0].v2[2],v[1].v2[2],v[2].v2[2],v[3].v2[2],
            };
            std::size_t s = sizeof(databuffer) / 128;
            assert(sizeof(databuffer) / 128 == 1);
            _bff.ptr =  reinterpret_cast<T*>(_alloc.allocate(9));
            std::memcpy(reinterpret_cast<void*>(_bff.ptr), databuffer, sizeof databuffer);
        };
        ~triangle_aos_t(){
        
            _alloc.deallocate(_bff.ptr);

        }
       inline  T* get_v0x()const { return _bff[0]; }
       inline  T* get_v0x(){ return _bff[0]; }
       inline  T* get_v0y()const { return _bff[1]; }
       inline  T* get_v0z()const { return _bff[2]; }
       inline  T* get_v1x()const { return _bff[3]; }
       inline  T* get_v1y()const { return _bff[4]; }
       inline  T* get_v1z()const { return _bff[5]; }
       inline  T* get_v2x()const { return _bff[6]; }
       inline  T* get_v2y()const { return _bff[7]; }
       inline  T* get_v2z()const { return _bff[8]; }

       inline  T* get_v0y(){ return _bff[1]; }
       inline  T* get_v0z(){ return _bff[2]; }
       inline  T* get_v1x(){ return _bff[3]; }
       inline  T* get_v1y(){ return _bff[4]; }
       inline  T* get_v1z(){ return _bff[5]; }
       inline  T* get_v2x(){ return _bff[6]; }
       inline  T* get_v2y(){ return _bff[7]; }
       inline  T* get_v2z(){ return _bff[8]; }
    };









    template<class T, std::size_t SIZE = sizeof(T)>
    struct triangle_aos{
        buffer <T, 8> px;
        triangle_aos() = default;
        triangle_aos(const std::vector<test_simple2::triangle > &v) noexcept{
            const  std::size_t ncomponents = 3;
            const  std::size_t nverticespertriangle= 3;
            const std::size_t size =  4 * ncomponents* nverticespertriangle;
            float databuffer[size] = {
                v[0].v0[0],v[1].v0[0],v[2].v0[0],v[3].v0[0],
                v[0].v0[1],v[1].v0[1],v[2].v0[1],v[3].v0[1],
                v[0].v0[2],v[1].v0[2],v[2].v0[2],v[3].v0[2],

                v[0].v1[0],v[1].v1[0],v[2].v1[0],v[3].v1[0],
                v[0].v1[1],v[1].v1[1],v[2].v1[1],v[3].v1[1],
                v[0].v1[2],v[1].v1[2],v[2].v1[2],v[3].v1[2],

                v[0].v2[0],v[1].v2[0],v[2].v2[0],v[3].v2[0],
                v[0].v2[1],v[1].v2[1],v[2].v2[1],v[3].v2[1],
                v[0].v2[2],v[1].v2[2],v[2].v2[2],v[3].v2[2],
            };
            float datav0x[4] = { v[0].v0[0],v[1].v0[0],v[2].v0[0],v[3].v0[0], };
            float datav0y[4] = { v[0].v0[1],v[1].v0[1],v[2].v0[1],v[3].v0[1], };
            float datav0z[4] = { v[0].v0[2],v[1].v0[2],v[2].v0[2],v[3].v0[2], };

            float datav1x[4] = { v[0].v1[0],v[1].v1[0],v[2].v1[0],v[3].v1[0], };
            float datav1y[4] = { v[0].v1[1],v[1].v1[1],v[2].v1[1],v[3].v1[1], };
            float datav1z[4] = { v[0].v1[2],v[1].v1[2],v[2].v1[2],v[3].v1[2], };

            float datav2x[4] = { v[0].v2[0],v[1].v2[0],v[2].v2[0],v[3].v2[0], };
            float datav2y[4] = { v[0].v2[1],v[1].v2[1],v[2].v2[1],v[3].v2[1], };
            float datav2z[4] = { v[0].v2[2],v[1].v2[2],v[2].v2[2],v[3].v2[2], };
              
        };
        triangle_aos(T* v) noexcept{};
        triangle_aos<T>& operator=(const std::vector<test_simple2::triangle> &v){
            return triangle_aos{};
        }
    };
	void  main_test_simple4_asm();
    void  themost_simple_version_asm( uint8_t * ptrbuffer, std::size_t w, std::size_t h );
}

#endif
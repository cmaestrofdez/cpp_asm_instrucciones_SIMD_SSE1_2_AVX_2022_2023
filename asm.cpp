// asm.cpp : This file contains the 'main' function. Program execution begins and ends there.
// 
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
#include "asm.h"



/*
     1.f,5.f, 9.f ,13.f,
          2.f,6.f, 10.f ,14.f,
           3.f,7.f, 11.f ,15.f,
            4.f,8.f, 12.f ,16.f ,*/

const InstructionSet::InstructionSet_Internal InstructionSet::CPU_Rep;
static inline void invert4x4(const float* src, float* dst)
{
    __m128 minor0, minor1, minor2, minor3;
    __m128 row0, row1, row2, row3;
    __m128 det, tmp1;
    float a = 0.f;
    tmp1 = _mm_load1_ps(&a);
    det  = _mm_load1_ps(&a);
    row0 = _mm_load1_ps(&a);
    row1 = _mm_load1_ps(&a);
    row2 = _mm_load1_ps(&a);
    row3 = _mm_load1_ps(&a);
    row3 = _mm_load1_ps(&a);
    minor0 = _mm_load1_ps(&a);
    minor1 = _mm_load1_ps(&a);
    minor2 = _mm_load1_ps(&a);

    minor3 = _mm_load1_ps(&a);
    

    tmp1 = _mm_loadh_pi(_mm_loadl_pi(tmp1, (__m64*)(src)), (__m64*)(src + 4));
    row1 = _mm_loadh_pi(_mm_loadl_pi(row1, (__m64*)(src + 8)), (__m64*)(src + 12));

    row0 = _mm_shuffle_ps(tmp1, row1, 0x88);
    row1 = _mm_shuffle_ps(row1, tmp1, 0xDD);

    tmp1 = _mm_loadh_pi(_mm_loadl_pi(tmp1, (__m64*)(src + 2)), (__m64*)(src + 6));
    row3 = _mm_loadh_pi(_mm_loadl_pi(row3, (__m64*)(src + 10)), (__m64*)(src + 14));

    row2 = _mm_shuffle_ps(tmp1, row3, 0x88);
    row3 = _mm_shuffle_ps(row3, tmp1, 0xDD);
    //hasta aqui la traspuesta

    /*
    Cofactors calculation. Because in the process of cofactor computation some pairs in threeelement products are repeated, it is not reasonable to load these pairs anew every time. The
values in the registers with these pairs are formed using shuffle instruction. Cofactors are
calculated row by row (4 elements are placed in 1 SP FP SIMD floating point register)*/
    tmp1 = _mm_mul_ps(row2, row3);
    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0xB1);

    minor0 = _mm_mul_ps(row1, tmp1);
    minor1 = _mm_mul_ps(row0, tmp1);

    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0x4E);

    minor0 = _mm_sub_ps(_mm_mul_ps(row1, tmp1), minor0);
    minor1 = _mm_sub_ps(_mm_mul_ps(row0, tmp1), minor1);
    minor1 = _mm_shuffle_ps(minor1, minor1, 0x4E);
    //---------------------------
    tmp1 = _mm_mul_ps(row1, row2);
    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0xB1);

    minor0 = _mm_add_ps(_mm_mul_ps(row3, tmp1), minor0);
    minor3 = _mm_mul_ps(row0, tmp1);

    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0x4E);

    minor0 = _mm_sub_ps(minor0, _mm_mul_ps(row3, tmp1));
    minor3 = _mm_sub_ps(_mm_mul_ps(row0, tmp1), minor3);
    minor3 = _mm_shuffle_ps(minor3, minor3, 0x4E);
    //---------------------------
    tmp1 = _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x4E), row3);
    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0xB1);
    row2 = _mm_shuffle_ps(row2, row2, 0x4E);

    minor0 = _mm_add_ps(_mm_mul_ps(row2, tmp1), minor0);
    minor2 = _mm_mul_ps(row0, tmp1);

    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0x4E);

    minor0 = _mm_sub_ps(minor0, _mm_mul_ps(row2, tmp1));
    minor2 = _mm_sub_ps(_mm_mul_ps(row0, tmp1), minor2);
    minor2 = _mm_shuffle_ps(minor2, minor2, 0x4E);
    //---------------------------
    tmp1 = _mm_mul_ps(row0, row1);
    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0xB1);

    minor2 = _mm_add_ps(_mm_mul_ps(row3, tmp1), minor2);
    minor3 = _mm_sub_ps(_mm_mul_ps(row2, tmp1), minor3);

    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0x4E);

    minor2 = _mm_sub_ps(_mm_mul_ps(row3, tmp1), minor2);
    minor3 = _mm_sub_ps(minor3, _mm_mul_ps(row2, tmp1));

    tmp1 = _mm_mul_ps(row0, row3);
    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0xB1);

    minor1 = _mm_sub_ps(minor1, _mm_mul_ps(row2, tmp1));
    minor2 = _mm_add_ps(_mm_mul_ps(row1, tmp1), minor2);

    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0x4E);

    minor1 = _mm_add_ps(_mm_mul_ps(row2, tmp1), minor1);
    minor2 = _mm_sub_ps(minor2, _mm_mul_ps(row1, tmp1));

    tmp1 = _mm_mul_ps(row0, row2);
    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0xB1);

    minor1 = _mm_add_ps(_mm_mul_ps(row3, tmp1), minor1);
    minor3 = _mm_sub_ps(minor3, _mm_mul_ps(row1, tmp1));

    tmp1 = _mm_shuffle_ps(tmp1, tmp1, 0x4E);

    minor1 = _mm_sub_ps(minor1, _mm_mul_ps(row3, tmp1));
    minor3 = _mm_add_ps(_mm_mul_ps(row1, tmp1), minor3);

    /*
    Evaluation of determinant and its reciprocal value. 1/det is evaluated using a fast rcpps
command with subsequent approximation using the Newton-Raphson algorithm.
*/

    det = _mm_mul_ps(row0, minor0);
    det = _mm_add_ps(_mm_shuffle_ps(det, det, 0x4E), det);
    det = _mm_add_ss(_mm_shuffle_ps(det, det, 0xB1), det);

    tmp1 = _mm_rcp_ss(det);

    det = _mm_sub_ss(_mm_add_ss(tmp1, tmp1), _mm_mul_ss(det, _mm_mul_ss(tmp1, tmp1)));
    det = _mm_shuffle_ps(det, det, 0x00);

    minor0 = _mm_mul_ps(det, minor0);
    _mm_storel_pi((__m64*)(dst), minor0);
    _mm_storeh_pi((__m64*)(dst + 2), minor0);

    minor1 = _mm_mul_ps(det, minor1);
    _mm_storel_pi((__m64*)(dst + 4), minor1);
    _mm_storeh_pi((__m64*)(dst + 6), minor1);

    minor2 = _mm_mul_ps(det, minor2);
    _mm_storel_pi((__m64*)(dst + 8), minor2);
    _mm_storeh_pi((__m64*)(dst + 10), minor2);

    minor3 = _mm_mul_ps(det, minor3);
    _mm_storel_pi((__m64*)(dst + 12), minor3);
    _mm_storeh_pi((__m64*)(dst + 14), minor3);
}





namespace test_simple {
    void main() {
            std::vector<triangle> triangles{ triangle{
                {0,0,0,1},
                {128.0f,0,0,1 },
                {0,128.0f,0,1},
            } };


            glm::mat4 tr(1.0);
            tr =  glm::translate(tr, glm::vec3(200, 200, 0));
            PrintMat4(tr);
            glm::vec4 v1t{128.0f,0,0,1.0};

            /* glm::vec4 r =  tr*triangles[0][1];
            PrintVec4(r);*/

            for (auto& tri : triangles) {
                tri[0] = tr * tri[0];
                tri[1] = tr * tri[1];
                tri[2] = tr * tri[2];
            }

            std::cout << triangles[0] << "\n";
            auto funEdge=[](glm::vec4 &a, glm::vec4 &b, glm::vec4 &p) {
                return  (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
            };
            int h =128*2;
            int w = 128*2;
            int ch = 3;
            std::vector<unsigned char> buffer( w*h*ch);
            for (auto  &triangle : triangles) {

                float area = funEdge(triangle[0], triangle[1],triangle[2]);
                if (area <= 0.0) continue;
                for (int iy = 0; iy < h; iy++) {
                    for (int ix = 0; ix < w; ix++) {
                        glm::vec4 p{ix + 0.5f , iy +0.5,0,0};

                        float w0 = funEdge(triangle[1], triangle[2], p);
                        float w1 = funEdge(triangle[2], triangle[0], p);
                        float w2 =  funEdge(triangle[0], triangle[1], p);

                        if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                            w0 /= area;
                            w1 /= area;
                            w2 /= area;



                            buffer[uint8_t(h-iy-1) * w *ch+ ix*ch] =   (w0 *    triangle.c0[0] + w1 *    triangle.c1[0] + w2 *    triangle.c2[0]) * 255.0;
                            buffer[uint8_t(h-iy-1) * w*ch + ix*ch + 1] =   (w1 *    triangle.c0[1] + w1 *    triangle.c1[1] + w2 *    triangle.c2[1]) * 255.0;
                            buffer[uint8_t(h-iy-1) * w*ch + ix*ch + 2] =   (w2 *    triangle.c0[2] + w1 *    triangle.c1[2] + w2 *    triangle.c2[2]) * 255.0;

                        }
                    }
                }
            }




            stbi_write_png("img.png", w,h, ch,buffer.data(), w*ch );
            std::cout << " " << "\n";
    }
}














void to_raster(glm::vec4 & p ,float  r,float  l, float  t, float  b, float n , float f, int w, int h ,glm::vec4 & praster ){

    float x  =n* p.x / -p.z; 
    float y  =n* p.y / -p.z;
    float xndc =  (2.0 * x  )/ (r - l) - (  r +  l )/ (r - l) ;// -(r + l) / (r - l);
    float yndc = (2.0 * y  )  /(  t-b)  -(t + b) / (t - b);
    float xraster =  (xndc + 1.0) * 0.5 * w;
    float yraster = (1.0-yndc) * 0.5 * h;
    float zraster = -p.z;
    praster = glm::vec4(xraster, yraster, zraster,1.0);
}
void inner_main() {
    using namespace test_simple2;
   



    std::ostringstream LOGSTREAM;
    std::ostringstream FILENAME;
    std::ostringstream FILENAME_CHRONO;
    int h =2<<8;
    int w = 2<<8 ;
     

    float r, l, t, b;
    float n = 0.1;
    float f= 100.0;
    perspective(r, l, t, b, 90.0, 1.0, n, f);
    glm::mat4 matcustom =  fustrum(r, l, t, b, n,f); 
    // ccw
    test_simple2::triangle tri{};

    std::vector<triangle> triangles{ 
        triangle{
            {-10.0, -10.0,    -1.20,1}, // r 0->1->2 
        {-5.0,-10.0,  -1.20,1 },   // g 
        {-10.0,10.0f, -1.20,1}} ,     // b

        triangle{
            {-1.0, -1.0,    -1.1310,1}, // r 0->1->2 
        {4.20,-1.0,  -1.1310,1 },   // g 
        {-1.0,4.20f, -1.21310,1},     // b
    } ,
    triangle{
        {-1.0, -4.0,    -1.1310,1}, // r 0->1->2 
        {4.20,-1.0,  -1.1310,1 },   // g 
        {-1.0,0.20f, -1.21310,1},     // b
    } 
    };
    int ch = 3;

    std::vector<unsigned char> buffer( w*h*ch);
    std::vector<float> zbuffer( w*h ,f);
    std::random_device dev;
    std::mt19937 rng(dev());
    std::uniform_int_distribution<std::mt19937::result_type> dist(0.0, 200.0);
    using tiles::BinInfo;
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    if (0) {
        for (auto& tri : triangles) {
            triangle raster_triagle;
            bound2f bounds;
            for (int i = 0; i < 3; i++) {
                glm::vec4 raster;
                to_raster(tri[i], 10.0, -10.0, 10.0, -10.0, 1.0, 10.0, w, h, raster);
              //   PrintVec4(raster);
                //https://github.com/scratchapixel/code/blob/main/rasterization-practical-implementation/raster3d.cpp
                bounds.min(raster);
                bounds.max(raster);


                raster_triagle[i] = raster;
            }
            raster_triagle.bound = bounds;
            if (0) {
                raster_bounds(raster_triagle, buffer.data(),w, h);
                FILENAME << "raster_bounds";
                FILENAME_CHRONO << "chrono_" << FILENAME.str();
            }
            else if (0) {
                raster_without_bounds(raster_triagle, buffer.data(),w, h);
                FILENAME << "raster_without_bounds";
                FILENAME_CHRONO << "chrono_" << FILENAME.str();
            }
            else if (0) {
                size_t  pattern_size = 4; 
                float pattern[4] = { 1.0,1.0,1.0,1.0 };
                raster_with_bounds_with_zbuffer_antialiasing(raster_triagle, buffer.data(), zbuffer.data(), w, h, 3, pattern, pattern_size);
                FILENAME << "raster_without_bounds";
                FILENAME_CHRONO << "chrono_" << FILENAME.str();
            }
            else if (0) {
                raster_with_bounds_with_zbuffer(raster_triagle, buffer.data(),zbuffer.data(), w, h);
                FILENAME << "raster_with_bounds_with_zbuffer";
                FILENAME_CHRONO << "chrono_" << FILENAME.str();
            }
            else if(0) {
                raster_with_bounds_with_edge_fun_zbuffer(raster_triagle, buffer.data(), zbuffer.data(), w, h, 3);
                FILENAME << "raster_with_bounds_with_edge_fun_zbuffer";
                FILENAME_CHRONO << "chrono_" << FILENAME.str();
            }
             
        };
    }
    else if(0) {

       

        test_simple2::triangle tria1= { {30,30,0,0},{ 30+12 ,30,0,0}, {30, 30+17  ,0,0} };
        test_simple2::triangle tria2= { {10+0,10,0,0},{ 10+10 ,10,0,0}, { 10, 30  ,0,0} };
        std::vector v = { tria1, tria2 };
        int ntriangles = 1000;
        LOGSTREAM << "" << "\n";
        LOGSTREAM << "  num de triangles : " << ntriangles << "\n";
        for (int i = 0; i < ntriangles; i++) {
            float fi = i;
            float basex = dist(rng);
            float basey = dist(rng);
            //  v.push_back(test_simple2::triangle{ { basex,  basey,0,0},{  4+ basex  ,  4+ basey,0,0}, {  basex,  10+ basey ,0,0} });
        }
        int ch = 3;
        LOGSTREAM << "  num de iters : " << 1000 / 20 << "\n";
        for (int i = 0; i < 1; i++) {

            std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();


            std::vector<BinInfo<test_simple2::triangle>> binnes = tiles::main_generate(v, w, h, 8, 8); 
            // este metodo rasteriza clockwise
            raster_bounds_with_tiles(binnes, buffer.data(), w, h);




            std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
            LOGSTREAM << "            iter :"<< i <<" " << std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count() << "[miliseconds] \n";
        }

        FILENAME << " raster_bounds_with_tiles";
        FILENAME_CHRONO << "chrono_" << FILENAME.str();
    }
    else if(0) {
       
        using tiles::BinInfo;
        std::random_device dev;
        std::mt19937 rng(dev());
        std::uniform_int_distribution<std::mt19937::result_type> dist(0.0, 200.0);
        //a/0,0   /c412, 42
        //|       /
        //|      /
        //|     /
        //     /
        //    /

        //b //0,496

        test_simple2::triangle tria= { // indices ccw es decirs idx = {0,1,2}
            {0,0,0,0},{ 0  ,46,0,0}, {41, 42  ,0,0} ,

        };
       

        std::vector v = { tria ,tria , tria};
        int ntriangles = 1000;
        LOGSTREAM << "" << "\n";
        LOGSTREAM << "  num de triangles : " << ntriangles << "\n";
        for (int i = 0; i < ntriangles; i++) {
            float fi = i;
            float basex = dist(rng);
            float basey = dist(rng);
            //  v.push_back(test_simple2::triangle{ { basex,  basey,0,0},{  4+ basex  ,  4+ basey,0,0}, {  basex,  10+ basey ,0,0} });
        }
        int ch = 3;
        LOGSTREAM << "  num de iters : " << 1000 / 20 << "\n";
        for (int i = 0; i < 1000; i++) {

            std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();


             std::vector<BinInfo<test_simple2::triangle>> binnes = tiles::main_generate(v, w, h, 8, 8);
             
            // std::vector binnes = tiles::main_generate1({}, tiles, w, h, 8, 8);

            /* prueba con una version de triangle sin nada con los vector4 y alianada al cache size*/
            // este metodo rasteriza counter_clockwise
            raster_bounds_with_tiles_fp(binnes, buffer.data(), w, h);



            std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
            LOGSTREAM << "            iter :"<< i <<" " << std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count() << "[miliseconds] \n";
        }
        FILENAME << "raster_bounds_with_tiles_fp";
        FILENAME_CHRONO << "chrono_" << FILENAME.str();
    
    }
    else if(0){  
        using tiles::BinInfo;
        // in this method we use triangle structure diferent. more light and alignable to 32. 
        // everything stay in the same way
        std::random_device dev;
        std::mt19937 rng(dev());
        std::uniform_int_distribution<std::mt19937::result_type> dist(0.0, 200.0);
             printf("%d %d", sizeof( test_simple3::triangles_align32 ), sizeof(glm::vec4)*4);
             test_simple3::triangles_align32 tria{ {0,0,0,0},{10,0,0,0},{0,10,0,0} };
            std::vector v = { tria ,tria , tria,tria ,tria , tria,tria ,tria , tria};
            int ntriangles = v.size();
            LOGSTREAM << "" << "\n";
            LOGSTREAM << "  num de triangles : " << ntriangles << "\n";
            for (int i = 0; i < ntriangles; i++) {
                float fi = i;
                float basex = dist(rng);
                float basey = dist(rng);
                //  v.push_back(test_simple2::triangle{ { basex,  basey,0,0},{  4+ basex  ,  4+ basey,0,0}, {  basex,  10+ basey ,0,0} });
            }

            int ch = 3;
            LOGSTREAM  << "  num de iters : " << 1000   << "\n";
            for (int i = 0; i < 1000; i++) {

                std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
                using tile = typename std::tuple<uint32_t, uint32_t, uint32_t, uint32_t >;
                std::vector<tile>  tilesvec =  test_simple3::tiles_generate(w, h, 8, 8);
                std::vector<BinInfo<test_simple3::triangles_align32>> binnes = test_simple3::main_generate1(v,tilesvec, w, h, 8, 8);
             /*   ma�ana tengo que hacer probar esto y tb lo del punto fijo.
                    comienzo a repasar el asm. empizo con lo del
                     asm ::funEdge_int
                    asm ::funEdge see _f128 
                    etc*/

                test_simple3::raster_bounds_with_tiles(binnes, buffer.data(), w, h);
                std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
                LOGSTREAM << " w:"<< w << " h:" << h <<" " << std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count() << "[miliseconds] \n ";
       
            }
            FILENAME << "test_simple3_raster_bounds_with_tiles";
            FILENAME_CHRONO << "chrono_" << FILENAME.str();
           

    }else {
        using tiles::BinInfo;
        // in this method we use triangle structure diferent. more light and alignable to 32. 
        // everything stay in the same way
        std::random_device dev;
        std::mt19937 rng(dev());
        std::uniform_int_distribution<std::mt19937::result_type> dist(0.0, 200.0);
        printf("%d %d", sizeof( test_simple3::triangles_align32 ), sizeof(glm::vec4)*4);
        test_simple3::triangles_align32 tria{ {0,0,0,0},{0,10,0,0},{10,0,0,0} };
        std::vector v = { tria ,tria , tria,tria ,tria , tria,tria ,tria , tria};
        int ntriangles = v.size();
        LOGSTREAM<< "" << "\n";
        LOGSTREAM << "  num de triangles : " << ntriangles << "\n";
        for (int i = 0; i < ntriangles; i++) {
            float fi = i;
            float basex = dist(rng);
            float basey = dist(rng);
            //  v.push_back(test_simple2::triangle{ { basex,  basey,0,0},{  4+ basex  ,  4+ basey,0,0}, {  basex,  10+ basey ,0,0} });
        }

        int ch = 3;
        LOGSTREAM << "  num de iters : " << 1000   << "\n";
        using tile = typename std::tuple<uint32_t, uint32_t, uint32_t, uint32_t >;
        std::vector<tile>  tilesvec =  test_simple3::tiles_generate(w, h, 8, 8);
        for (int i = 0; i < 1000; i++) {

            std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
        
            std::vector<BinInfo<test_simple3::triangles_align32>> binnes = test_simple3::main_generate1(v,tilesvec, w, h, 8, 8);
      
            test_simple3::raster_bounds_with_tiles_fp(binnes, buffer.data(), w, h); 
            //test_simple3::raster_bounds_with_tiles(binnes, buffer.data(), w, h);
            std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
            LOGSTREAM << " w:"<< w << " h:" << h <<" " << std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count() << "[miliseconds] \n ";
    
        }
        FILENAME << "test_simple3_raster_bounds_with_tiles_fp";
        FILENAME_CHRONO << "chrono_" << FILENAME.str();
        
    
    }

    std::ofstream outfile; 
    outfile.open("chrono.txt", std::ios_base::app); // append instead of overwrite

    outfile << LOGSTREAM.str() << "\n";
    outfile.close();
    const  int size = zbuffer.size();
    std::vector<std::uint8_t> zui8buffer;
    for (float zdepth : zbuffer) {
        if (zdepth == f) {
            zui8buffer.push_back((std::uint8_t)0);
        }
        else {
            zui8buffer.push_back((std::uint8_t)(zdepth *  255.0f));
        }

    }
    stbi_write_png("img_sin_aliasing.png", w,h, ch,buffer.data(), w*ch );
    std::cout << " " << "\n";
     
    std::cout << " " << "\n";
}

int main()
{

      if(1) {
           auto& outstream = std::cout;

           auto support_message = [&outstream](std::string isa_feature, bool is_supported) {
               outstream << isa_feature << (is_supported ? " supported" : " not supported") << std::endl;
           };

           std::cout << InstructionSet::Vendor() << std::endl;
           std::cout << InstructionSet::Brand() << std::endl;

           support_message("3DNOW", InstructionSet::_3DNOW());
           support_message("3DNOWEXT", InstructionSet::_3DNOWEXT());
           support_message("ABM", InstructionSet::ABM());
           support_message("ADX", InstructionSet::ADX());
           support_message("AES", InstructionSet::AES());
           support_message("AVX", InstructionSet::AVX());
           support_message("AVX2", InstructionSet::AVX2());
           support_message("AVX512CD", InstructionSet::AVX512CD());
           support_message("AVX512ER", InstructionSet::AVX512ER());
           support_message("AVX512F", InstructionSet::AVX512F());
           support_message("AVX512PF", InstructionSet::AVX512PF());
           support_message("BMI1", InstructionSet::BMI1());
           support_message("BMI2", InstructionSet::BMI2());
           support_message("CLFSH", InstructionSet::CLFSH());
           support_message("CMPXCHG16B", InstructionSet::CMPXCHG16B());
           support_message("CX8", InstructionSet::CX8());
           support_message("ERMS", InstructionSet::ERMS());
           support_message("F16C", InstructionSet::F16C());
           support_message("FMA", InstructionSet::FMA());
           support_message("FSGSBASE", InstructionSet::FSGSBASE());
           support_message("FXSR", InstructionSet::FXSR());
           support_message("HLE", InstructionSet::HLE());
           support_message("INVPCID", InstructionSet::INVPCID());
           support_message("LAHF", InstructionSet::LAHF());
           support_message("LZCNT", InstructionSet::LZCNT());
           support_message("MMX", InstructionSet::MMX());
           support_message("MMXEXT", InstructionSet::MMXEXT());
           support_message("MONITOR", InstructionSet::MONITOR());
           support_message("MOVBE", InstructionSet::MOVBE());
           support_message("MSR", InstructionSet::MSR());
           support_message("OSXSAVE", InstructionSet::OSXSAVE());
           support_message("PCLMULQDQ", InstructionSet::PCLMULQDQ());
           support_message("POPCNT", InstructionSet::POPCNT());
           support_message("PREFETCHWT1", InstructionSet::PREFETCHWT1());
           support_message("RDRAND", InstructionSet::RDRAND());
           support_message("RDSEED", InstructionSet::RDSEED());
           support_message("RDTSCP", InstructionSet::RDTSCP());
           support_message("RTM", InstructionSet::RTM());
           support_message("SEP", InstructionSet::SEP());
           support_message("SHA", InstructionSet::SHA());
           support_message("SSE", InstructionSet::SSE());
           support_message("SSE2", InstructionSet::SSE2());
           support_message("SSE3", InstructionSet::SSE3());
           support_message("SSE4.1", InstructionSet::SSE41());
           support_message("SSE4.2", InstructionSet::SSE42());
           support_message("SSE4a", InstructionSet::SSE4a());
           support_message("SSSE3", InstructionSet::SSSE3());
           support_message("SYSCALL", InstructionSet::SYSCALL());
           support_message("TBM", InstructionSet::TBM());
           support_message("XOP", InstructionSet::XOP());
           support_message("XSAVE", InstructionSet::XSAVE());
       }
      static const std::size_t h = 512;
      static const std::size_t w =  512;
      uint8_t nchannels = 3;
      alignas(16) uint8_t buffer_out[w*h +8];
       test_simple4_asm::themost_simple_version_asm( buffer_out , w, h );
      stbi_write_png("img_sin_aliasing.png",  w, h ,1,buffer_out, w);
     
    return 1;
  
    
 
 //  {
 //      glm::mat4 A4x4(
 //          glm::vec4(1, 2, 1,1), //col
 //          glm::vec4(1, 2, 1, 1),
 //          glm::vec4(1, 1, 1, 1),
 //          glm::vec4(1, 1, 1, 1)
 //      );
 //      glm::perspectiveLH(45.0f, 4.0f / 3.0f, 0.1f, 100.f);
 //      glm::vec4 col = glm::column(A4x4, 0);
 //      glm::mat4 B4x4(
 //          glm::vec4(1, 2, 3, 4),
 //          glm::vec4(1, 1, 1, 1),
 //          glm::vec4(1, 1, 1, 1),
 //          glm::vec4(1, 1, 1, 1)
 //      );
 //      glm::mat4 C4x4 = A4x4 * B4x4;
 //      glm::column(C4x4, 0);
 //      
 //    
 //      
 //      alignas(32)  double trtest[16] = {
 //          // rows0  //row1 // 
 //          2.f,2.f, 3.f ,4.f,//col
 //          1.f,1.f, 1.f ,1.f,
 //          1.f,1.f, 1.f ,1.f,
 //          1.f,1.f, 1.f ,1.f ,
 //      };
 //      double tr = 0.0;
 //    /*  ex_mat4x4_trace_pd(trtest, &tr);
 //      ex_mat4x4_transpose_pd(trtest, trtest);
 //      ex_mat4x4_trace_pd(trtest, &tr);*/
 //      std::cout << "Hello World!\n";
 //  }
 //   {
 //       alignas(32)  double  matrix_column[4][4] = {
 //           {1.f,5.f, 9.f ,13.f},
 //           {2.f,6.f, 10.f ,14.f},
 //           {3.f,7.f, 11.f ,15.f},
 //           {4.f,8.f, 12.f ,16.f},
 //       };
 //       alignas(32) double matrix_res[4][4];
 ////        ex_mat4x4_transpose_pd(*matrix_column, *matrix_res);
 //       std::cout << "Hello World!\n";
 //   }
 //   {
 //      /* alignas(32)  double  matrix_column[4][4] = {
 //             {1.f,5.f, 9.f ,13.f},
 //             {2.f,6.f, 10.f ,14.f},
 //              {3.f,7.f, 11.f ,15.f},
 //               {2.f,6.f, 10.f ,14.f},
 //       };*/
 //       alignas(32)  double  matrix_column[4][4] = {
 //             {1.f,1.f, 1.f ,1.f}, //col
 //             {1.f,2.f, 1.f ,1.f},
 //              {1.f,1.f, 3.f ,1.f},
 //               {1.f,1.f, 1.f ,4.f},
 //       };
 //       alignas(32) double  vec[4] = { 1.f,1.f, 1.f ,1.f };
 //       alignas(32) double  vecres[4];
 // //      int res = ex_mat4x4_vec_pd(*matrix_column, vec, vecres);
 //      std::cout << "Hello World!\n";
 //   }
 //   {
 //       alignas(16) float  matrix_column[4][4] = {
 //        {1.f,5.f, 9.f ,13.f},
 //           {2.f,6.f, 10.f ,14.f},
 //            {3.f,7.f, 11.f ,15.f},
 //             {4.f,8.f, 12.f ,16.f},

 //       };
 //       alignas(16) float  vec[4] = { 1.f,1.f, 1.f ,1.f };
 //       alignas(16) float  vecres[4];
 //       alignas(16) float  matrix_res[4][4];
 //  //       ex_mat4x4_transpose(*matrix_column, *matrix_res);
 //     //  ex_mat4x4_vec(*matrix_column, vec, vecres);
 //       std::cout << "Hello World!\n";
 //   }
   /* ma�ana lo mismo, pero con 256... , para esto tengo que transformar{ 1.f,5.f, 9.f ,13.f } en double !*/
     
   /* alignas(32) uint8_t  rgbs[32] = {
        
         0,0,0,1, 1,1,1,1, 0,0,0,1, 1,1,1,1,
         0,0,0,1, 1,1,1,1, 0,0,0,1, 1,1,1,1,
 
    };
    uint8_t  maxmin[32];
   
    modernx86_64_cha10_05_minmax(rgbs, maxmin);
    std::cout << "Hello World!\n";*/
   /*
    alignas(32) double A[16] = { 1,2,3,4,5,6,7,8,   9,10,11, 12,13, 14, 15, 16 };
    alignas(32) double B[16] = { 1,2,3,4,5,6,7,8,   9,10,11, 12,13, 14, 15, 16 };*/
    //modernx86_64_cha9_05_transpose(A,B, 16);
    /*alignas(16) uint8_t ptr [128] ={  1,2,3,4,5,6,7,8,   9,10,11, 12,13, 14, 15, 16 , 17,18,19,20,21,22,23,24, 25, 26, 26, 28, 29, 30, 31, 32 ,33,34, 35, 36,37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50 , 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63,64,
    
     1,2,3,4,5,6,7,8,   9,10,11, 12,13, 14, 15, 16 , 17,18,19,20,21,22,23,24, 25, 26, 26, 28, 29, 30, 31, 32 ,33,34, 35, 36,37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50 , 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63,64 };
    alignas(16) float fptr[128];
    alignas(16)  uint8_t ui8ptr[128];
   const alignas(16)   std::vector<uint8_t> ui8v(256, 2);
    alignas(16)   std::vector<uint32_t> ui8vhistogram(256, 0);

    const alignas(16)   std::vector<float_t> f32v(32, 1.0f);*/
    /*alignas(32)   std::vector<float> frs(8, 1.f);
    alignas(32)   std::vector<float> sa(8, 0.f);
    float* ptr = frs.data();
    for (size_t i = 0; i < 10; i++)
    {
        modernx86_64_cha9_02_calcsphere(ptr, sa.data());
    }*/
    
    //modernx86_64_cha7_histogram(ui8v.data(), ui8vhistogram.data());
    /*modernx86_64_cha7_convertf32tou8(f32v.data(), ui8v.data(), ui8v.size());*/
    
    //modernx86_64_cha7_convertu8tof32(ptr, fptr, 32);
   /* double res[4] = { 0.0,0.0 };

    modernx86_64_cha6_calc_min(ptr, fptr, res);*/
    /*modernx86_64_cha7_calc_uint8_to_f32(ptr, fptr);*/
   
    //modernx86_64_cha7_calc_mean_img(ptr, 128);
    /*alignas(16) uint64_t y[8];
    alignas(16) uint16_t x[16] = { 1,2,3,4,5,6,7,8,   9,10,11, 12,13, 14, 15, 16 };
    modernx86_64_cha7_add_sub(x, y);*/

    
  /* alignas(16) float y[16];
   alignas(16) const float x[8] = { 1.f, 2.f, 3.f, 4.f, 5.f, 6.f, 7.f, 8.f  };
  
   alignas(16) const float xx[4][4] = { {1, 2, 3, 4},{ 11, 14, 16, 10},{ 24, 21, 27, 29 },{31, 34, 38, 33 } };
   alignas(16) const float yy[4][4] = { {1, 2, 3, 4},{ 11, 14, 16, 10},{ 24, 21, 27, 29 },{31, 34, 38, 33 } };
   alignas(16)  float res[4][4];
   modernx86_64_cha6_packed_mult_mat4_mat4(*xx, *yy, *res);*/
  //  modernx86_64_cha6_packed_transpose(y, *xx,8);
   
    /*
    int ar[3] = { 1,2,5 };
    int ar1[3] = { 20,30,40 };
    int ar2[3] = { 0,0,0 };
    long long  lar2[3];
    int matrix[4][4] = { {1,0,0,0},{0 ,1,0,0}, {0,0,1,0}, {0,0,0,1} };
    long long matrixll[4][4] = { {0,0,0,0},{0 ,0,0,0}, {0,0,0,0}, {0,0,0,0} };
    double list[4] = { 231.0,1.0,2.0,3.0 };
    double rest[4] = { 0,0,0,0 };
    float f;
     
    int rax =
        modernx86_64_cha5_stack_ptrs(1.f,   &f);*/
   //  modernx86_64_cha5_stack(11,2,3,4,5,6);
   //  modernx86_64_cha5_convert_calculate_array(list, rest);
  /*  Cobj c;
    callmeobjptr_return(&c);*/
   /* loopandbranches();*/
   //  macro_subroutines_args(1,2,3,4);
    //macro_subroutines_args_arry(ar);
   /* macro_subroutines_args_arry_1(ar, 3);*/
    //macro_subroutines_args_arry_3_args(ar, ar1,ar2, 3);
   /* int x[3] = { 1,2,5 };
    int y[3];
  
    int res = macro_subroutines_args_reverse_array( y, x,3);*/
    // modernx86_64_cha2_calc_array_sum(ar, 3);
   //  modernx86_64_cha2_calc_array_values(lar2, ar, 3, 3);
    // modernx86_64_cha2_calc_matrix_square(*matrixll, *matrix, 4,4);
    /*char  chrs[] = "hooooola";
    int rax =
    modernx86_64_cha2_count_chars(chrs, 'o');*/
  /*  double res;
    double rax = 
     modernx86_64_cha5_convert_calculate_dist_d(1.0,1.0 ,12, &res);*/
 
   /* bool * ptr0 = reinterpret_cast<bool*>(&res);
    bool* ptr1 = reinterpret_cast<bool*>(&res)+1;
    bool* ptr2 = reinterpret_cast<bool*>(&res) + 2;
    bool* ptr3 = reinterpret_cast<bool*>(&res) + 3;
    bool* ptr4 = reinterpret_cast<bool*>(&res) + 4;
    bool* ptr5  = reinterpret_cast<bool*>(&res) + 5;
    bool* ptr6 = reinterpret_cast<bool*>(&res) + 6;*/
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file

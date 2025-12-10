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

#include "asm_raster.h"
 
 
namespace test_simple4_asm { 
	
	void  main_test_simple4_asm(){
	 
		using al = test_simple2::bound2f;
		using test_simple2::triangle;
		triangle tr0{ {1,2,3,4},{5,6,7,8},{9,10,11,12}};
		triangle tr1{{1,2,3,4},{5,6,7,8},{9,10,11,12}};
		triangle tr2{ {1,2,3,4},{5,6,7,8},{9,10,11,12}};
		triangle tr3{{1,2,3,4},{5,6,7,8},{9,10,11,12}};
		/*triangle_aos<float> tra{ {tr0,tr1,tr2,tr3,} };*/
		 
		  

		{
			triangle_aos_t<float,   Tag4> a{ {tr0,tr1,tr2,tr3,} };
		}
 
		{
			/*
			  float w0 = funEdge(raster_triagle[1], raster_triagle[2], p);
        return (p.x - a.x) * (b.y - a.y) - (p.y - a.y) * (b.x - a.x);
			*/
			/*triangle tr0{ {1,2,3,4},{5,6,7,8},{9,10,11,12}};
			triangle tr1{{1,2,3,4},{5,6,7,8},{9,10,11,12}};
			triangle tr2{ {1,2,3,4},{5,6,7,8},{9,10,11,12}};
			triangle tr3{{1,2,3,4},{5,6,7,8},{9,10,11,12}};
			triangle_aos_t<float,   Tag4> a{ {tr0,tr1,tr2,tr3,} };
			float ff = 10.0f;*/
		// 	add_offset_triangle_ps(a.get_v0x(), a.get_v1x(), a.get_v2x(), &ff);
			
			float ff1 = 12.0f;
		}
		if(0){ 
			// fun_edge_ps uses 128 bits long ;
			// the method for gather 4 triangles uses constructor with template dispach Tag4
			 // the return is a boolean : 0 means p is triangle, and -nan the point is not inside triangle.
			// the area method is similar. but return a float arr[4], where each component return the area positive or negative from each of them
			alignas(16) float p[8] = { 3.14f,3.14f,3.14f,1,2,2,2,2 };
			triangle t{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{-5.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1}  };
			float area = test_simple2::funEdge(t[0],t[2], t[1]);
			triangle tr0{ 
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{-5.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} };
			triangle tr1{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{-5.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1}};
			triangle tr2{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{-5.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} };
			triangle tr3{ 
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{-5.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1}};
			triangle_aos_t<float, Tag4> a{ {tr0,tr1,tr2,tr3,} };
			alignas(16) float pout[4] = { 0,0,0,0 };
			 
			fun_edge_128_ps(pout, a.get_v0x(),a.get_v0y(), a.get_v2x(), a.get_v2y(), a.get_v1x(), a.get_v1y());
			alignas(16) float pout_area[4] = { 0,0,0,0 };
			fun_area_128_ps(pout_area, a.get_v0x(),a.get_v0y(), a.get_v2x(), a.get_v2y(), a.get_v1x(), a.get_v1y());
			 //return;
		}

		if(0){
			// fun_edge_ps uses 128 bits long ;
			// the method for gather 4 triangles uses constructor with template dispach Tag4
			// the return is a boolean : 0 means p is triangle, and -nan the point is not inside triangle.
			// the area method is similar. but return a float arr[4], where each component return the area positive or negative from each of them
			triangle t{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{-5.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1}
			};
			 
			triangle tr0{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr1{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr2{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr3{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr4{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr5{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr6{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr7{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle_aos_t<float, Tag8> a{ {tr0,tr1,tr2,tr3,tr4,tr5,tr6,tr7} };
		

			/*	 extern "C" float  g_max_f = std::numeric_limits<float>::min();
			 extern "C" float  g_min_f = std::numeric_limits<float>::max();
			  tengo que hacer estos methods*/
			alignas(32) float px[8] = { 110,110,110,110,  110,110,110,110 };
			alignas(32) float py[8] = {  110,110,110,110,  110,110,110,110 };
			glm::vec4 p{ 110.0f , 110.0,0,0};
			triangle tt{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			alignas(32) float area_w_02_255[8] = { 0,0,0,0,  0,0,0,0 };
			alignas(32) float area_w_21_255[8] = { 0,0,0,0,  0,0,0,0 };
			alignas(32) float area_w_10_255[8] = { 0,0,0,0,  0,0,0,0 };
			alignas(32) float area_w_all_255[8] = { 0,0,0,0,  0,0,0,0 };
			float area_w_02  =  test_simple2::funEdge(tt[0], tt[2], p);
			float area_w_21 =  test_simple2::funEdge(tt[2], tt[1], p);
			float area_w_10 =  test_simple2::funEdge(tt[1], tt[0], p); 
	 		fun_edge_256_ps(area_w_02_255, a.get_v0x(),a.get_v0y(), a.get_v2x(), a.get_v2y(), px, py );
			fun_edge_256_ps(area_w_21_255, a.get_v2x(),a.get_v2y(), a.get_v1x(), a.get_v1y(), px, py );
	 		fun_edge_256_ps(area_w_10_255, a.get_v1x(),a.get_v1y(), a.get_v0x(), a.get_v0y(), px, py );
			
			  alignas(32)float pout_area[4] = { 0,0,0,0 };
			fun_area_256_ps(pout_area, a.get_v0x(),a.get_v0y(), a.get_v2x(), a.get_v2y(), a.get_v1x(), a.get_v1y());/**/
			 //mira el cuaderno hay ideas!
			return;
		}  
		if(0){


			triangle tr0{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr1{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr2{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr3{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr4{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr5{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr6{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			triangle tr7{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			/*

			v[0].v0[0],v[1].v0[0],v[2].v0[0],v[3].v0[0],   v[4].v0[0],v[5].v0[0],v[6].v0[0],v[7].v0[0],
			v[0].v0[1],v[1].v0[1],v[2].v0[1],v[3].v0[1],   v[4].v0[1],v[5].v0[1],v[6].v0[1],v[7].v0[1],
			v[0].v0[2],v[1].v0[2],v[2].v0[2],v[3].v0[2],   v[4].v0[2],v[5].v0[2],v[6].v0[2],v[7].v0[2],

			v[0].v1[0],v[1].v1[0],v[2].v1[0],v[3].v1[0],   v[4].v1[0],v[5].v1[0],v[6].v1[0],v[7].v1[0],
			v[0].v1[1],v[1].v1[1],v[2].v1[1],v[3].v1[1],   v[4].v1[1],v[5].v1[1],v[6].v1[1],v[7].v1[1],
			v[0].v1[2],v[1].v1[2],v[2].v1[2],v[3].v1[2],   v[4].v1[2],v[5].v1[2],v[6].v1[2],v[7].v1[2],

			v[0].v2[0],v[1].v2[0],v[2].v2[0],v[3].v2[0],   v[4].v2[0],v[5].v2[0],v[6].v2[0],v[7].v2[0],
			v[0].v2[1],v[1].v2[1],v[2].v2[1],v[3].v2[1],   v[4].v2[1],v[5].v2[1],v[6].v2[1],v[7].v2[1],
			v[0].v2[2],v[1].v2[2],v[2].v2[2],v[3].v2[2],   v[4].v2[2],v[5].v2[2],v[6].v2[2],v[7].v2[2],

			(b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
			*/
			glm::vec4 p{ -0.50f , -0.50,0,0};
			triangle tt{
				{-10.0, -10.0,    -1.20,1}, // r 0->1->2 
				{10.0,-10.0,  -1.20,1 },   // g 
				{-10.0,10.0f, -1.20,1} 
			};
			float area =  test_simple2::funEdge(tt[0], tt[2], tt[1]);
			float area_w_02  =  test_simple2::funEdge(tt[0], tt[2], p);
			float area_w_21  =  test_simple2::funEdge(tt[2], tt[1], p);
			float area_w_10  =  test_simple2::funEdge(tt[1], tt[0], p);
			alignas(32) float px[8] = { -0.5, -0.5, -0.5, -0.5,   -0.5, -0.5, -0.5, -0.5 };
			alignas(32) float py[8] = { -0.5, -0.5,- 0.5, -0.5,   -0.5, -0.5, -0.5, -0.5  };
			triangle_aos_t<float, Tag8> a{ {tr0,tr1,tr2,tr3,tr4,tr5,tr6,tr7} };
			alignas(32) float area_w_all_255[24] = {
				1,2,3,4,  5,6,7,8,  // area_w_02_255
				0,0,0,0,  0,0,0,0, // area_w_21_255
				0,0,0,0,  0,0,0,0, // area_w_10_255
			};
			
			alignas(32) uint8_t buffer_out[16];
			alignas(32) float pos[16] = {
				1,2,3,4,  5,6,7,8,  // area_w_02_255
				9,0,0,0,  0,0,0,0, // area_w_21_255{0.00000000, 0.00000000, 0.00000000, 0.00000000, 0.00000000, 0.00000000, 0.00000000, ...}
			};
			PxInfo_256_ps pxs={
				123u,
				123u, 
				 
			};
			alignas(32) float area_w_20_255[8] = { 0,0,0,0,  0,0,0,0 };
			fun_edge_256_ps(area_w_20_255, a.get_v0x(),a.get_v0y(), a.get_v2x(), a.get_v2y(), px, py );
			fun_edge_256_all_ps(area_w_all_255, a._bff.ptr ,px, py);
			uint8_t nchannels = 3;
			alignas(32) float area_w_all_2551[24] = {
				1,2,3,4,  5,6,7,8,  // area_w_02_255
				0,0,0,0,  0,0,0,0, // area_w_21_255
				0,0,0,0,  0,0,0,0, // area_w_10_255
			};
			 fb_store_256_all_ps(buffer_out, area_w_all_255,area_w_all_2551,pxs );
			return;
			
		} 
		if(1){
		triangle tr0{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr1{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr2{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr3{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr4{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr5{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr6{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr7{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		PxInfo_256_ps pxs={
			123u,
			123u, 

		};
		std::size_t h = 32;
		std::size_t w = 32;
		uint8_t nchannels = 3;
		alignas(16) uint8_t buffer_out[64];
		std::memset(buffer_out, 0, sizeof buffer_out);
		alignas(32)  uint8_t* ptr = buffer_out;


		 

		  triangle_aos_t<float, Tag8> a{ {tr0,tr1,tr2,tr3,tr4,tr5,tr6,tr7} };
		  triangle_aos_t<float, Tag8> atag8{  tr0 };
			 
			
			for (std::size_t y = 0; y <  h; y++) {
				std::size_t p = (y * w);
				 
				 
				for (std::size_t x = 0; x < w / 8; x++) {
					std::size_t offset = p + (x * 8);
					alignas(32)  uint8_t* ptr_w = ptr + offset;


				 
					if(0){
						glm::vec4 p{ x + .5 ,y ,0,0};
						triangle tt{
							{0.0, 0.0,    -1.20,1}, // r 0->1->2 
							{8.0,0.0,  -1.20,1 },   // g 
							{0.0,8.0f, -1.20,1} 
						};
						float area =  test_simple2::funEdge(tt[0], tt[2], tt[1]);
						float area_w_02  =  test_simple2::funEdge(tt[0], tt[2], p);
						float area_w_21  =  test_simple2::funEdge(tt[2], tt[1], p);
						float area_w_10  =  test_simple2::funEdge(tt[1], tt[0], p);
					}






					alignas(32) float area_w_all_raster [8] = {
						0,0,0,0,  0,0,0,0,  // area_w_02_255
					 
					};
					alignas(32) float px[8] = { x + 0.5, x+ 1.5,x+2.5,   x+3.5,   x+4.5, x+5.5, x+6.5,x+7.5  };
					alignas(32) float py[8] = { y,y,y,y, y,y,y,y  };
					alignas(32) float area_w_all_255[24] = {
						0,0,0,0,  0,0,0,0,  // area_w_02_255
						0,0,0,0,  0,0,0,0, // area_w_21_255
						0,0,0,0,  0,0,0,0, // area_w_10_255
					};
					
					fun_edge_256_all_areas_ps(area_w_all_255, area_w_all_raster, atag8._bff.ptr, px, py);
				 	// fun_edge_256_all_areas_ps(area_w_all_255, area_w_all_raster, a._bff.ptr, px, py);
					//fun_edge_256_all_ps(area_w_all_255, a._bff.ptr ,px, py);
				   fb_store_256_all_ps(ptr_w , area_w_all_255,area_w_all_raster,pxs );
				}
			}
			 
			 
			
		}
		  
		//stbi_write_png("img_sin_aliasing.png", w,h, ch,buffer.data(), w*ch );
	 
	}
	void themost_simple_version_asm( uint8_t * buffer_out, std::size_t w, std::size_t h) {
		using al = test_simple2::bound2f;
		using test_simple2::triangle;
		triangle tr0{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr1{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr2{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr3{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr4{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr5{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr6{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		triangle tr7{
			{0.0, 0.0,    -1.20,1}, // r 0->1->2 
			{8.0,0.0,  -1.20,1 },   // g 
			{0.0,8.0f, -1.20,1} 
		};
		PxInfo_256_ps pxs={
			123u,
			123u, 

		};
	
		 
		
		std::memset(buffer_out, 0, sizeof buffer_out);
		alignas(16)  uint8_t* ptr = buffer_out;
		int nchannels = 3;


		triangle tr_1{
			{0.0,  +0.0,    -1.20,1}, // r 0->1->2 
			{ w-1,  0.0,  -1.20,1 },   // g 
			{ 0.0,  w-1, -1.20,1} 
		};
		triangle_aos_t<float, Tag8> a{ {tr0,tr1,tr2,tr3,tr4,tr5,tr6,tr7} };
		triangle_aos_t<float, Tag8> atag8{  tr_1 };

		std::size_t nsteps = w / 8;
		for (std::size_t y = 0; y <  h; y++) {
			std::size_t p = (y * w);

			int xx = 0;
			for (std::size_t x = 0; x <nsteps ; x++) {
				std::size_t offset = p + (x * 8);
				alignas(16)  uint8_t* ptr_w = ptr + offset;
				
				// std::cout << xx  << "\n";
				 



				if(1){
					glm::vec4 p{ x   ,y ,0,0};
					triangle tr_1{
						{0.0,  +0.0,    -1.20,1}, // r 0->1->2 
						{ w-1,  0.0,  -1.20,1 },   // g 
						{ 0.0,  w-1, -1.20,1} 
					};
					float area =  test_simple2::funEdge(tr_1[0], tr_1[2],tr_1[1]);
					float area_w_02  =  test_simple2::funEdge(tr_1[0], tr_1[2], p);
					float area_w_21  =  test_simple2::funEdge(tr_1[2], tr_1[1], p);
					float area_w_10  =  test_simple2::funEdge(tr_1[1], tr_1[0], p);
					float a0 = area_w_02 / area;
					float a1 = area_w_21 / area;
					float a2 = area_w_10 / area;
					float a22 = area_w_10 / area;
				}

				alignas(32) float area_w_all_raster [8] = {
					0,0,0,0,  0,0,0,0,  // area_w_02_255

				};
			 	alignas(32) float px[8] = { xx  , xx+ 1 ,xx+2 ,   xx+3 ,   xx+4 , xx+5 , xx+6 ,xx+7   };
			//	alignas(32) float px[8] = { xx + 0.5, xx+ 1.5,xx+2.5,   xx+3.5,   xx+4.5, xx+5.5, xx+6.5,xx+7.5  };
				alignas(32) float py[8] = { y,y,y,y, y,y,y,y  };
				alignas(32) float area_w_all_255[24];
				//	= {
				//	0,0,0,0,  0,0,0,0,  // area_w_02_255
				//	0,0,0,0,  0,0,0,0, // area_w_21_255
				//	0,0,0,0,  0,0,0,0, // area_w_10_255
				//};

				fun_edge_256_all_areas_ps(area_w_all_255, area_w_all_raster, atag8._bff.ptr, px, py);
				// fun_edge_256_all_areas_ps(area_w_all_255, area_w_all_raster, a._bff.ptr, px, py);
				//fun_edge_256_all_ps(area_w_all_255, a._bff.ptr ,px, py);

				fb_store_256_all_ps(ptr_w ,area_w_all_255,area_w_all_raster,pxs );
				xx += 8;
			}
		} 
		
		 



	}  //themost_simple_version_asm
	 
}
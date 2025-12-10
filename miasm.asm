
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

include <constants.asmh>
include <asm_raster.asm>
includelib kernel32.lib
Console equ -11
Keyboard equ -10
MaxBuffer equ 20
STACK_LOCAL_1  equ 24+48
GetStdHandle proto
WriteConsoleA protovbroadcastss
ReadConsoleA proto
ExitProcess proto

.data 
mifloat real4 45.6
number  dw    ?
msg		byte "Hello" 
nbwr    qword ? 
nbar    qword ? 
numbytesread    qword ? 

digito byte "0123456789"
	   byte "ABCDF"
membuffer byte 2 DUP(?)
MaxBuff equ 2 ;MaxBuff == 2;
stdout qword ?
stdin  qword ?
BUFFER_SIZE equ 5
keymsg byte 20 DUP (?) ; 20 bytes 
BufferBytesSource byte "Hello"
BufferBytesDest byte BUFFER_SIZE DUP(?)
;https://nasm.us/doc/nasmdoc3.html#section-3.2.1
;https://sonictk.github.io/asm_tutorial/
;https://nasm.us/doc/nasmdoc3.html#section-3.2.1

;https://codereview.stackexchange.com/questions/101144/simd-matrix-multiplication
;https://lwn.net/Articles/255364/
r4_32po real4 1.0
r4_scat real4 11.0

r8_32po real8 12.0
r8_scat real8 1.0

realarray_src       dq      10 dup (2)
realarray_dst       dq      10 dup (?)
extern g_max_f:real4
extern g_min_f:real4



.const 
align 16
START_MIN_VAL qword 0fffffffffffffffh
			  qword 0fffffffffffffffh
START_MAX_VAL qword 0000000000000000h
			  qword 0000000000000000h
UintToFloat   real4 255.0,255.0,255.0,255.0
MaxUintToFloat   real4 255.0,255.0,255.0,255.0
MinUintToFloat   real4 0.0,0.0,0.0,0.0ex_mat4x4_transpose
TestMinUintToFloat   real4 1.0,2.0,3.0,4.0
f16_8 word 1, 2,3,4,5,6,7,8
i32_4 dword 4,2,3,4 
f32_4 dword 4.0
f32_Pi dword 3.14
f32_3 dword 3.0
f32_zero dword 0.0
byte_16 byte 1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16
byte_16_one byte 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1
 
byte_16_zero  byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
Minbyte_16 byte 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0
Maxbyte_16 byte 255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255
Maxbyte_32 byte   255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255,255
byte_1 dword 1
.code
Offset_M2_32bytes equ 128 
Offset_M3_32bytes equ 256


fun_edge proc
mov rax , 1
ret 
fun_edge endp



; the trace stay in ydes[63:0]
_trace_4x4_pd macro ydest, src
vmovapd ymm0, ymmword ptr[src]
vmovapd ymm1, ymmword ptr[src+32]
vmovapd ymm2, ymmword ptr[src+64]
vmovapd ymm3, ymmword ptr[src+96]
vblendpd ymm4, ymm0, ymm1,00000010b
vblendpd ymm4, ymm4, ymm2,00000100b
vblendpd ymm4, ymm4, ymm3,00001000b
vhaddpd ymm4, ymm4, ymm3
vperm2f128 ymm5, ymm4,ymm4, 00000001b
vaddpd ydest, ymm4, ymm5
endm
;;extern "C" int ex_mat4x4_trace_pd(const double* matrix, double r);
ex_mat4x4_trace_pd proc
_trace_4x4_pd ymm6, rcx
 
vextractf128 xmm0, ymm6, 1
vmovsd real8 ptr[rdx] , xmm0
ret

ex_mat4x4_trace_pd endp


;	mult c00 c01 c02 c03 = a00*b00
;	mira el dibu
;
;the result row is stored i, yrowdest
_cal_row_mult_mat_4x4 macro  yrowdestC, ycolsourceA, ysourceB

vbroadcastsd ymm0, real8  ptr[ycolsourceA]
vbroadcastsd ymm1,real8 ptr[ycolsourceA+8]
vbroadcastsd ymm2,real8 ptr[ycolsourceA+16]
vbroadcastsd ymm3,real8 ptr[ycolsourceA+24]
vmovapd ymm4, ymmword ptr[ysourceB]
vmovapd ymm5, ymmword ptr[ysourceB+32]
vmovapd ymm6, ymmword ptr[ysourceB+64]
vmovapd ymm7, ymmword ptr[ysourceB+96]
vmulpd  ymm4, ymm0, ymm4
vmulpd  ymm5, ymm1, ymm5
vmulpd  ymm6, ymm2, ymm6
vmulpd  ymm7, ymm3, ymm7
vaddpd  ymm5, ymm4, ymm5
vaddpd  ymm7, ymm7, ymm6
vaddpd  yrowdestC, ymm7, ymm5

endm

ex_mat4x4_mul_pd proc
 
_cal_row_mult_mat_4x4 ymm8, rcx, rdx
_cal_row_mult_mat_4x4 ymm9, rcx+32, rdx
_cal_row_mult_mat_4x4 ymm10, rcx+64, rdx
_cal_row_mult_mat_4x4 ymm11, rcx+96, rdx
;save in r8
vmovapd ymmword ptr [r8]	, ymm8
vmovapd ymmword ptr [r8+32]	, ymm9
vmovapd ymmword ptr [r8+64]	, ymm10
vmovapd ymmword ptr [r8+96]	, ymm11


ret

ex_mat4x4_mul_pd endp

ex_mat4x4_inverse_pd_1 proc 

 




vbroadcastsd ymm0, real8  ptr[rcx]
vbroadcastsd ymm1,real8 ptr[rcx+8]
vbroadcastsd ymm2,real8 ptr[rcx+16]
vbroadcastsd ymm3,real8 ptr[rcx+24]
vmovapd ymm4, ymmword ptr[rdx]
vmovapd ymm5, ymmword ptr[rdx+32]
vmovapd ymm6, ymmword ptr[rdx+64]
vmovapd ymm7, ymmword ptr[rdx+96]
vmulpd  ymm4, ymm0, ymm4
vmulpd  ymm5, ymm1, ymm5
vmulpd  ymm6, ymm2, ymm6
vmulpd  ymm7, ymm3, ymm7
vaddpd  ymm5, ymm4, ymm5
vaddpd ymm7, ymm7, ymm6
vaddpd  ymm7, ymm7, ymm5
;_trace_4x4_pd ymm5, rcx
ret

ex_mat4x4_inverse_pd_1 endp










;extern "C" int ex_mat4x4_vec_pd(const double* matrix, const double* v4, float* vres);
;vperm2f128   ymm8, ymm6, ymm6,00h
;vblendpd ymm8, ymm4, ymm8,00001100b
_mixed_and_offset macro ydest , ysrcTop0, ysrcBottom1
vperm2f128   ydest, ysrcBottom1, ysrcBottom1,00h
vblendpd ydest, ysrcTop0,ydest,00001100b
endm

_offset_and_mixed_hight_part macro ydest , ysrcTop0, ysrcBottom1
vperm2f128    ydest, ysrcTop0, ysrcTop0, 00010001b
vblendpd	  ydest , ydest, ysrcBottom1 ,00001100b
endm

ex_mat4x4_transpose_pd proc

test rcx, 1fh
	jnz Done
	test rdx , 1fh
	jnz Done

	 



vmovapd ymm0, ymmword ptr [rcx];
vmovapd ymm1, ymmword ptr [rcx+32];
vmovapd ymm2, ymmword ptr [rcx+64];
vmovapd ymm3, ymmword ptr [rcx+96];
vunpcklpd  ymm4, ymm0, ymm1
vunpckhpd  ymm5, ymm0, ymm1
vunpcklpd  ymm6, ymm2, ymm3
vunpckhpd  ymm7, ymm2, ymm3
;vperm2f128   ymm8, ymm6, ymm6,00h
;vblendpd ymm8, ymm4, ymm8,00001100b
_mixed_and_offset ymm8, ymm4, ymm6
_mixed_and_offset ymm9, ymm5, ymm7
_offset_and_mixed_hight_part ymm10, ymm4,ymm6
_offset_and_mixed_hight_part ymm11, ymm5,ymm7
 vmovapd  ymmword ptr [rdx], ymm8
vmovapd  ymmword ptr [rdx+32], ymm9
vmovapd  ymmword ptr [rdx+64], ymm10
vmovapd  ymmword ptr [rdx+96], ymm11

	mov rax  ,  1
	ret
Done:
mov rax  ,  -1
	ret
ex_mat4x4_transpose_pd endp
ex_mat4x4_vec_pd proc

test rcx, 1fh
	jnz Done
	test rdx , 1fh
	jnz Done
vmovapd ymm0, ymmword ptr [rcx];
vmovapd ymm1, ymmword ptr [rcx+32];
vmovapd ymm2, ymmword ptr [rcx+64];
vmovapd ymm3, ymmword ptr [rcx+96];
vbroadcastsd ymm4, qword ptr[rdx];
vbroadcastsd ymm5, qword ptr[rdx+8];
vbroadcastsd ymm6, qword ptr[rdx+16];
vbroadcastsd ymm7, qword ptr[rdx+24];
vmulpd ymm0, ymm0,ymm4
vmulpd ymm1, ymm1,ymm5
vmulpd ymm2, ymm2,ymm6
vmulpd ymm3, ymm3,ymm7
vaddpd ymm0 , ymm0, ymm1
vaddpd ymm1 , ymm2, ymm3
vaddpd ymm0 , ymm0, ymm1
vmovapd ymmword ptr [r8] , ymm0
mov rax  ,  1
ret 
Done:
mov rax  ,  -1
ret
ex_mat4x4_vec_pd endp
;extern "C" int ex_mat4x4_transpose(const float* matrix);
ex_mat4x4_transpose proc

vmovaps xmm0 , xmmword ptr[rcx] ;colum0
vmovaps xmm1 , xmmword ptr[rcx+16];colum1
vmovaps xmm2 , xmmword ptr[rcx+32]
vmovaps xmm3 , xmmword ptr[rcx+48]
vunpcklps xmm4, xmm0, xmm1
vunpckhps xmm5, xmm0, xmm1
vunpcklps xmm6, xmm2, xmm3
vunpckhps xmm7, xmm2, xmm3
vmovlhps xmm0, xmm4, xmm6
vmovhlps xmm1, xmm4, xmm6
vmovlhps xmm2, xmm5, xmm7
vmovhlps xmm3, xmm5, xmm7
vmovaps xmmword ptr[rdx],xmm0   ;colum0
vmovaps  xmmword ptr[rdx+16],xmm1;colum1
vmovaps xmmword ptr[rdx+32],xmm2
vmovaps xmmword ptr[rdx+48],xmm3
ret
ex_mat4x4_transpose endp

ex_mat4x4_vec proc
vmovaps xmm0 , xmmword ptr[rcx] ;colum0
vmovaps xmm1 , xmmword ptr[rcx+16]
vmovaps xmm2 , xmmword ptr[rcx+32]
vmovaps xmm3 , xmmword ptr[rcx+48]
vbroadcastss xmm4,  dword ptr [rdx]
vbroadcastss xmm5,  dword ptr [rdx+4]
vbroadcastss xmm6,  dword ptr [rdx+8]
vbroadcastss xmm7,  dword ptr [rdx+12]
vmulps xmm0 , xmm4 , xmm0
vmulps xmm1 , xmm5 , xmm1
vmulps xmm2 , xmm6 , xmm2
vmulps xmm3 , xmm7 , xmm3
vaddps xmm0, xmm1, xmm0
vaddps xmm1, xmm2, xmm3
vaddps xmm0, xmm1, xmm0
vmovaps xmmword ptr[r8], xmm0


ret 
ex_mat4x4_vec endp

modernx86_64_cha10_05_minmax proc

	 
	ret
modernx86_64_cha10_05_minmax endp

_mult_mat_row macro  rorgA,rorgB, rdest

	 vmovapd ymm0, ymmword ptr [rorgB]
	 vmovapd ymm1, ymmword ptr [rorgB+32]
	 vmovapd ymm2, ymmword ptr [rorgB+64]
	 vmovapd ymm3, ymmword ptr [rorgB+96]
	 ;;broadcast a00, a01...
	 VBROADCASTSD ymm4, real8  ptr[rorgA]
	 VBROADCASTSD ymm5, real8 ptr[rorgA+8]
	 VBROADCASTSD ymm6, real8  ptr[rorgA+16]
	 VBROADCASTSD ymm7, real8 ptr[rorgB+24]
	 vmulpd ymm4, ymm4, ymm0;
 vmulpd ymm5, ymm5, ymm1;
 vmulpd ymm6, ymm6, ymm2;
 vmulpd ymm7, ymm7, ymm3;
 vaddpd ymm5, ymm4, ymm5
 vaddpd ymm7, ymm7, ymm6
 vaddpd ymm4, ymm7, ymm5
 vmovapd [rdest],ymm4
endm
;extern "C" int modernx86_64_cha9_05_transpose(const double* xx, const double* yy, int);
 modernx86_64_cha9_05_transpose proc

 and rsp,0fffffe0h;   esto sirve para alinear es ~(alingsize-1) por ejemplo => ~(32-1) = e0h!
 test rsp, 1fh
 jnz Done
  
 sub rsp, 416 ;  desplazo rsp a 416. a partir de aqui buscare y usare esta memoria usando rsp + Offset

 ;lea r8, [rsp+Offset_M2_32bytes]
 ;_mult_mat_row rdx, rcx, r8
 vmovapd ymm0, ymmword ptr [rdx]
 vmovapd ymm1, ymmword ptr [rdx]
 vmovapd ymmword ptr[rsp +Offset_M2_32bytes ], ymm0
 vmovapd ymmword ptr[rsp +Offset_M2_32bytes +32 ], ymm0
 vmovapd ymmword ptr[rsp +Offset_M2_32bytes +64 ], ymm0
 vmovapd ymmword ptr[rsp +Offset_M2_32bytes +96], ymm0

 vmovapd   ymm3,ymmword ptr[rsp +Offset_M2_32bytes]
 vmovapd ymm4,  ymmword ptr[rsp +Offset_M3_32bytes +32]
  vmovapd   ymm5,ymmword ptr[rsp +Offset_M2_32bytes +32]
 vmovapd ymm6,  ymmword ptr[rsp +Offset_M3_32bytes +32 ]
 add rsp, 416
  
 vmovaps ymm0, ymmword ptr[rcx ] 
 vmovaps ymm1, ymmword ptr[rcx +32] 
 vbroadcastss ymm2, [f32_zero]
 vblendps  ymm3 , ymm0,ymm1, 00000001b
 vunpcklpd ymm3, ymm0,ymm1
 vunpckhpd ymm4, ymm0,ymm1
 vblendps  ymm5 , ymm3,ymm4, 00000000b
 vperm2f128 ymm3, ymm1, ymm0, 00100000b
 vperm2f128 ymm4, ymm1, ymm0, 00000000b
 Done:
 ret
 modernx86_64_cha9_05_transpose endp
;extern "C" int modernx86_64_cha9_04_coef(const double* xx, const double* yy,int);
modernx86_64_cha9_04_coef proc
	or r8, r8
	jz Done
	test rcx, 1fh
	jnz Done
	test rdx , 1fh
	jnz Done
	 
	mov r10, 0

LP:
	vmovapd ymm0, ymmword ptr[rcx+r10] 
	vmovapd ymm1, ymmword ptr[rcx+r10]
	vaddpd ymm3, ymm3, ymm0 ;sum(x)
	vaddpd ymm4, ymm4, ymm1 ;sum(y)
	vmulpd ymm2, ymm0, ymm1
	vaddpd ymm7, ymm7, ymm2 ;// sum(x*y)
	vmulpd ymm0, ymm0, ymm0 ;// x*x
	vmulpd ymm1, ymm1, ymm1 ;//y*y
	vaddpd ymm5, ymm5, ymm0 ; sum(x*x)
	vaddpd ymm6, ymm6, ymm1 ; sum(y*y)

	
	add r10, 32
	sub r8,8
	 
	jnz LP
	vextractf128 xmm0, ymm3, 1
	vaddpd xmm1, xmm0, xmm3
	vhaddpd xmm3, xmm1, xmm1

	vextractf128 xmm0, ymm4, 1
	vaddpd xmm4, xmm0, xmm4
	vhaddpd xmm4, xmm4, xmm4

	vextractf128 xmm0, ymm7,1
	vaddpd xmm1, xmm7, xmm0
	vhaddpd xmm7, xmm1, xmm1
Done: 
ret



modernx86_64_cha9_04_coef endp
;modernx86_64_cha9_02_calcsphere(const float* r, float * data,  );
modernx86_64_cha9_02_calcsphere proc
vbroadcastss ymm0, real4 ptr[f32_4]
vbroadcastss ymm1, real4 ptr[f32_Pi]
vbroadcastss ymm7, real4 ptr[f32_Pi]
vmulps ymm6, ymm0, ymm1 ; 4*pi
vxorps  ymm9,ymm9,ymm9
LP:
vmovdqa ymm0, ymmword ptr[rcx]
;vmovdqa ymm1, ymmword ptr[rcx+32]

vmulps  ymm2, ymm6, ymm0;4*pi*r
vmulps  ymm3, ymm2, ymm0;4*pi*r*r
vcmpps  ymm1, ymm0, ymm9, CMP_LT ; mask radii < 0.0
vmulps  ymm2, ymm3, ymm0 ;4*pi*r*r*r
vdivps  ymm3 , ymm2, ymm7
vmovaps ymmword ptr[rdx], ymm3
vzeroupper
ret
modernx86_64_cha9_02_calcsphere endp

;extern "C" int modernx86_64_cha7_histogram(const uint8_t* data, uint8_t *  histograms);
modernx86_64_cha7_histogram proc
 mov rsi, rcx
 vmovdqa xmm10, xmmword ptr[byte_16_zero]
 test rsi, 0fh
 jnz DONE
 xor eax, eax
 mov rdi, rsi
 mov rcx, 256
 xor r8, r8
 mov r8d , 256
 shr r8d , 5 ;// 256/32
LP:
 vmovdqa xmm0, xmmword ptr[rsi]
 vmovdqa xmm1, xmmword ptr[rsi+16]
  
 vpunpcklbw xmm3, xmm0, xmm10
 vpunpckhbw xmm4, xmm0, xmm10
 vpextrw rax , xmm3, 0
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 1
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 2
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 3
 add dword ptr[rdx+4*rax], 1

 vpextrw rax , xmm3, 4
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 5
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 6
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 7
 add dword ptr[rdx+4*rax], 1

 vpextrw rax , xmm4, 0
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 1
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 2
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 3
 add dword ptr[rdx+4*rax], 1

 vpextrw rax , xmm4, 4
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 5
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 6
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 7
 add dword ptr[rdx+4*rax], 1


 
 vpunpcklbw xmm3, xmm1, xmm10
 vpunpckhbw xmm4, xmm1, xmm10

 vpextrw rax , xmm3, 0
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 1
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 2
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 3
 add dword ptr[rdx+4*rax], 1

 vpextrw rax , xmm3, 4
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 5
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 6
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm3, 7
 add dword ptr[rdx+4*rax], 1

 vpextrw rax , xmm4, 0
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 1
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 2
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 3
 add dword ptr[rdx+4*rax], 1

 vpextrw rax , xmm4, 4
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 5
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 6
 add dword ptr[rdx+4*rax], 1
 vpextrw rax , xmm4, 7
 add dword ptr[rdx+4*rax], 1

 add rsi, 32
 sub r8d , 1
 jnz LP

 mov r8d , 256
 shr r8d , 5
 LP_REDUC:
 vmovdqa xmm0, xmmword ptr[rdx]
 sub r8d , 1

DONE:
	ret
modernx86_64_cha7_histogram endp
;extern "C" int modernx86_64_cha7_convertf32tou8( float*, uint8_t * ,int);


 modernx86_64_cha7_convertf32tou8 proc
 ;cast from f32->uint8 usando un cast packed single
 ;;y de
  vmovaps xmm0, xmmword ptr[rcx];
  vcvtps2dq xmm0,xmm0
  
  vpackusdw xmm0, xmm0, xmm0
  vpackuswb xmm0, xmm0, xmm0
  ret
 modernx86_64_cha7_convertf32tou8 endp

modernx86_64_cha7_convertu8tof32 proc
	vmovdqa xmm7, xmmword ptr[byte_16_zero]

	
	LP:
	vmovdqa xmm0, xmmword ptr[rcx]
	vpunpcklbw xmm1 , xmm0, xmm7
	vpunpcklwd xmm2 , xmm1, xmm7
	vpunpckhwd xmm3 , xmm1, xmm7
	vcvtdq2ps  xmm2 , xmm2;
	vcvtdq2ps  xmm3 , xmm3;
;		vdivps xmm2, xmm2, [MaxUintToFloat]
;	vdivps xmm3, xmm3, [MaxUintToFloat]
	vmovaps xmmword ptr[rdx], xmm2
	vmovaps xmmword ptr[rdx+16], xmm3
	vpunpckhbw xmm1 , xmm0, xmm7
	vpunpcklwd xmm2, xmm1, xmm7
	vpunpckhwd xmm3, xmm1, xmm7
	vcvtdq2ps  xmm2 , xmm2;
	vcvtdq2ps  xmm3 , xmm3;
;	vdivps xmm2, xmm2, [MaxUintToFloat]
;	vdivps xmm3, xmm3, [MaxUintToFloat]
	vmovaps xmmword ptr[rdx+32], xmm2
	vmovaps xmmword ptr[rdx+48], xmm3
	add rcx, 64
	add rdx, 64
	sub r8, 16
	jnz LP
	ret
modernx86_64_cha7_convertu8tof32 endp
modernx86_64_cha6_calc_min proc

;;
vpxor xmm9, xmm9, xmm9
vmovdqa xmm0 , xmmword ptr [byte_16_one]
vmovdqa xmm10 , xmmword ptr [byte_16]
vpunpcklbw xmm1, xmm0, xmm9
vpunpckhbw xmm2, xmm0, xmm9 
vpaddw xmm0,xmm1, xmm2
vpunpcklwd xmm1, xmm0, xmm9
vpunpckhwd xmm2, xmm0, xmm9
vpaddd xmm1, xmm1, xmm2
;sumo los componenetes de xmm1
vpextrd eax, xmm1, 0
vpextrd edx, xmm1, 1
add eax, edx
vpextrd ecx, xmm1, 2
vpextrd edx, xmm1, 3
add edx, edx
add eax, edx
vcvtsi2sd xmm0, xmm0, rax; de i32->f64
mov rax, 16
vcvtsi2sd xmm1, xmm1, rax; de i32->f64
vdivsd xmm1, xmm0, xmm1;
vmovsd real8 ptr[r8], xmm1
ret
vcvtdq2ps xmm0,xmm1;
vcvtdq2pd xmm1,xmm1;
vmovdqa xmm0 , xmmword ptr [byte_16]
vmovdqa xmm1 , xmmword ptr [byte_16]
vmovdqa xmm2 , xmmword ptr [Minbyte_16]
vmovdqa xmm3 , xmmword ptr [Maxbyte_16]
vpminub xmm4 , xmm0, xmm3
vpmaxub xmm5 , xmm0, xmm2
;hago una reduccion

vpsrldq xmm6, xmm0, 8
vpminub xmm6 , xmm6, xmm0
vpsrldq xmm2, xmm6, 4
vpminub xmm0 , xmm6, xmm2
vpsrldq xmm6, xmm0, 2
vpminub xmm0 , xmm0, xmm6
vpsrldq xmm6, xmm0, 1
vpminub xmm0 , xmm0, xmm6



;mult i32->i64
vmovdqa XMM0, xmmword ptr [i32_4]
vmovdqa XMM1, xmmword ptr [i32_4]
vpmuldq xmm2, xmm0,xmm1
vpsrldq xmm0, xmm0 , 4
vpsrldq xmm1, xmm1 ,4
vpmuldq xmm3, xmm0,xmm1


;mult 16->i32
vmovdqa xmm0, xmmword ptr[f16_8]
vmovdqa xmm1, xmmword ptr[f16_8]
vpmullw xmm2, xmm1, xmm0
vpmulhw xmm3, xmm1, xmm0
vpunpcklwd xmm2, xmm2, xmm3
vpunpckhwd xmm3, xmm2, xmm3

ret
modernx86_64_cha6_calc_min endp
;extern "C" int modernx86_64_cha6_calc_min(const uint8_t*, float*);
 modernx86_64_cha6_calc_min_1 proc
	xor r8, r8
	mov r8, 3
	mov r9, 0
	vpxor xmm7, xmm7, xmm7
	vbroadcastss xmm14, [MaxUintToFloat]
	vbroadcastss xmm15, [MinUintToFloat]
	vbroadcastss xmm12, [MaxUintToFloat]
 LP:
	vmovdqa xmm0, xmmword ptr[rcx+r9]
	vpunpcklbw xmm1, xmm0, xmm7
	vpunpcklwd xmm2, xmm1, xmm7
	vpunpckHwd xmm3, xmm1, xmm7
	vcvtdq2ps xmm2, xmm2
	;vcvtdq2ps xmm3, xmm3
	vminps xmm3 ,xmm2, xmm14
	vminps xmm12, xmm3, xmm12
	;vminps xmm3,xmm3, xmm14
	;vminps xmm12, xmm2, xmm14
	;vminps xmm12, xmm12, xmm14

	
	;vpunpcklbw xmm2, xmm0, xmm7
	add r9, 16
	sub r8, 1
	jnz LP

	
	vshufps xmm13, xmm12, xmm12, 00001110b
	vminps  xmm13, xmm12, xmm13
	vshufps xmm14, xmm13, xmm13, 00001011b
	vminps  xmm14, xmm13, xmm14
	vshufps xmm14, xmm14, xmm14 , 00000000b
	vmovdqa xmmword ptr[rdx ] , xmm14
	ret 
 modernx86_64_cha6_calc_min_1 endp
;extern "C" int modernx86_64_cha7_calc_uint8_to_f32(const uint8_t*, float *);
modernx86_64_cha7_calc_uint8_to_f32 proc
	vmovaps xmm6 , xmmword ptr[UintToFloat]
	vpxor xmm7, xmm7,xmm7
	vmovdqa xmm0, xmmword ptr[rcx]
	vmovdqa  xmm1, xmmword ptr[rcx+16]
	
	vpunpcklbw xmm2 , xmm0, xmm7
	vpunpckhbw xmm3 , xmm0, xmm7
	vpunpcklwd xmm8 , xmm2, xmm7
	vpunpckhwd xmm9 , xmm2, xmm7
	vpunpcklwd xmm10 , xmm3, xmm7
	vpunpckhwd xmm11 , xmm3, xmm7

	
	vpunpcklbw xmm2 , xmm1, xmm7
	vpunpckhbw xmm3 , xmm1, xmm7
	vpunpcklwd xmm12 , xmm2, xmm7
	vpunpckhwd xmm13 , xmm2, xmm7
	vpunpcklwd xmm14 , xmm3, xmm7
	vpunpckhwd xmm15 , xmm3, xmm7

	vcvtdq2ps xmm8, xmm8
	vcvtdq2ps xmm9, xmm9
	vcvtdq2ps xmm10, xmm10
	vcvtdq2ps xmm11, xmm11
	vcvtdq2ps xmm12, xmm12
	vcvtdq2ps xmm13, xmm13
	vcvtdq2ps xmm14, xmm14
	vcvtdq2ps xmm15, xmm15


	vdivps xmm0, xmm8, xmm6
	vdivps xmm1, xmm9, xmm6
	vdivps xmm2, xmm10, xmm6
	vdivps xmm3, xmm11, xmm6
	vmovaps xmmword ptr[rdx], xmm0;
	vmovaps xmmword ptr[rdx+16], xmm1;
	vmovaps xmmword ptr[rdx+32], xmm2;
	vmovaps xmmword ptr[rdx+48], xmm3;
	vdivps xmm0, xmm12, xmm6
	vdivps xmm1, xmm13, xmm6
	vdivps xmm2, xmm14, xmm6
	vdivps xmm3, xmm15, xmm6
	add rdx , 64
	vmovaps xmmword ptr[rdx], xmm0;
	vmovaps xmmword ptr[rdx+16], xmm1;
	vmovaps xmmword ptr[rdx+32], xmm2;
	vmovaps xmmword ptr[rdx+48], xmm3;
	SUB rdx , 64
 
	ret
modernx86_64_cha7_calc_uint8_to_f32 endp
modernx86_64_cha7_calc_mean_img proc
	mov r10, rdx
	add rdx, rcx ;fin del array +128
LOOP_SUM:
	vmovdqa xmm0, xmmword ptr[rcx]
	vmovdqa xmm1, xmmword ptr[rcx+16]
	vpor xmm9,xmm9,xmm9
	vpunpcklbw xmm2,xmm0,xmm9
	vpunpckhbw xmm3,xmm0,xmm9
	vpunpcklbw xmm4,xmm1,xmm9
	vpunpckhbw xmm5,xmm1,xmm9
	vpaddw xmm0, xmm2, xmm3
	vpaddw xmm1, xmm4, xmm5
	vpaddw xmm6, xmm0, xmm1 ;; xmm6

	vmovdqa xmm0, xmmword ptr[rcx+32]
	vmovdqa xmm1, xmmword ptr[rcx+48]
	vpunpcklbw xmm2,xmm0,xmm9
	vpunpckhbw xmm3,xmm0,xmm9
	vpunpcklbw xmm4,xmm1,xmm9
	vpunpckhbw xmm5,xmm1,xmm9
	vpaddw xmm0, xmm2, xmm3
	vpaddw xmm1, xmm4, xmm5
	vpaddw xmm7, xmm0, xmm1 ;; xmm7

	vpaddw xmm0, xmm7, xmm6
	vpunpcklwd xmm1,xmm0,xmm9
	vpunpckhwd xmm2,xmm0,xmm9
	vpaddw xmm8, xmm8, xmm1
	vpaddw xmm8, xmm8, xmm2 ;4 32bits
	add rcx, 64
	cmp  rdx, rcx
	jnz LOOP_SUM
	;sumas parciales  sumas
	vpextrd eax, xmm8, 0
	vpextrd edx, xmm8, 1
	add eax, edx
	vpextrd edx, xmm8, 2
	vpextrd ecx, xmm8, 3
	add eax, edx
	add eax, ecx

	ret;
modernx86_64_cha7_calc_mean_img endp


;extern "C" int modernx86_64_cha7_min_max_img(const uint8_t*, uint8_t*);
modernx86_64_cha7_min_max_img proc

	xor eax , eax ;
	or rdx , rdx 
	jz NonValid
	test rdx, 0fh
	jnz NonValid
	vmovdqa xmm2, xmmword ptr[START_MIN_VAL];
	vmovdqa xmm3,xmm2;
	vmovdqa xmm4, xmmword ptr[START_MAX_VAL];
	vmovdqa xmm5,xmm4;

LOOP_MIN_MAX :

	vmovdqa xmm0, xmmword ptr[rcx];
	vmovdqa xmm1, xmmword ptr[rcx+16];
	vpminub xmm2, xmm2, xmm0
	vpminub xmm3, xmm3, xmm1
	vpmaxub xmm4, xmm4, xmm0
	vpmaxub xmm5, xmm5, xmm1
	vmovdqa xmm0, xmmword ptr[rcx+32];
	vmovdqa xmm1, xmmword ptr[rcx+48];
	vpminub xmm2, xmm2, xmm0
	vpminub xmm3, xmm3, xmm1
	vpmaxub xmm4, xmm4, xmm0
	vpmaxub xmm5, xmm5, xmm1

	
	add rcx, 64
	sub rdx, 64
	jnz LOOP_MIN_MAX 

	


	vpminub xmm0, xmm2,xmm3;
	vpsrldq xmm1, xmm0,8
	vpminub xmm2, xmm1,xmm0
	vpsrldq xmm3, xmm2,4
	vpminub xmm0, xmm3,xmm2;
	vpsrldq xmm1, xmm0,2
	vpminub xmm3, xmm1,xmm0;
	vpsrldq xmm0, xmm3,1
	vpminub xmm0, xmm0,xmm3;
	vpextrd eax , xmm0,0;
	mov [r8] , ax
	
	vpmaxub xmm0, xmm5,xmm4;
	vpsrldq xmm1 , xmm0, 8
	vpmaxub xmm2, xmm0,xmm1;
	vpsrldq xmm3 , xmm2, 4
	vpmaxub xmm0, xmm3,xmm2;
	vpsrldq xmm1 , xmm0, 2
	vpmaxub xmm0, xmm1,xmm0;
	vpextrd eax , xmm0,0;
	cmp al, ah
	jae JJ
	mov al, ah
JJ:
NonValid:
	
	ret;
modernx86_64_cha7_min_max_img endp
;extern "C" int modernx86_64_cha7_add_sub(const uint16_t*, uint32_t*);
modernx86_64_cha7_add_sub proc
	vmovdqa xmm0, xmmword ptr[rcx];
	vmovdqa xmm1, xmmword ptr[rcx+16];
	vpmullw  xmm2, xmm1,xmm0;
	vpmulhw  xmm3, xmm1,xmm0;
	vpunpcklwd xmm4,xmm2,xmm3
	vpunpckhwd xmm5,xmm2,xmm3
	

	vpmuldq xmm6, xmm5,xmm4
	vpsrldq xmm4, xmm4, 4
	vpsrldq  xmm5, xmm5, 4
	vpmuldq xmm7, xmm5,xmm4
	vpextrq qword ptr [rdx], xmm6,0
	vpextrq qword ptr [rdx+8], xmm6,1
	vpextrq qword ptr [rdx+16], xmm7,0
	vpextrq qword ptr [rdx+24], xmm7,1
	
	
	ret;
modernx86_64_cha7_add_sub endp 
_mult_row macro offset_
 vbroadcastss xmm4 , real4 ptr [rcx];
	  vbroadcastss xmm5 , real4 ptr [rcx+4];
	   vbroadcastss xmm6, real4 ptr [rcx+8];
	  vbroadcastss xmm7 , real4 ptr [rcx+12];
	  
	vmulps xmm4, xmm4, xmm0;
	vmulps xmm5, xmm5, xmm1;
	vmulps xmm6, xmm6, xmm2;
	vmulps xmm7, xmm7, xmm3;
	vaddps xmm4, xmm4, xmm5;
	vaddps xmm6, xmm6, xmm7;
	vaddps xmm4, xmm4, xmm6
	vmovaps  xmmword ptr[r8+offset_], xmm4

endm

modernx86_64_cha6_packed_mult_mat4_mat4 proc
	vmovaps xmm0, xmmword ptr [rdx];
	 vmovaps xmm1, xmmword ptr [rdx+16];
	 vmovaps xmm2, xmmword ptr [rdx+32];
	 vmovaps xmm3, xmmword ptr [rdx+48];

	
	 _mult_row 0
	 _mult_row 16
	 _mult_row 32
	 _mult_row 48
	


	  ret
	
modernx86_64_cha6_packed_mult_mat4_mat4 endp
modernx86_64_cha6_packed_transpose proc 
	 vmovaps xmm0, xmmword ptr [rdx];
	 vmovaps xmm1, xmmword ptr [rdx+16];
	 vmovaps xmm2, xmmword ptr [rdx+32];
	 vmovaps xmm3, xmmword ptr [rdx+48];
	 vunpcklps xmm6, xmm0, xmm1
	 vunpckhps xmm0, xmm0, xmm1
	 vunpcklps xmm7, xmm2, xmm3
	 vunpckhps xmm1, xmm2, xmm3
	 ;
	   vmovlhps xmm4, xmm7, xmm6
	  vmovhlps xmm5, xmm7, xmm6
	  vmovlhps xmm6, xmm1, xmm0
	  vmovhlps xmm7, xmm1, xmm0

	 vmovaps xmmword ptr[rcx],xmm4;
	  vmovaps xmmword ptr[rcx+16],xmm5;
	  vmovaps xmmword ptr[rcx+32],xmm6;
	   vmovaps xmmword ptr[rcx+48],xmm6;
	 ret;
modernx86_64_cha6_packed_transpose endp



modernx86_64_cha6_packed proc 
	vmovss xmm0, r4_32po
	vshufps xmm0, xmm0,xmm0,11110000b
	 
	vminss xmm4, xmm4, xmm3
	;vhaddps xmm0,xmm0

modernx86_64_cha6_packed endp

modernx86_64_cha6_packed_1 proc 
xor rax, rax
	vbroadcastss xmm0, g_max_f;
	vbroadcastss xmm1, g_min_f;
	vbroadcastss xmm2, r4_32po;
	vmovaps xmm3 , xmmword ptr [rdx+rax]
	vshufps xmm4, xmm3, xmm3, 00011011b
	vminss xmm4, xmm4, xmm3
	

	test rcx , 0fh;
	jnz Error_Align
	
loop_sqrt:
	vsqrtps xmm0, xmmword ptr [rdx+rax]
	vmovaps xmmword ptr [rcx+rax], xmm0
	add rax, 16
	sub r8, 4
	cmp r8 , 0
	jnz loop_sqrt

Error_Align:
	ret 
modernx86_64_cha6_packed_1 endp
modernx86_64_cha5_stack_ptrs proc
		push rbp;
		mov rbp,rsp
		;sub rsp, 16 
		mov r14, rdx;
		vmovss xmm0, xmm0,xmm0
		vmovss xmm14, real4 ptr[r4_32po]
		vmovss xmm15 , real4 ptr[r4_scat]
		
		vaddss xmm15, xmm15, xmm14
		vmulss xmm15, xmm15, xmm15
		vsubss xmm15 , xmm15, xmm14
		vmovss real4 ptr[r14], xmm15
		
		
		;mov dword ptr[rbp-4], r12d
		;mov dword ptr[rbp-8], 122
		;xor r12d , r12d
		;mov r12d , dword ptr [rbp-4]
		;mov r13d , dword ptr [rbp-8]
		;add rsp, 16 
		pop rbp;
		ret
modernx86_64_cha5_stack_ptrs endp
;extern "C" int modernx86_64_cha5_stack(int , int, int, int , int, int);
modernx86_64_cha5_stack proc
 push rbp;
 push rbx;
 push r13;
 push r14;
 sub rsp,16
mov rbp, rsp;
mov r11d, dword ptr [rbp+STACK_LOCAL_1+16]
mov r12d, [rbp+STACK_LOCAL_1+8+16]
;varlocal new space in stack
mov [rbp+8], r11d;
mov [rbp+16], r12d;
;;mov to reg from stacl local
mov r13 , [rbp+8]
mov r14, [rbp+16]
;;op
add r14,r13;
;;return value to stack fisrt int
mov dword ptr[rbp+STACK_LOCAL_1+16], r14d;
;; recover local stack space
add rsp,16
pop r13;
 pop r14;
 pop rbx;
 pop rbp;

	 
		
		ret
modernx86_64_cha5_stack endp

modernx86_64_cha5_stack_1 proc
push rbp;
push rbx;

mov rbp, rsp;
mov r12, [rbp+58]

pop rbx;
pop rbp;

	 
		
		ret
modernx86_64_cha5_stack_1 endp


;;extern "C" double modernx86_64_cha5_convert_calculate_array(double *  x1 , double * res);
modernx86_64_cha5_convert_calculate_array proc
		push rsi;
		push rdi;
		mov eax , 0
		mov r8d , 2

		vxorps xmm0, xmm0,xmm0
loop_add:
		
		vaddsd xmm0, xmm0, real8 ptr [rcx+rax*8]
		
		inc rax
		cmp eax,  r8d 
		jne loop_add


		vcvtsi2sd xmm1, xmm1, r8d
		vdivpd xmm0,xmm0, xmm1

		vmovsd real8 ptr [rdx+rax*8] , xmm0



		pop rsi 
		pop rdi 
		ret
modernx86_64_cha5_convert_calculate_array  endp

;;extern "C" double modernx86_64_cha5_convert_calculate_dist_d(double x1, double y1, int r8,  double*res);
modernx86_64_cha5_convert_ proc
		push rsi;
		push rdi;
		mov eax , r8d
		vxorpd xmm0,xmm0,xmm0 
		vcvtsi2sd xmm0, xmm0, eax
		vmovsd qword ptr[r9], xmm0

		;;f64->i32
		xor eax,eax
		vxorpd xmm0, xmm0,xmm0
		vmovsd xmm1,  qword ptr[r9]
		vcvtsd2si eax,  xmm1

		;;i32->f64
		vxorpd xmm0, xmm0,xmm0
		vcvtsi2sd xmm0, xmm0, eax


		;;f64->i32
		xor eax,eax
		vxorpd xmm0, xmm0,xmm0
		vmovsd xmm1,  qword ptr[r9]
		vcvtsd2si eax,  xmm1

		pop rsi 
		pop rdi 
		ret
modernx86_64_cha5_convert_ endp

modernx86_64_cha5_compare_ proc
		push rsi;
		push rdi;
	;;	vcmpsd xmm0, xmm1, 
	vcmpsd xmm2, xmm1,xmm0 ,  CMP_EQ
	vmovq rax , xmm2
	and al, 1
	mov byte ptr[r8], al

	vcmpsd xmm2, xmm1, xmm0, CMP_LT ; CMP_LE
	vmovq rax, xmm2 ;
	and al, 1
	mov byte ptr[r8+1], al
	xor al, al 
	vxorpd xmm2, xmm2, xmm2

	vcmpsd xmm2, xmm1, xmm0, CMP_LE ; CMP_LE
	vmovq rax, xmm2 ;
	and al, 1
	mov byte ptr[r8+2], al
		pop rsi 
		pop rdi 
		ret
modernx86_64_cha5_compare_ endp

;;extern "C" double modernx86_64_cha5_convert_calculate_dist_d(double x1, double y1,  double*res);
modernx86_64_cha5_compare proc
		push rsi;
		push rdi;
		;;vsubsd xmm0, xmm2,xmm0
		vcomisd xmm0, xmm1
		setb  byte ptr [r8]
		setz  byte ptr [r8+1] 
		setb  byte ptr [r8+2]
		setbe  byte ptr [r8+3]
		sete  byte ptr [r8+4]
		seta  byte ptr [r8+5]
		setae  byte ptr [r8+6]

		;;vmovsd xmm0,  r8_32po
		;;vmovsd  real8 ptr [r8], xmm0
		pop rsi 
		pop rdi 
		ret
modernx86_64_cha5_compare  endp

;;extern "C" double  modernx86_64_cha5_convert_fahranheit_to_celsius_d(double deg, );
modernx86_64_cha5_convert_fahranheit_to_celsius_d proc
		push rsi;
		push rdi;
		vmovsd xmm1 , r8_32po
		vaddsd xmm2 , xmm1, xmm1
		vmovsd xmm1 , r8_scat
		vmulsd xmm2 , xmm2, xmm1
		vmovsd real8 ptr[rdx],  xmm2
		pop rsi 
		pop rdi 
		ret
modernx86_64_cha5_convert_fahranheit_to_celsius_d endp

;;extern "C" int  modernx86_64_cha5_convert_fahranheit_to_celsius(float deg);
modernx86_64_cha5_convert_fahranheit_to_celsius_s proc
		push rsi;
		push rdi;

		vmovss xmm1, [r4_32po] ; 
		vsubss xmm2, xmm0, xmm1 ; xmm0 es el deg
		vmovss xmm1, [r4_scat]
		vmulss xmm0,xmm1, xmm2  ; lo dejamos en xmm0
		 

		pop rsi 
		pop rdi 
		ret
modernx86_64_cha5_convert_fahranheit_to_celsius_s endp

;;extern "C" int  modernx86_64_cha2_count_chars(const char*cs, char selectChar);
modernx86_64_cha2_count_chars proc
		push rsi;
		push rdi;
		mov rsi, rcx 
		mov cl , dl ;// pongo el select char en cl
		xor r8,r8  ; este sera el contador
		xor rdx, rdx
@@loop_search:
		lodsb
		or al,al  ;// si al es '\0' pero zf=1
		jz findestring

		cmp al, cl
		sete r8b ; //mete en el flag 
		add rdx , r8
		jmp @@loop_search

		
		


findestring:
mov rax, rdx
		pop rsi 
		pop rdi 
		ret 
modernx86_64_cha2_count_chars endp


modernx86_64_cha2_calc_matrix_square proc
		push rsi;
		;.PUSHREG rsi
		push rdi;
		;.PUSHREG rdi
		movsx r8 , r8w
		movsx r9 , r9w
		cmp r8d, r9d
		jne InvalidCount 


		mov rsi , rdx 
		mov rdi , rcx
		xor rcx, rcx  ;; el i
loop1:
		xor rdx, rdx 
loop2:
		mov rax , rdx ;rax = j ,sera nuestro j
		imul rax, r9 ; rax = j * ncols
		add rax , rcx ; j * ncols + i

InvalidCount :
		pop rsi 
		pop rdi 
		ret 
modernx86_64_cha2_calc_matrix_square endp
;;extern "C" int modernx86_64_cha2_calc_array_values(long long *,const int*, short array_size_y, int array_size);
;;aqui la cosa es hacer un cast entre la entrada que es un 32 dw y la salida en qw
modernx86_64_cha2_calc_array_values proc 
		
		push rsi;
		;.PUSHREG rsi
		push rdi;
		;.PUSHREG rdi

		mov rsi , rdx  ;; source
		mov rdi , rcx  ;; dest
		movsx r9, r9w ;//  r9 = short array_siize, copy and "cast" a w in r8 64bits
		movsx r8, r8w ; // r8 = int array_siize copy and "cast" a dw in r8 64bits
		xor edx, edx ;nuestro cnt
loopa:
		movsxd rcx , dword ptr[rsi+rdx*4] ; long long a = int[rdi]
		mov qword ptr [rdi + rdx*8], rcx 
		inc edx
		cmp edx, r8d
		jl loopa



		pop rsi 
		pop rdi 
		ret 
modernx86_64_cha2_calc_array_values endp


; extern "C" int modernx86_64_cha2_calc_array_sum(const int*, long long array_size);
modernx86_64_cha2_calc_array_sum proc 
		
	push rsi;
		;.PUSHREG rsi
		push rdi;
		;.PUSHREG rdi

		mov  r11 , rdx
		xor eax , eax ; pongo los  resultados
looparray:
		add eax , [rcx] ;rcx = ptr 
		add rcx ,  4
		 
		dec r11
		jnz looparray
		

	


		pop rsi 
		pop rdi 
		ret 
modernx86_64_cha2_calc_array_sum endp

;;extern "C" int macro_subroutines_args_reverse_array( int* y , const int*x, long long array_size);
macro_subroutines_args_reverse_array proc
		push rsi;
		;.PUSHREG rsi
		push rdi;
		;.PUSHREG rdi

	 xor eax,  eax ;  n<=0?
	 test r8d, r8d ;
	 jle  InvalidOut

	 mov rsi, rdx ; // el rsi = x;
	 mov rdi, rdx ; // el rdi = y;
	 mov ecx , r8d; // ecx = n
	 lea rsi , [rsi + rcx * 4 -4]; //  rsi = &x[n-1]

	 pushfq ; pone RFLAG.DF  a la stack
	 std ; pone RFLAG.DF =1 . Direction flag cuenta hacia atras
loopinv:
	lodsd ; carga en eax desde el rsi que es el ptr
	mov [rdi], eax;
	add rdi, 4 ; // ptr a rdi es aumentado en 4
	dec rcx ;	;;contador rcx --;
	jnz loopinv ;; no se muy bien!
	
 OutLabel:
	popf
	mov eax , 1
	 pop rdi;
	 pop rsi;
	 ret
InvalidOut:
	pop rdi;
	 pop rsi;
	 ret

macro_subroutines_args_reverse_array endp

;;extern "C" int macro_subroutines_args_compare_array(const int* x, const int* y, int array_size);
 macro_subroutines_args_compare_array proc
	 push rsi;
	 push rdi;

	 mov rax, -1
	 test r8, r8 ;; r8<=0
	 jle OutLabel
	  mov rsi , rcx ; // rsi = x;
	 mov rdi , rdx ; // rsi = x;
	  mov rcx , r8 ; rcx =  array_size ; // rcx decrecera com cmpsd
	 mov rax , r8  
	 repe cmpsd ; repite cmpsd, si es igual  je mandara otra vez a incial
	 je OutLabel ;;
	 
	sub rax, rcx
	dec rax

 OutLabel:
	 pop rdi;
	 pop rsi;
	 ret


 macro_subroutines_args_compare_array ENDP


;;extern "C" int macro_subroutines_args_arry_2_args(int*, int* ,int*, int array_size);


;;extern "C" int macro_subroutines_args_arry_3_args(int*, int*, int*, int array_size);
;; toma dos arrays y los compara tomando de cada elemento el mayor o el menor o lo que especificado cmovae
macro_subroutines_args_arry_3_args proc 
	 PUSH rbx;
	 mov r10, rcx ;primerptr array en r10
	 mov r11, rdx; segundo ptr array en r11
	 mov r15, r8 ; tercer array
	 mov rcx, r9;// 4 args-> num de elements, el loop decrementa este reg
	 xor r9, r9
	 mov r13, 0; // counter del puntero que se desplaza
loop_inner:
	  mov r14 , [r10+r13*4];
	 mov r9 , [r11+r13*4]; esto se supone que tiene que 
	  cmp r14, r9  ;/ comparamos la cosa
	  cmovae r14, r14; si es array o mas toma r14
	  mov [r15+r13*4], r14
	 inc r13 
	 loop loop_inner 
	 pop rbx;
	 ret
macro_subroutines_args_arry_3_args endp
macro_subroutines_args_arry_3_args_a proc 
	 PUSH rbx;
	 
	 mov r10 , rcx; //pongo el primer ptr del array en r10
	 mov r11, rdx;//pongo el primer ptr del array en r11
	 mov rcx , 3;// es el cuarto args, ed, en r9 este es el index que la op loop bajara hasta salir del loop
	 mov r15 , 0 ;; //contador para el desclazamiento
loop_scan:
	 
	 mov r14, [r10+r15*4] ;; extraigo el  int del primer array
	 mov r13, [r11+r15*4];; extraigo el  int del segundo  array
	 add r14, r13    ;; sumo los dos ints
	 mov [r8+r15*4], r14 ;; los meto en el array de salida, que esta en el 3er paramtro, ed, en r8 

	 inc r15
	 loop loop_scan	
	 pop rbx;
	 ret
macro_subroutines_args_arry_3_args_a endp
macro_subroutines_args_arry_2_args_2 proc 
	 PUSH rbx;
	 mov rax, 0
	 mov rbx, 1
	  
	 cmp rax, rbx
	 cmova r12, rcx  ; si la comparacion es rax > rbx
	 cmovae r12, rcx  ; si la comparacion es  rax >= rbx
	 cmovb r12, rcx ; si la comparacion es rax < rbx
	 cmovbe r12, rcx ; si la comparacion es rax <= rbx
	 xor rax,rax
	 clc 
	 pop rbx;
	 ret
macro_subroutines_args_arry_2_args_2 endp
macro_subroutines_args_arry_2_args_1 proc 
	 PUSH rbx;
	 clc ;;clear CF carry flag
	 xor rax, rax 
	 cmovg r10, rcx
	 ;;add r12b , -1 ;// cambia el SF, sign flag positive flag PF = 1
	 add r12b , 0 ;// cambia el SF, sign flag positive flag PF = 1
	 cmovl r10, rcx ;// si SF!=0
	 cmovg r10, rcx  ;//ZF==0 , SF==OFF

	 pop rbx;
	 ret
macro_subroutines_args_arry_2_args_1 endp

;;extern "C" int macro_subroutines_args_arry_1(int*, int array_size);
macro_subroutines_args_arry_3 proc 
	PUSH rbx;
	mov r10 , rcx
	xor rcx, rcx ; xor cambia el zf
	mov rcx, rdx
	mov r15 , 0 ;//quiero  saber como funciona el compare
	mov r14 , 1
	cmp r14, r15 ;// chage flag ZF=0
memloop:


	mov dword ptr[r10+4 * r15 ], 10
	inc r15
	loop memloop
	mov rax , 0
	pop rbx;

	ret 
macro_subroutines_args_arry_3 endp





;;extern "C" int macro_subroutines_args_arry_1(int*, int array_size);
macro_subroutines_args_arry_2 proc 
	PUSH rbx;
	mov r10 , rcx
	xor rcx, rcx ; xor cambia el zf
	mov rcx, rdx
	mov r15 , 0
	cmp eax, eax ;// chage flag ZF
memloop:
	mov dword ptr[r10+4 * r15 ], 10
	inc r15
	loop memloop
	mov rax , 0
	pop rbx;

	ret 
macro_subroutines_args_arry_2 endp
macro_subroutines_args_arry proc 
	PUSH rbx;
	mov r10d , [rcx]
	mov dword ptr[rcx+4], 10
	pop rbx;
	ret 
macro_subroutines_args_arry endp
;; args macro_subroutines_args(int, int, int,int);
macro_subroutines_args proc
	PUSH rbx;
	pop rbx;
macro_subroutines_args endp


;; accediendo y coopiando a arrays usando lea y mov
macro_subroutines proc
	push rbx
	mov rcx , 10
	LEA r13,  realarray_src
	lea r14 , realarray_dst 
	xor r15 , r15
cpyloop :
	mov r12, [r13+8*r15]
	mov [r14+8*r15], r12
	inc r15
	loop cpyloop
	pop rbx
macro_subroutines endp

;; accediendo y copiando arrays de dq , 64 bytes usando mirarray[calculo]
macro_subroutines_5 proc
	push rbx
	mov rcx , 10
	xor r15, r15
cpyloop :
	mov r12, realarray_src[r15*8]
	mov realarray_dst[r15*8], r12
	inc r15
	loop cpyloop
	pop rbx
macro_subroutines_5 endp
;BufferBytesSource byte BUFFER_SIZE DUP(?)
; BufferBytesDest byte BUFFER_SIZE DUP(?)
 
macro_subroutines_4 proc
	push rbx
	lea rsi , BufferBytesSource
	lea rdi , BufferBytesDest
	mov rcx ,  BUFFER_SIZE
 cpyloop:
	lodsb
	stosb
	
	loop cpyloop
	
	pop rbx 
	ret 
macro_subroutines_4 endp
loopandbranches proc
	sub rsp , 40
	mov rcx , Console
	call GetStdHandle;// retorn en rax
	mov stdout , rax ; // lo  guardamos a stdout
	mov rcx , Keyboard 
	call GetStdHandle; ;para el keyword usamos otro handle
	mov stdin , RAX
nxtline :
	mov rcx, stdout
	lea rdx, msg
	mov r8, lengthof msg
	lea r9,nbwr 
	call WriteConsoleA
	;; escribe en el buffer keymsg
	mov rcx, stdin
	mov r8, MaxBuffer
	lea rdx , keymsg
	lea r9 , numbytesread
	call ReadConsoleA
	;;lo escrito por consola sale
	mov rcx, stdout
	lea rdx, keymsg
	mov r8, numbytesread
	call WriteConsoleA

	mov r8, numbytesread
	cmp R8 , 2 ;;si el numero de bytes writes en conle es mayor que 2
	jg  nxtline
	add rsp , 40
	mov rcx ,0
	call ExitProcess	
loopandbranches endp
msgOut macro argmsn
	mov rcx , stdout
	lea rdx, argmsn
	mov r8 ,lengthof argmsn
	lea r9, nbwr
	call WriteConsoleA
endm
v_opn  proc
	mov rcx , Console
	sub rsp , 40
	call GetStdHandle;// retorn en rax
	add rsp , 40
	mov stdout, rax 
	ret
v_opn endp

;;RDX: Points to first character in memory
; R8: Number of bytes to display
; RSP: 16-byte aligned before CALL
v_asc proc
	lea r9 ,  numbytesread
	mov rcx, stdout
	sub rsp , 40
	call WriteConsoleA
	add rsp , 40
	ret

v_asc endp

;;display un char del buffer
; R12: Points to the one character in memory
; RSP: 16-byte aligned before CALL
v_asc_1 proc
	mov r8,1 ;;write 1 byte
	mov r9,nbwr
	mov rdx, r12
	mov rcx , stdout
	sub rsp, 40
	CALL WriteConsoleA
	add rsp, 40
	ret
v_asc_1 endp

macro_subroutines_3 proc
	push rbx
	lea r12, msg
	lea rbx , digito
	lea rdx , membuffer
	mov al, [r12]
	shr al , 4 
	xlat
	mov [rdx],al
	mov al, [r12]
	and al, 1111b
	xlat 
	mov [rdx+1], al
	
	
	pop rbx 
	ret 
macro_subroutines_3 endp


macro_subroutines_2 proc
	sub rsp, 40
	lea rdx , msg
	mov r8, lengthof msg
	call v_opn
	mov rcx, Keyboard
	call GetStdHandle;// retorn en rax
	mov stdin , rax
	msgOut msg



	;; read input from keyboard
	mov rcx , stdin
	mov r8, MaxBuffer
	lea rdx , keymsg
	lea r9, numbytesread
	call ReadConsoleA

	lea r12, keymsg
	mov r13, numbytesread
	call v_asc_1 
	inc r12 
	dec r13
	ret
macro_subroutines_2 endp
macro_subroutines_1 proc
	sub rsp , 40
	mov rcx , Console
	call GetStdHandle;// retorn en rax
	mov stdout , rax ; // lo  guardamos a stdout
	mov rcx , Keyboard 
	call GetStdHandle; ;para el keyword usamos otro handle
	mov stdin , RAX
	msgOut msg
	add rsp , 40
	mov rcx ,314
	call ExitProcess 
macro_subroutines_1 endp
jumpFunction1 proc
	PUSH rbx

	mov rbx,1
	mov rcx,1
	add rcx , rbx
	mov rax , rcx
	pop rbx
	ret
jumpFunction1 endp


jumpFunction2 proc
	PUSH rbx
	MOV rax , 2 
	
	cmp rcx, rdx ; jumpFunction(1,-1)
	je EQUAL_LABEL
	jne NOEQUAL_LABEL
EQUAL_LABEL:
	mov rax , 1
	pop rbx
	ret
NOEQUAL_LABEL:
	mov rax , 0
	pop rbx
	ret
jumpFunction2 endp
;;file:///G:/emule/Windows%2064-bit%20Assembly%20Language%20Programming%20Quick%20Start.%20Intel%20X86-64,%20SSE,%20AVX.pdf



jumpFunction proc
	PUSH rbx
	MOV rax , 1 
	MOV rbx , 0
NOEQUAL_LABEL:
	inc rbx 
	cmp rax, rbx ;  
	jge FINISH_LABEL
	jne NOEQUAL_LABEL
FINISH_LABEL:
	pop rbx
	ret
jumpFunction endp
someFunction proc
	PUSH rbx
	mov ax, 255
	xor dx, dx
	mov cx , 255
	div cx
	xor ax, ax
	xor dx, dx
	mov cx, 23
	mov ax , 255
	div cx

	pop rbx
	ret
someFunction endp
callme proc
ret
callme endp

callmefloat proc
ret
callmefloat endp


callmeobj proc
ret 
callmeobj ENDP 


callmeobjptr proc
mov rax , 125 ; valor que retorna
ret 
callmeobjptr ENDP 


callmeobjptr_return  proc
sub rsp , 40 ; // espacio de frame
mov rcx , -11 ; console. rcx es el primer parametro
call GetStdHandle ;// el retorn lo pone en rax
mov stdout ,rax;
;; hacemos la llamada a WriteConsoleA
mov rcx , stdout
lea rdx, msg
mov r8 , lengthof msg
mov r9 , nbwr ; escribe en este registro el nume debytes escrito
call WriteConsoleA
add rsp ,40 ; quitamos el frame
mov rcx , 0 ;// aqui el retorno Set exit status code to zero

mov rcx , stdin 
mov r8, 20 
lea rdx , keymsg
mov r9, nbar
call ReadConsoleA ;

mov rcx , stdout
lea rdx ,keymsg ;// mem address
lea r9, nbwr
call WriteConsoleA

add rsp, 40
mov rcx , 0 ; exit status 0 en rcx


call ExitProcess
 

ret 
callmeobjptr_return ENDP 





callmeobj_return_float  proc
MOVSS xmm0, real4 ptr [mifloat]
ret 
callmeobj_return_float  ENDP 


end
 
 


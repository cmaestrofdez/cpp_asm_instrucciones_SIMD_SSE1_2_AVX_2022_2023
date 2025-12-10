include <constants.asmh> 
includelib kernel32.lib

;struct alignas(Align) PxInfo {
;    std::uint32_t w{};
;    std::uint32_t h{};
;    alignas(Align) T pxcoords[N];
;};
PxInfo_256_ps struct 
width32 dword ?
height32 dword ?

;pxcoords_ptr32   qword ?
PxInfo_256_ps ends
.data
.const
Onebyte byte 1fh
float_255_ps   real4 255.0 
OneFloat_ps   real4 1.0 
ZeroFloat_ps   real4 0.0,0.0,0.0,0.0
ZeroFloat_256  real8 0.0,0.0,0.0,0.0, 0.0,0.0,0.0,0.0
.code
;extern "C" int fun_edge_128_ps(float * ptrax,float * ptray, float * ptrbx, float * ptrby);
fun_edge_128_ps proc







  push rbp;
 mov rbp, rsp;
 
 xor r10, r10
;mov eax , dword ptr[rbp+48]  ; recogo el 5 arg
 mov r10d , dword ptr[rbp+48+8 ] ; tomo la addr del ptr. del 6 argumento, la sigui instruction ya puedo meterlo en el regisotr de 128
 
 vmovaps xmm4 ,  xmmword ptr [r10d] ;  p.x
 xor r10, r10 ;xor
 mov r10d , dword ptr[rbp+48+8+8 ] ; load ptr to register
vmovaps xmm5 ,  xmmword ptr [r10d] ; p.y
 ;vmovaps xmm5 ,  xmmword ptr [r10d+16] ; lleno el registro con los 4 elementos siguientes
vmovaps xmm0 , xmmword ptr [rdx];ax
vmovaps xmm1 , xmmword ptr [r8];a.y 
vmovaps xmm2 , xmmword ptr [r9]; b.x
mov r10d , dword ptr[rbp+48  ] 
 vmovaps xmm3 , xmmword ptr [ r10d]; b.y
 vsubps  xmm6 , xmm3, xmm1 ;b.y-a.y
 vsubps  xmm7 , xmm2, xmm0 ; b.x-a.x
 vsubps  xmm8 ,  xmm4 , xmm0 ; p.x-a.x
 vsubps  xmm9 ,  xmm5 , xmm1 ; p.y-a.y
 vmulps  xmm8, xmm8 , xmm6 ; ( p.x-a.x )*(b.y-a.y) 
 vmulps  xmm9, xmm9, xmm7 ; ( p.y-a.y )*(b.x-a.x) 
 vsubps  xmm9 , xmm8, xmm9;( p.x-a.x )*(b.y-a.y)  - ( p.y-a.y )*(b.x-a.x)
 vmovaps xmm8, ZeroFloat_ps
 vcmpps xmm10, xmm8 ,xmm9 , CMP_GE
  vmovaps xmmword ptr [rcx], xmm10
 
  pop rbp;

ret;
fun_edge_128_ps endp

; extern "C" int fun_area_ps(float * ret , const float*, const  float*, const  float*,const  float*,const  float*,const  float*  );
fun_area_128_ps proc

  push rbp;
 mov rbp, rsp;
 
 xor r10, r10
;mov eax , dword ptr[rbp+48]  ; recogo el 5 arg
 mov r10d , dword ptr[rbp+48+8 ] ; tomo la addr del ptr. del 6 argumento, la sigui instruction ya puedo meterlo en el regisotr de 128
 
 vmovaps xmm4 ,  xmmword ptr [r10d] ;  p.x
 xor r10, r10 ;xor
 mov r10d , dword ptr[rbp+48+8+8 ] ; load ptr to register
vmovaps xmm5 ,  xmmword ptr [r10d] ; p.y
 ;vmovaps xmm5 ,  xmmword ptr [r10d+16] ; lleno el registro con los 4 elementos siguientes
vmovaps xmm0 , xmmword ptr [rdx];ax
vmovaps xmm1 , xmmword ptr [r8];a.y 
vmovaps xmm2 , xmmword ptr [r9]; b.x
mov r10d , dword ptr[rbp+48  ] 
 vmovaps xmm3 , xmmword ptr [ r10d]; b.y
 vsubps  xmm6 , xmm3, xmm1 ;b.y-a.y
 vsubps  xmm7 , xmm2, xmm0 ; b.x-a.x
 vsubps  xmm8 ,  xmm4 , xmm0 ; p.x-a.x
 vsubps  xmm9 ,  xmm5 , xmm1 ; p.y-a.y
 vmulps  xmm8, xmm8 , xmm6 ; ( p.x-a.x )*(b.y-a.y) 
 vmulps  xmm9, xmm9, xmm7 ; ( p.y-a.y )*(b.x-a.x) 
 vsubps  xmm9 , xmm8, xmm9;( p.x-a.x )*(b.y-a.y)  - ( p.y-a.y )*(b.x-a.x)
  
 vmovaps xmmword ptr [rcx], xmm9
 
  pop rbp;

ret;
fun_area_128_ps endp









;
;extern "C" int fun_edge_256_ps(float * ret , const float*, const  float*, const  float*,const  float*,const  float*,const  float*  );
fun_edge_256_ps proc

push rbp;
mov rbp, rsp;
test rcx, 1fh
jnz Bad_address
test rdx, 1fh
jnz Bad_address
vmovaps ymm0, ymmword ptr[rdx] ;a.x
vmovaps ymm1, ymmword ptr[r8]; a.y
vmovaps ymm2, ymmword ptr[r9] ;b.x
;; get 5 arg from stack
mov r10 , qword ptr[rbp+48  ] 
vmovaps ymm3, ymmword ptr[ r10 ] ;b.y
;; get 6 arg from stack
mov r10 , qword ptr[rbp+48+8] 
vmovaps ymm4, ymmword ptr[ r10 ] ;p.x

mov r10 , qword ptr[rbp+48+8+8] 
vmovaps ymm5, ymmword ptr[ r10 ] ;p.y
vsubps ymm6, ymm3, ymm1;;  b.y-a.y
vsubps ymm7, ymm2, ymm0;  b.x-a.x
vsubps ymm8, ymm4, ymm0;  p.x-a.x
vsubps ymm9, ymm5, ymm1;  p.y-a.y
vmulps ymm8, ymm8, ymm6;( p.x-a.x )*(b.y-a.y) 
vmulps ymm9, ymm9, ymm7;( p.y-a.y )*(b.x-a.x) 
vsubps ymm9, ymm8, ymm9
vmovaps ymmword ptr[rcx], ymm9;
pop rbp;
mov rax, -1
ret;
Bad_address:
mov rax, -1
ret;
fun_edge_256_ps endp

;extern "C" int fun_area_256_ps(float * ret , const float*, const  float*, const  float*,const  float*,const  float*,const  float*  );
fun_area_256_ps proc

ret;
fun_area_256_ps endp

 
 ;(b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
__fun_edge_ macro ydesc,v_ax,v_ay,v_bx,v_by, px, py
vsubps ymm8, v_by, v_ay;;  b.y-a.y
vsubps ymm9, v_bx, v_ax;  b.x-a.x
vsubps ymm10, px  , v_ax;  p.x-a.x
vsubps ymm11, py  , v_ay;  p.y-a.y
vmulps ymm10, ymm10, ymm8;( p.x-a.x )*(b.y-a.y) 
vmulps ymm11, ymm11, ymm9;( p.y-a.y )*(b.x-a.x) 
vsubps ydesc, ymm10, ymm11
endm 
;02,21,12
;extern "C" int  fun_edge_256_all_ps(float * ret , const float* buf, float * pts  );
fun_edge_256_all_ps proc
vmovaps ymm0, ymmword ptr[rdx]        ;v0.x
vmovaps ymm1, ymmword ptr[rdx+32]     ;v0.y
vmovaps ymm2, ymmword ptr[rdx+96]     ;v1.x
vmovaps ymm3, ymmword ptr[rdx+96 +32] ;v1.y
vmovaps ymm4, ymmword ptr[rdx+96 + 32 + 64]	  ;v2.x
vmovaps ymm5, ymmword ptr[rdx+96 +32 + 64 +32 ] ;v2.y
vmovaps ymm6, ymmword ptr[r8 ] ;p.x
vmovaps ymm7, ymmword ptr[r9  ] ;p.y
;// 02
__fun_edge_ ymm12, ymm0, ymm1, ymm4 , ymm5, ymm6, ymm7
; 21
__fun_edge_ ymm13, ymm4, ymm5, ymm2,ymm3 , ymm6, ymm7
;10
__fun_edge_ ymm14,  ymm2, ymm3 ,ymm0, ymm1 , ymm6, ymm7
 vxorps ymm9,ymm9,ymm9
 vcmpps ymm12,   ymm12 , ymm9 , CMP_GE
 vcmpps ymm13,    ymm13 , ymm9  , CMP_GE
  vcmpps ymm14,  ymm14 , ymm9 ,  CMP_GE
 vorps ymm12,   ymm13, ymm12 ;//0xff si el test ha pasado
 ;aqui tengo que sacar algo como union boolean
 vorps ymm12,   ymm14, ymm12 ; 0x00 si no pasa
; store in rcx
vmovaps ymmword ptr[rcx] , ymm12 ; solo retorna los primeros 8 floats. 0xff | 0x0
;vmovaps ymmword ptr[rcx+32] , ymm13
;vmovaps ymmword ptr[rcx+64] , ymm14

ret;

fun_edge_256_all_ps endp

;extern "C" int fun_edge_256_all_areas_ps(float * ret , const float* buf, float * pts  );
fun_edge_256_all_areas_ps proc
push rbp;
mov rbp, rsp;
vmovaps ymm0, ymmword ptr[r8]        ;v0.x
vmovaps ymm1, ymmword ptr[r8+32]     ;v0.y
vmovaps ymm2, ymmword ptr[r8+96]     ;v1.x
vmovaps ymm3, ymmword ptr[r8+96 +32] ;v1.y
vmovaps ymm4, ymmword ptr[r8+96 + 32 + 64]	  ;v2.x
vmovaps ymm5, ymmword ptr[r8+96 +32 + 64 +32 ] ;v2.y
vmovaps ymm6, ymmword ptr[r9 ] ;p.x
mov r12 ,   qword ptr [rbp + 48  ];
vmovaps ymm7, ymmword ptr[r12] ;p.y
;// 02
__fun_edge_ ymm12, ymm0, ymm1, ymm4 , ymm5, ymm6, ymm7
; 21
__fun_edge_ ymm13, ymm4, ymm5, ymm2,ymm3 , ymm6, ymm7
;10
__fun_edge_ ymm14,  ymm2, ymm3 ,ymm0, ymm1 , ymm6, ymm7
 
 
 __fun_edge_ ymm15,  ymm2, ymm3 ,ymm0, ymm1 , ymm4, ymm5

 
 vdivps ymm12 , ymm12, ymm15
 vdivps ymm13 , ymm13, ymm15
 vdivps ymm14 , ymm14, ymm15
 
; store in rcx
vmovaps ymmword ptr[rcx] , ymm12 ; solo retorna los primeros 8 floats. 0xff | 0x0
vmovaps ymmword ptr[rcx+32] , ymm13
vmovaps ymmword ptr[rcx+64] , ymm14

 vxorps ymm9,ymm9,ymm9
 vcmpps ymm12,   ymm12 , ymm9 , CMP_GE
 vcmpps ymm13,    ymm13 , ymm9  , CMP_GE
  vcmpps ymm14,  ymm14 , ymm9 ,  CMP_GE
 vandps ymm12,   ymm13, ymm12 ;//0xff si el test ha pasado 
 ;aqui tengo que sacar algo como union boolean
 vandps   ymm12,   ymm14, ymm12 ; 0x00 si no pasa
; store in rcx
vmovaps ymmword ptr[rdx] , ymm12 ; solo retorna los primeros 8 floats. 0xff | 0x0
pop rbp
ret;

fun_edge_256_all_areas_ps endp






;
;template<class T , std::size_t N, std::size_t Align> 
;struct alignas(Align) PxInfo {
;    std::uint32_t w{}
;    std::uint32_t h{}
;    alignas(Align) T pxcoords[N];
;};
;using PxInfo_256_ps = PxInfo<float, 8, 32>;
;extern "C" int  fb_store_256_all_ps(float * uin8_t, const std::uint32_t nchannels  , const float* ,  const PxInfo_256_ps&); 
;PxInfo_256_ps struct 
;width32 dword ?
;height32 dword ?
;pxcoords_ptr32   qword ?
;PxInfo_256_ps ends
;vpackssdw xmmsrc , xmmsrc, xmm13 ; doublew(32 bits) to word (16)
;vpacksswb xmmdest , xmmsrc, xmm13 ; word(16 bits) to byte 
_cast_to_ps_128_to_byte_128 macro xmmdest, xmmsrc
 pxor	  xmm13,xmm13 
vcvtps2dq xmmsrc , xmmsrc
vpackssdw xmmsrc , xmmsrc, xmm13 ; doublew(32 bits) to word (16)
vpacksswb xmmdest , xmmsrc, xmm13 ; word(16 bits) to byte 

endm
_compute_weights_alpha macro destymm
vmovaps	ymm1,  ymmword ptr [rdx]  ; px
vmovaps	ymm2,  ymmword ptr [rdx+32]  ; px
vmovaps	ymm2,  ymmword ptr [rdx+64]  ; px
endm
fb_store_256_all_ps proc

; se supone que este metodo tiene que meter el vector {SI, NO, SI, NO, SI, NO, SI, NO,} en el buffers 8 haciendo 
; que sea 8 bit =0xff o 0x00
; en las posiciones px = { 1,2,3,4,5,6,7} , py = { 11,22,333,4,5,6,7}
; 
push rbp;
mov rbp, rsp;



mov r10d  , dword ptr[r9+PxInfo_256_ps.width32] ;
mov r11d  , dword ptr[r9+PxInfo_256_ps.height32] ;
mov r12 ,   qword ptr [rbp + 48  ];
 ;vmovaps	ymm0,  ymmword ptr [r12 ]  ; px
 vmovaps	ymm0,  ymmword ptr [r8 ]  ; px

 ;estos valores son areas que van desde 0 to 1
 ;hay que transformalos a 0 -255 . depues hay que meterlos a la salida en forma de channels
vmovaps	ymm1,  ymmword ptr [rdx]  ; px
vmovaps	ymm2,  ymmword ptr [rdx+32]  ; px
vmovaps	ymm3,  ymmword ptr [rdx+64]  ; px
 
vbroadcastss ymm0, real4  ptr[float_255_ps] ; 
vmulps       ymm0, ymm0, ymm1 ;// mult (0,1)*255.0
vmulps       ymm1, ymm0, ymm2 ;// mult (0,1)*255.0
vmulps       ymm2, ymm0, ymm3 ;// mult (0,1)*255.0
;vmovaps ymm1 , 











 vextractf128 xmm1, ymm0, 1 ; ponemos ymm0[256:127] en xmm1
 _cast_to_ps_128_to_byte_128 xmm1,xmm1  ; transformamos primero f32->i32->i8. donde los cuatro i8 quedan en la parte baja xmm1[31:0]
vpextrd eax , xmm1,0 ; xmm1[31:0] lo ponemos en eax
vpsrldq xmm12, xmm12, 4 ;despaplazamos a la izq 4 el x12
vpinsrd xmm12, xmm12, eax, 3 ;colocamos eax (32 bits ) en el elemento 3 ed la parte alta


vextractf128 xmm2, ymm0, 0 ;  ponemos ymm0[127:0] en xmm1
_cast_to_ps_128_to_byte_128 xmm2,xmm2 
vpextrd eax , xmm2,0
vpinsrd xmm12, xmm12, eax,2  ;xmm12[95:63] = new quartet
   
;mov r14 ,   qword ptr [ rcx ]; // tomo el buffer i8 de salida

vpsrldq xmm12, xmm12, 8  ; queremos meter al prncipio del buffer y los he metido at the moment posiciones altas
;vmovdqa xmmword ptr[rcx ] , xmm12 ;// por fin metemos al
vmovdqu xmmword ptr[rcx ] , xmm12 ; esto es NO Alineado a si que puede llegar a ser un problema!!
; xor r12, r12 
; mov r12 ,   qword ptr [rbp + 48  + 32  ]; py
;mov r11d  , dword ptr[r9+4] ;

Done :
pop rbp 

ret;
fb_store_256_all_ps endp
 
















  fun_edge_ps_1 proc
  
  push rbp;
 mov rbp, rsp;
  mov  dword ptr[rcx ] , 123
  pop rbp 
  
ret;
  fun_edge_ps_1 endp

;extern "C" int add_offset_triangle_ps(  float * ptrp0x ,   float * ptrp1x,   float * ptrp2x ,  float foffset );
add_offset_triangle_ps proc
 push rbp;
 mov rbp, rsp;
vmovaps xmm0 , xmmword ptr [rdx]
vmovaps xmm1 , xmmword ptr [rcx];
vmovaps xmm2 , xmmword ptr [r8];

vbroadcastss xmm3 , real4 ptr [r9]
vaddps xmm1 , xmm1, xmm3;
vaddps xmm2 , xmm2, xmm3;
vaddps xmm0 , xmm0, xmm3;
vmovaps xmmword ptr [rdx], xmm0
  pop rbp;
ret 
add_offset_triangle_ps endp



end
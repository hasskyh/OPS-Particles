// Auto-generated at 2026-12-03 17:12:46.883944 by ops-translator legacy


#ifdef OCL_FMA
#pragma OPENCL FP_CONTRACT ON
#else
#pragma OPENCL FP_CONTRACT OFF
#endif
#pragma OPENCL EXTENSION cl_khr_fp64:enable

#define OPS_3D
#define OPS_API 2
#define OPS_NO_GLOBALS
#include "ops_macros.h"
#include "ops_opencl_reduction.h"

#ifndef MIN
#define MIN(a,b) ((a<b) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a,b) ((a>b) ? (a) : (b))
#endif
#ifndef SIGN
#define SIGN(a,b) ((b<0.0) ? (a*(-1)) : (a))
#endif
#define OPS_READ 0
#define OPS_WRITE 1
#define OPS_RW 2
#define OPS_INC 3
#define OPS_MIN 4
#define OPS_MAX 5

//user function

void stream(ptrm_double f,   
  const ptrm_double f_copy,   
  const __global int * restrict cx,   
  const __global int * restrict cy,   
  const __global int * restrict cz) {

  for (int i = 0; i < 27; i++) {
    OPS_ACCM(f, i,0,0,0) = OPS_ACCM(f_copy, i, -cx[i], -cy[i], -cz[i]);
  }
}


__kernel void ops_stream(
__global double* restrict arg0,
__global const double* restrict arg1,
__global const int* restrict arg2,
__global const int* restrict arg3,
__global const int* restrict arg4,
const int base0,
const int base1,
const int size0,
const int size1,
const int size2 ){


  int idx_y = get_global_id(1);
  int idx_z = get_global_id(2);
  int idx_x = get_global_id(0);

  if (idx_x < size0 && idx_y < size1 && idx_z < size2) {
      #ifdef OPS_SOA
      ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_stream + idx_z * 1*27 * xdim0_stream * ydim0_stream], xdim0_stream, ydim0_stream, zdim0_stream};
      #else
      ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_stream + idx_z * 1*27 * xdim0_stream * ydim0_stream], xdim0_stream, ydim0_stream, 27};
      #endif
      #ifdef OPS_SOA
      const ptrm_double ptr1 = { &arg1[base1 + idx_x * 1*27 + idx_y * 1*27 * xdim1_stream + idx_z * 1*27 * xdim1_stream * ydim1_stream], xdim1_stream, ydim1_stream, zdim1_stream};
      #else
      const ptrm_double ptr1 = { &arg1[base1 + idx_x * 1*27 + idx_y * 1*27 * xdim1_stream + idx_z * 1*27 * xdim1_stream * ydim1_stream], xdim1_stream, ydim1_stream, 27};
      #endif
      stream(ptr0,
                ptr1,
                arg2,
                arg3,
                arg4);
  }

}

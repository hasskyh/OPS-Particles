// Auto-generated at 2026-12-03 21:33:30.784307 by ops-translator legacy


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

void open_boundary(ptrm_double f, 
  const int *idx, 
  const __global int * restrict dims) {
  int ox = idx[0] < 0 ? 1 : (idx[0] >= dims[0] ? -1 : 0);
  int oy = idx[1] < 0 ? 1 : (idx[1] >= dims[1] ? -1 : 0);
  int oz = idx[2] < 0 ? 1 : (idx[2] >= dims[2] ? -1 : 0);

  for (int i = 0; i < 27; i++) OPS_ACCM(f, i,0,0,0) = OPS_ACCM(f, i,ox,oy,oz);
}


__kernel void ops_open_boundary(
__global double* restrict arg0,
__global const int* restrict arg2,
const int base0,
int arg_idx0, int arg_idx1, int arg_idx2,
const int size0,
const int size1,
const int size2 ){


  int idx_y = get_global_id(1);
  int idx_z = get_global_id(2);
  int idx_x = get_global_id(0);

  int arg_idx[3];
  arg_idx[0] = arg_idx0+idx_x;
  arg_idx[1] = arg_idx1+idx_y;
  arg_idx[2] = arg_idx2+idx_z;
  if (idx_x < size0 && idx_y < size1 && idx_z < size2) {
      #ifdef OPS_SOA
      ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_open_boundary + idx_z * 1*27 * xdim0_open_boundary * ydim0_open_boundary], xdim0_open_boundary, ydim0_open_boundary, zdim0_open_boundary};
      #else
      ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_open_boundary + idx_z * 1*27 * xdim0_open_boundary * ydim0_open_boundary], xdim0_open_boundary, ydim0_open_boundary, 27};
      #endif
      open_boundary(ptr0,
                       arg_idx,
                       arg2);
  }

}

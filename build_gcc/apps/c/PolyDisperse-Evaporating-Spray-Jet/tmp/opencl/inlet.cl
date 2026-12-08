// Auto-generated at 2026-12-08 00:14:18.658145 by ops-translator legacy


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

void inlet(ptrm_double f,     
  const int *idx,     
  __global double * restrict params,     
  const __global int * restrict cx,     
  const __global int * restrict cy,     
  const __global int * restrict cz,     
  const __global double * restrict w) {

  const double centre_y = params[0];
  const double centre_z = params[1];
  const double radius   = params[2];
  const double u_inlet  = params[3];
  const double density  = params[4];
  const unsigned int step = (unsigned int) params[5];
  const double noise_amp  = params[6];

  const double dy = idx[1] - centre_y;
  const double dz = idx[2] - centre_z;

  if (dy*dy + dz*dz <= radius*radius) {

    const double u_y = noise_amp * u_inlet * hash_noise(idx[1], idx[2], step, 1u);
    const double u_z = noise_amp * u_inlet * hash_noise(idx[1], idx[2], step, 2u);
    const double uu  = u_inlet*u_inlet + u_y*u_y + u_z*u_z;

    for (int i = 0; i < 27; i++) {
      double cu = cx[i]*u_inlet + cy[i]*u_y + cz[i]*u_z;
      OPS_ACCM(f, i,0,0,0) = w[i] * density * (1 + 3*cu + 4.5*cu*cu - 1.5*uu);
    }
  }
}


__kernel void ops_inlet(
__global double* restrict arg0,
__global const double* restrict arg2,
__global const int* restrict arg3,
__global const int* restrict arg4,
__global const int* restrict arg5,
__global const double* restrict arg6,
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
      ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_inlet + idx_z * 1*27 * xdim0_inlet * ydim0_inlet], xdim0_inlet, ydim0_inlet, zdim0_inlet};
      #else
      ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_inlet + idx_z * 1*27 * xdim0_inlet * ydim0_inlet], xdim0_inlet, ydim0_inlet, 27};
      #endif
      inlet(ptr0,
               arg_idx,
               arg2,
               arg3,
               arg4,
               arg5,
               arg6);
  }

}

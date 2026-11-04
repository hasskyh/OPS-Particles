// Auto-generated at 2026-11-04 18:17:38.365520 by ops-translator legacy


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

void bump_experiment(ptr_double ux, 
  const int *idx, 
  const __global double * restrict params) {
  double amplitude = params[0];
  double width = params[1];
  double centrex = params[2];
  double centrey = params[3];
  double centrez = params[4];
  double x = (double) idx[0];
  double y = (double) idx[1];
  double z = (double) idx[2];
  double r_sqrd = (x-centrex)*(x-centrex) +
                  (y-centrey)*(y-centrey) +
                  (z-centrez)*(z-centrez);
  OPS_ACCS(ux, 0,0,0) = amplitude * exp(-r_sqrd / (2 * width * width));
}


__kernel void ops_bump_experiment(
__global double* restrict arg0,
__global const double* restrict arg2,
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
      ptr_double ptr0 = { &arg0[base0 + idx_x * 1*1 + idx_y * 1*1 * xdim0_bump_experiment + idx_z * 1*1 * xdim0_bump_experiment * ydim0_bump_experiment], xdim0_bump_experiment, ydim0_bump_experiment};
      bump_experiment(ptr0,
                         arg_idx,
                         arg2);
  }

}

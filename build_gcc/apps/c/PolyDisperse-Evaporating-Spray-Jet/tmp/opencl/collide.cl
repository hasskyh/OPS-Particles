// Auto-generated at 2026-12-03 21:33:30.777648 by ops-translator legacy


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

void collide(const ptrm_double f,    
  ptrm_double f_copy,    
  const ptr_double rho,    
  const ptr_double ux,    
  const ptr_double uy,    
  const ptr_double uz,    
  const __global int * restrict cx,    
  const __global int * restrict cy,    
  const __global int * restrict cz,    
  const __global double * restrict w,    
  const double *tau) {

  double u_x = OPS_ACCS(ux, 0,0,0);
  double u_y = OPS_ACCS(uy, 0,0,0);
  double u_z = OPS_ACCS(uz, 0,0,0);
  double density = OPS_ACCS(rho, 0,0,0);

  double uu = u_x*u_x
    + u_y*u_y
    + u_z*u_z;

  for (int i = 0; i < 27; i++) {
    double cu = cx[i]*OPS_ACCS(ux, 0,0,0)
    + cy[i]*OPS_ACCS(uy, 0,0,0)
    + cz[i]*OPS_ACCS(uz, 0,0,0);

    double fi = OPS_ACCM(f, i,0,0,0);

    double f_eq_i = w[i] * density *
      (1 + 3*cu + 4.5*cu*cu - 1.5*uu);

    OPS_ACCM(f_copy, i,0,0,0) = fi - (fi - f_eq_i)/(*tau);
  }
}


__kernel void ops_collide(
__global const double* restrict arg0,
__global double* restrict arg1,
__global const double* restrict arg2,
__global const double* restrict arg3,
__global const double* restrict arg4,
__global const double* restrict arg5,
__global const int* restrict arg6,
__global const int* restrict arg7,
__global const int* restrict arg8,
__global const double* restrict arg9,
const double arg10,
const int base0,
const int base1,
const int base2,
const int base3,
const int base4,
const int base5,
const int size0,
const int size1,
const int size2 ){


  int idx_y = get_global_id(1);
  int idx_z = get_global_id(2);
  int idx_x = get_global_id(0);

  if (idx_x < size0 && idx_y < size1 && idx_z < size2) {
      #ifdef OPS_SOA
      const ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_collide + idx_z * 1*27 * xdim0_collide * ydim0_collide], xdim0_collide, ydim0_collide, zdim0_collide};
      #else
      const ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_collide + idx_z * 1*27 * xdim0_collide * ydim0_collide], xdim0_collide, ydim0_collide, 27};
      #endif
      #ifdef OPS_SOA
      ptrm_double ptr1 = { &arg1[base1 + idx_x * 1*27 + idx_y * 1*27 * xdim1_collide + idx_z * 1*27 * xdim1_collide * ydim1_collide], xdim1_collide, ydim1_collide, zdim1_collide};
      #else
      ptrm_double ptr1 = { &arg1[base1 + idx_x * 1*27 + idx_y * 1*27 * xdim1_collide + idx_z * 1*27 * xdim1_collide * ydim1_collide], xdim1_collide, ydim1_collide, 27};
      #endif
      const ptr_double ptr2 = { &arg2[base2 + idx_x * 1*1 + idx_y * 1*1 * xdim2_collide + idx_z * 1*1 * xdim2_collide * ydim2_collide], xdim2_collide, ydim2_collide};
      const ptr_double ptr3 = { &arg3[base3 + idx_x * 1*1 + idx_y * 1*1 * xdim3_collide + idx_z * 1*1 * xdim3_collide * ydim3_collide], xdim3_collide, ydim3_collide};
      const ptr_double ptr4 = { &arg4[base4 + idx_x * 1*1 + idx_y * 1*1 * xdim4_collide + idx_z * 1*1 * xdim4_collide * ydim4_collide], xdim4_collide, ydim4_collide};
      const ptr_double ptr5 = { &arg5[base5 + idx_x * 1*1 + idx_y * 1*1 * xdim5_collide + idx_z * 1*1 * xdim5_collide * ydim5_collide], xdim5_collide, ydim5_collide};
      collide(ptr0,
                 ptr1,
                 ptr2,
                 ptr3,
                 ptr4,
                 ptr5,
                 arg6,
                 arg7,
                 arg8,
                 arg9,
                 &arg10);
  }

}

// Auto-generated at 2026-11-04 18:17:38.402863 by ops-translator legacy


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

void macro(const ptrm_double f,   
  ptr_double rho,   
  ptr_double ux,   
  ptr_double uy,   
  ptr_double uz,   
  const __global int * restrict cx,   
  const __global int * restrict cy,   
  const __global int * restrict cz) {

  double rho_acc = 0;
  for (int i = 0; i < 27; i++) {
    rho_acc += OPS_ACCM(f, i,0,0,0);
  }
  OPS_ACCS(rho, 0,0,0) = rho_acc;

  double mx = 0;
  for (int i = 0; i < 27; i++) {
    mx += OPS_ACCM(f, i,0,0,0)*cx[i];
  }
  OPS_ACCS(ux, 0,0,0) = mx / rho_acc;

  double my = 0;
  for (int i = 0; i < 27; i++) {
    my += OPS_ACCM(f, i,0,0,0)*cy[i];
  }
  OPS_ACCS(uy, 0,0,0) = my / rho_acc;

  double mz = 0;
  for (int i = 0; i < 27; i++) {
    mz += OPS_ACCM(f, i,0,0,0)*cz[i];
  }
  OPS_ACCS(uz, 0,0,0) = mz / rho_acc;
}


__kernel void ops_macro(
__global const double* restrict arg0,
__global double* restrict arg1,
__global double* restrict arg2,
__global double* restrict arg3,
__global double* restrict arg4,
__global const int* restrict arg5,
__global const int* restrict arg6,
__global const int* restrict arg7,
const int base0,
const int base1,
const int base2,
const int base3,
const int base4,
const int size0,
const int size1,
const int size2 ){


  int idx_y = get_global_id(1);
  int idx_z = get_global_id(2);
  int idx_x = get_global_id(0);

  if (idx_x < size0 && idx_y < size1 && idx_z < size2) {
      #ifdef OPS_SOA
      const ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_macro + idx_z * 1*27 * xdim0_macro * ydim0_macro], xdim0_macro, ydim0_macro, zdim0_macro};
      #else
      const ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_macro + idx_z * 1*27 * xdim0_macro * ydim0_macro], xdim0_macro, ydim0_macro, 27};
      #endif
      ptr_double ptr1 = { &arg1[base1 + idx_x * 1*1 + idx_y * 1*1 * xdim1_macro + idx_z * 1*1 * xdim1_macro * ydim1_macro], xdim1_macro, ydim1_macro};
      ptr_double ptr2 = { &arg2[base2 + idx_x * 1*1 + idx_y * 1*1 * xdim2_macro + idx_z * 1*1 * xdim2_macro * ydim2_macro], xdim2_macro, ydim2_macro};
      ptr_double ptr3 = { &arg3[base3 + idx_x * 1*1 + idx_y * 1*1 * xdim3_macro + idx_z * 1*1 * xdim3_macro * ydim3_macro], xdim3_macro, ydim3_macro};
      ptr_double ptr4 = { &arg4[base4 + idx_x * 1*1 + idx_y * 1*1 * xdim4_macro + idx_z * 1*1 * xdim4_macro * ydim4_macro], xdim4_macro, ydim4_macro};
      macro(ptr0,
               ptr1,
               ptr2,
               ptr3,
               ptr4,
               arg5,
               arg6,
               arg7);
  }

}

// Auto-generated at 2026-12-06 14:23:12.687576 by ops-translator legacy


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

void set_equilibrium(ptrm_double f,    
  const ptr_double rho,    
  const ptr_double ux,    
  const ptr_double uy,    
  const ptr_double uz,    
  const __global int * restrict cx,    
  const __global int * restrict cy,    
  const __global int * restrict cz,    
  const __global double * restrict w) {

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

    OPS_ACCM(f, i,0,0,0) = w[i] * density *
      (1 + 3*cu + 4.5*cu*cu - 1.5*uu);
  }
}


__kernel void ops_set_equilibrium(
__global double* restrict arg0,
__global const double* restrict arg1,
__global const double* restrict arg2,
__global const double* restrict arg3,
__global const double* restrict arg4,
__global const int* restrict arg5,
__global const int* restrict arg6,
__global const int* restrict arg7,
__global const double* restrict arg8,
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
      ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_set_equilibrium + idx_z * 1*27 * xdim0_set_equilibrium * ydim0_set_equilibrium], xdim0_set_equilibrium, ydim0_set_equilibrium, zdim0_set_equilibrium};
      #else
      ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_set_equilibrium + idx_z * 1*27 * xdim0_set_equilibrium * ydim0_set_equilibrium], xdim0_set_equilibrium, ydim0_set_equilibrium, 27};
      #endif
      const ptr_double ptr1 = { &arg1[base1 + idx_x * 1*1 + idx_y * 1*1 * xdim1_set_equilibrium + idx_z * 1*1 * xdim1_set_equilibrium * ydim1_set_equilibrium], xdim1_set_equilibrium, ydim1_set_equilibrium};
      const ptr_double ptr2 = { &arg2[base2 + idx_x * 1*1 + idx_y * 1*1 * xdim2_set_equilibrium + idx_z * 1*1 * xdim2_set_equilibrium * ydim2_set_equilibrium], xdim2_set_equilibrium, ydim2_set_equilibrium};
      const ptr_double ptr3 = { &arg3[base3 + idx_x * 1*1 + idx_y * 1*1 * xdim3_set_equilibrium + idx_z * 1*1 * xdim3_set_equilibrium * ydim3_set_equilibrium], xdim3_set_equilibrium, ydim3_set_equilibrium};
      const ptr_double ptr4 = { &arg4[base4 + idx_x * 1*1 + idx_y * 1*1 * xdim4_set_equilibrium + idx_z * 1*1 * xdim4_set_equilibrium * ydim4_set_equilibrium], xdim4_set_equilibrium, ydim4_set_equilibrium};
      set_equilibrium(ptr0,
                         ptr1,
                         ptr2,
                         ptr3,
                         ptr4,
                         arg5,
                         arg6,
                         arg7,
                         arg8);
  }

}

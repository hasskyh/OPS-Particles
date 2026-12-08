// Auto-generated at 2026-12-08 00:14:18.650081 by ops-translator legacy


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

void pressurised_boundary(ptrm_double f_copy,     
  const ptr_double rho,     
  const ptr_double ux,     
  const ptr_double uy,     
  const ptr_double uz,     
  const __global int * restrict cx,     
  const __global int * restrict cy,     
  const __global int * restrict cz,     
  const __global double * restrict w,     
  const int *idx,     
  const __global int * restrict dims) {
  int ox = idx[0] < 0 ? 1 : (idx[0] >= dims[0] ? -1 : 0);
  int oy = idx[1] < 0 ? 1 : (idx[1] >= dims[1] ? -1 : 0);
  int oz = idx[2] < 0 ? 1 : (idx[2] >= dims[2] ? -1 : 0);
  if (ox == 0 && oy == 0 && oz == 0) return;

  double u_x = OPS_ACCS(ux, ox,oy,oz);
  double u_y = OPS_ACCS(uy, ox,oy,oz);
  double u_z = OPS_ACCS(uz, ox,oy,oz);
  double density = OPS_ACCS(rho, ox,oy,oz);

  double uu = u_x*u_x
    + u_y*u_y
    + u_z*u_z;

  for (int i = 0; i < 27; i++) {
    double cu = cx[i]*u_x
    + cy[i]*u_y
    + cz[i]*u_z;

    double f_eq_n = w[i] * density *
      (1 + 3*cu + 4.5*cu*cu - 1.5*uu);
    double f_eq_b = w[i] * 1 *
      (1 + 3*cu + 4.5*cu*cu - 1.5*uu);

    OPS_ACCM(f_copy, i,0,0,0) = f_eq_b + (OPS_ACCM(f_copy, i,ox,oy,oz) - f_eq_n);
  }
}


__kernel void ops_pressurised_boundary(
__global double* restrict arg0,
__global const double* restrict arg1,
__global const double* restrict arg2,
__global const double* restrict arg3,
__global const double* restrict arg4,
__global const int* restrict arg5,
__global const int* restrict arg6,
__global const int* restrict arg7,
__global const double* restrict arg8,
__global const int* restrict arg10,
const int base0,
const int base1,
const int base2,
const int base3,
const int base4,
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
      ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_pressurised_boundary + idx_z * 1*27 * xdim0_pressurised_boundary * ydim0_pressurised_boundary], xdim0_pressurised_boundary, ydim0_pressurised_boundary, zdim0_pressurised_boundary};
      #else
      ptrm_double ptr0 = { &arg0[base0 + idx_x * 1*27 + idx_y * 1*27 * xdim0_pressurised_boundary + idx_z * 1*27 * xdim0_pressurised_boundary * ydim0_pressurised_boundary], xdim0_pressurised_boundary, ydim0_pressurised_boundary, 27};
      #endif
      const ptr_double ptr1 = { &arg1[base1 + idx_x * 1*1 + idx_y * 1*1 * xdim1_pressurised_boundary + idx_z * 1*1 * xdim1_pressurised_boundary * ydim1_pressurised_boundary], xdim1_pressurised_boundary, ydim1_pressurised_boundary};
      const ptr_double ptr2 = { &arg2[base2 + idx_x * 1*1 + idx_y * 1*1 * xdim2_pressurised_boundary + idx_z * 1*1 * xdim2_pressurised_boundary * ydim2_pressurised_boundary], xdim2_pressurised_boundary, ydim2_pressurised_boundary};
      const ptr_double ptr3 = { &arg3[base3 + idx_x * 1*1 + idx_y * 1*1 * xdim3_pressurised_boundary + idx_z * 1*1 * xdim3_pressurised_boundary * ydim3_pressurised_boundary], xdim3_pressurised_boundary, ydim3_pressurised_boundary};
      const ptr_double ptr4 = { &arg4[base4 + idx_x * 1*1 + idx_y * 1*1 * xdim4_pressurised_boundary + idx_z * 1*1 * xdim4_pressurised_boundary * ydim4_pressurised_boundary], xdim4_pressurised_boundary, ydim4_pressurised_boundary};
      pressurised_boundary(ptr0,
                              ptr1,
                              ptr2,
                              ptr3,
                              ptr4,
                              arg5,
                              arg6,
                              arg7,
                              arg8,
                              arg_idx,
                              arg10);
  }

}

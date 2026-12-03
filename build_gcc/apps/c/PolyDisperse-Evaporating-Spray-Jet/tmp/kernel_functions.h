/*
 * kernel_functions.h
 *
 *  Created on: OCT 29, 2026
 *      Author: hasskyh
 */

#ifndef KERNEL_FUNCTIONS_H_
#define KERNEL_FUNCTIONS_H_
#include <cmath>

// Trilinear interpolation of nodal data to a point inside a grid cell.
//
// The 8 nodes of the cell must be ordered
//   0:(0,0,0) 1:(1,0,0) 2:(1,1,0) 3:(0,1,0)
//   4:(0,0,1) 5:(1,0,1) 6:(1,1,1) 7:(0,1,1)
// (offsets in x,y,z from the lower corner), which matches S3D_8pt in pdesj.cpp.
// dx is the (uniform) cell size.
inline double interpolate_data_to_elem(const double data[8], const double x_int[3],
                                       const double xf[8], const double yf[8],
                                       const double zf[8], double dx) {

  // Cell centre
  double xcm = (xf[0] + xf[1]) * 0.5;
  double ycm = (yf[0] + yf[3]) * 0.5;
  double zcm = (zf[0] + zf[4]) * 0.5;

  // Local coordinates in [-1, 1]
  double xi   = (x_int[0] - xcm) / (0.5 * dx);
  double eta  = (x_int[1] - ycm) / (0.5 * dx);
  double zeta = (x_int[2] - zcm) / (0.5 * dx);

  // Node signs in local coordinates, same ordering as above
  static const double sx[8] = {-1,  1,  1, -1, -1,  1,  1, -1};
  static const double sy[8] = {-1, -1,  1,  1, -1, -1,  1,  1};
  static const double sz[8] = {-1, -1, -1, -1,  1,  1,  1,  1};

  double result = 0.0;
  for (int n = 0; n < 8; n++) {
    double N = 0.125 * (1. + sx[n] * xi)
                     * (1. + sy[n] * eta)
                     * (1. + sz[n] * zeta);
    result += N * data[n];
  }
  return result;
}
#endif

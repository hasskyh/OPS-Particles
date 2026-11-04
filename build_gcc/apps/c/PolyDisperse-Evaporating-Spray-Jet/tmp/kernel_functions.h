/*
 * kernel_functions.h
 *
 *  Created on: OCT 29, 2026
 *      Author: hasskyh
 */

#ifndef KERNEL_FUNCTIONS_H_
#define KERNEL_FUNCTIONS_H_
#include <cmath>

inline double sum_rho(double data[], double x_int[],
                      double xf[], double yf[], double  dx)
{ return 0.0; }


inline double interpolate_data_to_elem(double data[], double x_int[],
                                       double xf[], double yf[], double  dx) {

  double xcm = (xf[0] + xf[1]) * 0.5;
  double ycm = (yf[0] + yf[2]) * 0.5;

  double xi = (x_int[0] - xcm) / (0.5 * dx);
  double nu = (x_int[1] - ycm) / (0.5 * dx);

  double N1, N2, N3, N4;

  N1 = 0.25 * (1. - xi) * (1. - nu);
  N2 = 0.25 * (1. + xi) * (1. - nu);
  N3 = 0.25 * (1. + xi) * (1. + nu);
  N4 = 0.25 * (1. - xi) * (1. + nu);
/*
  printf("1-xi 1 + nu = [%12.9e %12.9e]\n", 1-xi, 1 + nu);
  printf("xi = %12.9e nu = %12.9e\n", xi, nu);
  printf("N1 = %12.9e N2 = %12.9e N3 = %12.9e N4 = %12.9e\n",
         N1, N2, N3, N4);
*/
  return data[0] * N1 + data[1] * N2 + data[2] * N3 + data[3] * N4;
}
#endif

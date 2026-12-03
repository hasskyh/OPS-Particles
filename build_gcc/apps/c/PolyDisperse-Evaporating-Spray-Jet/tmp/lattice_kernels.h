//Kernels for lattice-boltzmann demo app
#include <math.h>
#include "kernel_functions.h"


void set_zero(ACC<double> &A) {
  A(0,0,0) = 0.0;
}

void set_one(ACC<double> &A) {
  A(0,0,0) = 1.0;
}

void set_val(ACC<double> &A, const double *val) {
  A(0,0,0) = *val;
}

void apply_stencil(const ACC<double> &A, 
  ACC<double> &Anew, double *error) {
  Anew(0,0,0) = 0.25f * ( A(1,0,0) + A(-1,0,0)
      + A(0,-1,0) + A(0,1,0) + A(1,0,-1) + A(-1,0,-1)
      + A(0,-1,-1) + A(0,1,-1) + A(1,0,1) + A(-1,0,1)
      + A(0,-1,1) + A(0,1,1));
  *error = fmax( *error, fabs(Anew(0,0,0)-A(0,0,0)));
}

void set_equilibrium(ACC<double> &f,
  const ACC<double> &rho, 
  const ACC<double> &ux, 
  const ACC<double> &uy, 
  const ACC<double> &uz, 
  const int *cx, 
  const int *cy,
  const int *cz, 
  const double *w) {

  double u_x = ux(0,0,0);
  double u_y = uy(0,0,0);
  double u_z = uz(0,0,0);
  double density = rho(0,0,0);

  double uu = u_x*u_x 
    + u_y*u_y
    + u_z*u_z;

  for (int i = 0; i < 27; i++) {
    double cu = cx[i]*ux(0,0,0) 
    + cy[i]*uy(0,0,0) 
    + cz[i]*uz(0,0,0);

    f(i,0,0,0) = w[i] * density * 
      (1 + 3*cu + 4.5*cu*cu - 1.5*uu);
  }
}


void macro(const ACC<double> &f, 
  ACC<double> &rho, 
  ACC<double> &ux, 
  ACC<double> &uy, 
  ACC<double> &uz, 
  const int *cx, 
  const int *cy,
  const int *cz) {

  double rho_acc = 0;
  for (int i = 0; i < 27; i++) {
    rho_acc += f(i,0,0,0);
  }
  rho(0,0,0) = rho_acc;

  double mx = 0;
  for (int i = 0; i < 27; i++) {
    mx += f(i,0,0,0)*cx[i];
  }
  ux(0,0,0) = mx / rho_acc;

  double my = 0;
  for (int i = 0; i < 27; i++) {
    my += f(i,0,0,0)*cy[i];
  }
  uy(0,0,0) = my / rho_acc;

  double mz = 0;
  for (int i = 0; i < 27; i++) {
    mz += f(i,0,0,0)*cz[i];
  }
  uz(0,0,0) = mz / rho_acc;
}


void collide(const ACC<double> &f,
  ACC<double> &f_copy,
  const ACC<double> &rho, 
  const ACC<double> &ux, 
  const ACC<double> &uy, 
  const ACC<double> &uz, 
  const int *cx, 
  const int *cy,
  const int *cz, 
  const double *w,
  const double *tau) {
  
  double u_x = ux(0,0,0);
  double u_y = uy(0,0,0);
  double u_z = uz(0,0,0);
  double density = rho(0,0,0);

  double uu = u_x*u_x 
    + u_y*u_y
    + u_z*u_z;

  for (int i = 0; i < 27; i++) {
    double cu = cx[i]*ux(0,0,0) 
    + cy[i]*uy(0,0,0) 
    + cz[i]*uz(0,0,0);

    double fi = f(i,0,0,0);

    double f_eq_i = w[i] * density * 
      (1 + 3*cu + 4.5*cu*cu - 1.5*uu);

    f_copy(i,0,0,0) = fi - (fi - f_eq_i)/(*tau);
  }
}

void stream(ACC<double> &f,
  const ACC<double> &f_copy, 
  const int *cx, 
  const int *cy,
  const int *cz) {
  
  for (int i = 0; i < 27; i++) {
    f(i,0,0,0) = f_copy(i, -cx[i], -cy[i], -cz[i]);
  }
}

void bump_experiment(ACC<double> &ux,
  const int *idx,
  const double *params) {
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
  ux(0,0,0) = amplitude * exp(-r_sqrd / (2 * width * width));
}

// This copies the nearest neighbour cell into the boundary cells, aka an open boundary
void open_boundary(ACC<double> &f,
                   const int *idx,
                   const int *dims) {
  int ox = idx[0] < 0 ? 1 : (idx[0] >= dims[0] ? -1 : 0);
  int oy = idx[1] < 0 ? 1 : (idx[1] >= dims[1] ? -1 : 0);
  int oz = idx[2] < 0 ? 1 : (idx[2] >= dims[2] ? -1 : 0);

  for (int i = 0; i < 27; i++) f(i,0,0,0) = f(i,ox,oy,oz);
}

void inlet(ACC<double> &f, const int *idx, double *params,
  const int *cx, const int *cy, const int *cz, const double *w) {

  const double centre_y = params[0];
  const double centre_z = params[1];
  const double radius   = params[2];
  const double u_inlet  = params[3];
  const double density  = params[4];

  const double dy = idx[1] - centre_y;
  const double dz = idx[2] - centre_z;

  if (dy*dy + dz*dz <= radius*radius) {
    const double uu = u_inlet * u_inlet;

    for (int i = 0; i < 27; i++) {
      double cu = cx[i] * u_inlet;

      f(i,0,0,0) = w[i] * density *
        (1 + 3*cu + 4.5*cu*cu - 1.5*uu);
    }
  }
}

void spawn_particles(ACC<double> &f, const int *idx, double *params,
  const int *cx, const int *cy, const int *cz, const double *w) {

  const double centre_y = params[0];
  const double centre_z = params[1];
  const double radius   = params[2];
  const double u_inlet  = params[3];
  const double density  = params[4];

  const double dy = idx[1] - centre_y;
  const double dz = idx[2] - centre_z;

  if (dy*dy + dz*dz <= radius*radius) {
    const double uu = u_inlet * u_inlet;

    for (int i = 0; i < 27; i++) {
      double cu = cx[i] * u_inlet;

      f(i,0,0,0) = w[i] * density *
        (1 + 3*cu + 4.5*cu*cu - 1.5*uu);
    }
  }
}
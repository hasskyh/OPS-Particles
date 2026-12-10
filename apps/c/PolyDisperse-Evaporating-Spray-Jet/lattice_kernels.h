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

void pressurised_boundary(ACC<double> &f_copy,
                          const ACC<double> &rho,
                          const ACC<double> &ux,
                          const ACC<double> &uy,
                          const ACC<double> &uz,
                          const int *cx,
                          const int *cy,
                          const int *cz,
                          const double *w,
                          const int *idx,
                          const int *dims) {
  int ox = idx[0] < 0 ? 1 : (idx[0] >= dims[0] ? -1 : 0);
  int oy = idx[1] < 0 ? 1 : (idx[1] >= dims[1] ? -1 : 0);
  int oz = idx[2] < 0 ? 1 : (idx[2] >= dims[2] ? -1 : 0);
  if (ox != 0 || oy != 0 || oz != 0) {
    double u_x = ux(ox,oy,oz);
    double u_y = uy(ox,oy,oz);
    double u_z = uz(ox,oy,oz);
    double density = rho(ox,oy,oz);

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

      f_copy(i,0,0,0) = f_eq_b + (f_copy(i,ox,oy,oz) - f_eq_n);
    }
  }
}

void closed(ACC<double>&f_copy,
		     const ACC<double> &rho,
		     const ACC<double> &ux,
		     const ACC<double> &uy,
		     const ACC<double> &uz,
		     const int *cx,
		     const int *cy,
		     const int *cz,
		     const double *w,
		     const int *idx,
		     const int *dims) {
  int ox = idx[0] < dims[0] ? 1 : (idx[0] >= dims[1] ? -1 : 0);
  int oy = idx[1] < dims[2] ? 1 : (idx[1] >= dims[3] ? -1 : 0);
  int oz = idx[2] < dims[4] ? 1 : (idx[2] >= dims[5] ? -1 : 0);
  if (ox != 0 || oy != 0 || oz != 0) {
    double u_x = ux(ox,oy,oz);
    double u_y = uy(ox,oy,oz);
    double u_z = uz(ox,oy,oz);
    double density = rho(ox,oy,oz);

    double uu = u_x*u_x
      + u_y*u_y
      + u_z*u_z;

    double uu_b = (1-ox*ox)*u_x*u_x
      + (1-oy*oy)*u_y*u_y
      + (1-oz*oz)*u_z*u_z;

    for (int i = 0; i < 27; i++) {
      double cu = cx[i]*u_x
        + cy[i]*u_y
        + cz[i]*u_z;

      double cu_b = (1-ox*ox)*cx[i]*u_x
        + (1-oy*oy)*cy[i]*u_y
        + (1-oz*oz)*cz[i]*u_z;

      double f_eq_n = w[i] * density *
        (1 + 3*cu + 4.5*cu*cu - 1.5*uu);
      double f_eq_b = w[i] * 1 *
        (1 + 3*cu_b + 4.5*cu_b*cu_b - 1.5*uu_b);

      f_copy(i,0,0,0) = f_eq_b + (f_copy(i,ox,oy,oz) - f_eq_n);
    }
  }
}

void closed_boundary(ACC<double> &f_copy,
		     const ACC<double> &rho,
		     const ACC<double> &ux,
		     const ACC<double> &uy,
		     const ACC<double> &uz,
		     const int *cx,
		     const int *cy,
		     const int *cz,
		     const double *w,
		     const int *idx,
		     const int *dims) {
  int ox = idx[0] < 0 ? 1 : (idx[0] >= dims[0] ? -1 : 0);
  int oy = idx[1] < 0 ? 1 : (idx[1] >= dims[1] ? -1 : 0);
  int oz = idx[2] < 0 ? 1 : (idx[2] >= dims[2] ? -1 : 0);
  if (ox != 0 || oy != 0 || oz != 0) {
    double u_x = ux(ox,oy,oz);
    double u_y = uy(ox,oy,oz);
    double u_z = uz(ox,oy,oz);
    double density = rho(ox,oy,oz);

    double uu = u_x*u_x
      + u_y*u_y
      + u_z*u_z;

    double uu_b = (1-ox*ox)*u_x*u_x
      + (1-oy*oy)*u_y*u_y
      + (1-oz*oz)*u_z*u_z;

    for (int i = 0; i < 27; i++) {
      double cu = cx[i]*u_x
        + cy[i]*u_y
        + cz[i]*u_z;

      double cu_b = (1-ox*ox)*cx[i]*u_x
        + (1-oy*oy)*cy[i]*u_y
        + (1-oz*oz)*cz[i]*u_z;

      double f_eq_n = w[i] * density *
        (1 + 3*cu + 4.5*cu*cu - 1.5*uu);
      double f_eq_b = w[i] * 1 *
        (1 + 3*cu_b + 4.5*cu_b*cu_b - 1.5*uu_b);

      f_copy(i,0,0,0) = f_eq_b + (f_copy(i,ox,oy,oz) - f_eq_n);
    }
  }
}


// params = {centre_y, centre_z, radius, u_inlet, density, timestep, noise_amp}
// noise_amp is the transverse velocity fluctuation as a fraction of u_inlet.
void inlet(ACC<double> &f, const int *idx, double *params,
  const int *cx, const int *cy, const int *cz, const double *w) {

  const double centre_y = params[0];
  const double centre_z = params[1];
  const double radius   = params[2];
  const double u_inlet  = params[3];
  const double density  = params[4];
  const unsigned int step = (unsigned int) params[5];
  const double noise_amp  = params[6];
  const auto hash_noise = [](unsigned int a, unsigned int b, unsigned int c,
                             unsigned int seed) {
    unsigned int h = a * 73856093u ^ b * 19349663u ^ c * 83492791u ^ seed * 2654435761u;
    h ^= h >> 16; h *= 0x7feb352dU;
    h ^= h >> 15; h *= 0x846ca68bU;
    h ^= h >> 16;
    return h * (2.0 / 4294967295.0) - 1.0;
  };

  const double dy = idx[1] - centre_y;
  const double dz = idx[2] - centre_z;

  if (dy*dy + dz*dz <= radius*radius) {
    // random transverse velocity, fresh every step and every cell
    const double u_y = noise_amp * u_inlet * hash_noise(idx[1], idx[2], step, 1u);
    const double u_z = noise_amp * u_inlet * hash_noise(idx[1], idx[2], step, 2u);
    const double uu  = u_inlet*u_inlet + u_y*u_y + u_z*u_z;

    for (int i = 0; i < 27; i++) {
      double cu = cx[i]*u_inlet + cy[i]*u_y + cz[i]*u_z;
      f(i,0,0,0) = w[i] * density * (1 + 3*cu + 4.5*cu*cu - 1.5*uu);
    }
  }
}

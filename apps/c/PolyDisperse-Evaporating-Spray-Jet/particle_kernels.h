// Kernels for particle data structures

#include "kernel_functions.h"

void init_particle_grid(ACC<double>& xf, const double *dx, const int *idx)  {
  xf(0, 0, 0, 0) = (*dx) * static_cast<double>(idx[0]);
  xf(1, 0, 0, 0) = (*dx) * static_cast<double>(idx[1]);
  xf(2, 0, 0, 0) = (*dx) * static_cast<double>(idx[2]);
}

void insert_particles(ACCP<double>& up) {
  up(0, 0) = 0.0;
  up(1, 0) = 0.0;
  up(2, 0) = 0.0;
}

int decide(int dim, double xmin[], double xmax[], double *xlocal,
              double *shape) {
  for (int i = 0; i < dim; i++) {
    if (xlocal[i] < xmin[i] || xlocal[i] > xmax[i])
      return 0;
  }

  return 1;
}

// Move particles. All quantities are in lattice units (dx = dt = 1).
// Particles that leave the domain are detected by the bounding box 
// and deleted in build_maps().
void update_particle_position(ACCP<double> &particle_pos,
                              const ACCP<double>& particle_vel,
                              const double *dt) {
  particle_pos(0, 0) += particle_vel(0, 0) * (*dt);
  particle_pos(1, 0) += particle_vel(1, 0) * (*dt);
  particle_pos(2, 0) += particle_vel(2, 0) * (*dt);
}


// One-way coupling: the particle takes the local fluid velocity, trilinearly
// interpolated from the 8 grid nodes of the cell that contains it.
void update_particle_velocity(ACCP<double>& vel_particle,
                              const ACCP<double>& position_particle,
                              const ACC<double>& u_x,
                              const ACC<double>& u_y,
                              const ACC<double>& u_z,
                              const ACC<double>& position_grid,
                              const double *dx) {

  // Node offsets (x,y,z) from the lower corner of the cell, in the order that
  // interpolate_data_to_elem() expects
  static const int ox[8] = {0, 1, 1, 0, 0, 1, 1, 0};
  static const int oy[8] = {0, 0, 1, 1, 0, 0, 1, 1};
  static const int oz[8] = {0, 0, 0, 0, 1, 1, 1, 1};

  double x_fl[8], y_fl[8], z_fl[8];
  double u_x_fl[8], u_y_fl[8], u_z_fl[8];
  double xint[3];

  for (int n = 0; n < 8; n++) {
    x_fl[n] = position_grid(0, ox[n], oy[n], oz[n]);
    y_fl[n] = position_grid(1, ox[n], oy[n], oz[n]);
    z_fl[n] = position_grid(2, ox[n], oy[n], oz[n]);

    u_x_fl[n] = u_x(0, ox[n], oy[n], oz[n]);
    u_y_fl[n] = u_y(0, ox[n], oy[n], oz[n]);
    u_z_fl[n] = u_z(0, ox[n], oy[n], oz[n]);
  }

  xint[0] = position_particle(0, 0);
  xint[1] = position_particle(1, 0);
  xint[2] = position_particle(2, 0);

  vel_particle(0, 0) = interpolate_data_to_elem(u_x_fl, xint, x_fl, y_fl, z_fl, *dx);
  vel_particle(1, 0) = interpolate_data_to_elem(u_y_fl, xint, x_fl, y_fl, z_fl, *dx);
  vel_particle(2, 0) = interpolate_data_to_elem(u_z_fl, xint, x_fl, y_fl, z_fl, *dx);
}

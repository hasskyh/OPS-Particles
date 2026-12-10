
// Auto-generated at 2026-12-10 18:43:19.436778 by ops-translator

void ops_init_backend();

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <string.h>

#define OPS_3D
#include "ops_lib_core.h"
#include <ops_particle_seq.h>
/* ops_par_loop declarations */

void ops_par_loop_init_particle_grid(char const *, ops_block, int, int*, ops_arg, ops_arg, ops_arg);

void ops_par_loop_set_one(char const *, ops_block, int, int*, ops_arg);

void ops_par_loop_set_val(char const *, ops_block, int, int*, ops_arg, ops_arg);

void ops_par_loop_set_zero(char const *, ops_block, int, int*, ops_arg);

void ops_par_loop_set_equilibrium(char const *, ops_block, int, int*, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg);

void ops_par_loop_collide(char const *, ops_block, int, int*, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg);

void ops_par_loop_closed_boundary(char const *, ops_block, int, int*, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg);

void ops_par_loop_pressurised_boundary(char const *, ops_block, int, int*, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg);

void ops_par_loop_closed(char const *, ops_block, int, int*, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg);

void ops_par_loop_inlet(char const *, ops_block, int, int*, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg);

void ops_par_loop_stream(char const *, ops_block, int, int*, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg);

void ops_par_loop_macro(char const *, ops_block, int, int*, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg, ops_arg);

#include "ops_particle_insert_del.h"
#include "particle_kernels.h"
#include "lattice_kernels.h"
#include "kernel_functions.h"

void output_grid_dat(ops_dat *group,
  int timestep) {
  //Assume rho, x, y, z
  std::string rho_out = "data/rho_timestep_" + std::to_string(timestep) + ".txt";
  std::string x_out = "data/x_timestep_" + std::to_string(timestep) + ".txt";
  std::string y_out = "data/y_timestep_" + std::to_string(timestep) + ".txt";
  std::string z_out = "data/z_timestep_" + std::to_string(timestep) + ".txt";

  ops_print_dat_to_txtfile(group[0], rho_out.c_str());
  ops_print_dat_to_txtfile(group[1], x_out.c_str());
  ops_print_dat_to_txtfile(group[2], y_out.c_str());
  ops_print_dat_to_txtfile(group[3], z_out.c_str());
}

// Insert npart particles at random positions inside the inlet disc, just
// downstream of the inlet plane. Positions are in lattice units.
// inlet = {centre_y, centre_z, radius}
void spawn_particles(int npart, double x_pos, const double *inlet,
                     ops_particle particle, ops_dat particle_vel,
                     ops_particle_mapping map) {
  const double pi = 3.14159265358979323846;
  std::vector<double> xpos(3 * npart);
  for (int p = 0; p < npart; p++) {
    // uniform over the disc
    double r = inlet[2] * sqrt((double) rand() / RAND_MAX);
    double theta = 2.0 * pi * ((double) rand() / RAND_MAX);
    xpos[3 * p]     = x_pos;
    xpos[3 * p + 1] = inlet[0] + r * cos(theta);
    xpos[3 * p + 2] = inlet[1] + r * sin(theta);
  }

  ops_particle_insert(insert_particles, "insert particles", decide, particle, 0, 3,
                      npart, xpos.data(), nullptr,
                      ops_arg_dat_particle(particle_vel, 3, "double", particle, map, OPS_WRITE));
}

// Rebuild particle-to-grid maps and delete particles that have left the domain
void build_maps(ops_particle particle, int timestep) {
  int decide = ops_particle_update_map_lists_actual_hybrid(particle);
  if (decide) {
    ops_particle_remove_delete_maps(particle, 1);
    ops_particle_reset_flags(particle, true);
  }
}

int main(int argc, char ** argv) {
    ops_init(argc, argv, 1);
	ops_init_backend();


    //==========================================================
    // Set up variables
    //==========================================================
    int Nsteps = 1000;
    int output_interval = 20;

    ops_block lb_block = ops_decl_block(3, "lattice-boltzmann_grid");
    int xmax = 192;
    int ymax = 64;
    int zmax = 64;
    ops_decl_const2("xmax",1,"int",&xmax);
    ops_decl_const2("ymax",1,"int",&ymax);
    ops_decl_const2("zmax",1,"int",&zmax);

    int size[] = {xmax, ymax, zmax};
    int base[] = {0, 0, 0}; //Zero indexed

    // The lattice runs in lattice units (cell size 1, time step 1), so the
    // particles use the same units: positions in cells, velocities in cells/step.
    double dx = 1.0;
    double dt = 1.0;

    int d_m[]  = {-1,-1,-1};     // max boundary depths in the negative direction
    int d_p[]  = { 1, 1, 1};     // max boundary depths in the positive direction

    const double velocity_val = 0.01;
    const double tau = 0.55;

    double *temp_dbl = NULL;

    double w_d3q27[27];

    // Fixed Lattice directions
    int c_x[27];
    int c_y[27];
    int c_z[27];
    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {
        for (int k = -1; k <= 1; k++) {
          int n = (i+1)*9+(j+1)*3+(k+1);
          c_x[n] = i;
          c_y[n] = j;
          c_z[n] = k;

          w_d3q27[n] = 1;
          if (i == 0) {
            w_d3q27[n] *= 2.0 / 3.0;
          } else {
            w_d3q27[n] *= 1.0 / 6.0;
          }
          if (j == 0) {
            w_d3q27[n] *= 2.0 / 3.0;
          } else {
            w_d3q27[n] *= 1.0 / 6.0;
          }
          if (k == 0) {
            w_d3q27[n] *= 2.0 / 3.0;
          } else {
            w_d3q27[n] *= 1.0 / 6.0;
          }
        }
      }
    }

    //===========================================================
    // Set up OPS data structures
    //===========================================================

    ops_dat rho     = ops_decl_dat(lb_block, 1, size, base, d_m, d_p, temp_dbl, "double", "rho");
    // Fluid velocity
    ops_dat u_x     = ops_decl_dat(lb_block, 1, size, base, d_m, d_p, temp_dbl, "double", "ux");
    ops_dat u_y     = ops_decl_dat(lb_block, 1, size, base, d_m, d_p, temp_dbl, "double", "uy");
    ops_dat u_z     = ops_decl_dat(lb_block, 1, size, base, d_m, d_p, temp_dbl, "double", "uz");

    ops_dat group[] = { rho, u_x, u_y, u_z };

    ops_dat temperature = ops_decl_dat(lb_block, 1, size, base, d_m, d_p, temp_dbl, "double", "temperature");
    ops_dat pressure    = ops_decl_dat(lb_block, 1, size, base, d_m, d_p, temp_dbl, "double", "pressure");

    ops_dat f = ops_decl_dat(lb_block, 27, size, base, d_m, d_p, temp_dbl, "double", "f");
    ops_dat f_copy = ops_decl_dat(lb_block, 27, size, base, d_m, d_p, temp_dbl, "double", "f_copy");

    int s3d_00[] = {0,0,0};
    ops_stencil S3D_1pt = ops_decl_stencil(3, 1, s3d_00, "1pt");
    int s3d_27[] = {        -1,1,0,    0,1,0,    1,1,0,
                            -1,0,0,    0,0,0,    1,0,0,
                            -1,-1,0,   0,-1,0,   1,-1,0,

                            -1,1,-1,   0,1,-1,   1,1,-1,
                            -1,0,-1,   0,0,-1,   1,0,-1,
                            -1,-1,-1,  0,-1,-1,  1,-1,-1,

                            -1,1,1,    0,1,1,    1,1,1,
                            -1,0,1,    0,0,1,    1,0,1,
                            -1,-1,1,   0,-1,1,   1,-1,1
    };
    ops_stencil S3D_27 = ops_decl_stencil(3, 27, s3d_27, "27pt");

    // The 8 corner nodes of a cell, in the order used by interpolate_data_to_elem
    int s3d_8pt[] = {0,0,0, 1,0,0, 1,1,0, 0,1,0, 0,0,1, 1,0,1, 1,1,1, 0,1,1};
    ops_stencil S3D_8pt = ops_decl_stencil(3, 8, s3d_8pt, "8pt");

    //===========================================================
    // Set up particle data structures
    //===========================================================

    int d_mz[] = {0, 0, 0};
    int d_pz[] = {0, 0, 0};

    // This grid is used to store particle information
    ops_dat position_grid = ops_decl_dat(lb_block, 3, size, base, d_mz, d_pz, temp_dbl, "double", "position_grid");

    double dx_box[] = {0., 0., 0.};
    BoundingBox *bounding_box = ops_create_bounding_box(lb_block, position_grid, 3, dx_box);

    ops_particle particle = ops_decl_particle(lb_block, "markers", bounding_box);
    ops_dat particle_pos = ops_decl_particle_pos_dat(particle, 3, base, temp_dbl, "double", "part_coords");
    ops_dat particle_vel = ops_decl_particle_dat(particle, 3, base, temp_dbl, "double", "part_vels");
    ops_particle_mapping  map = ops_decl_mapping(particle, position_grid, nullptr,
                                                 S3D_1pt, OPS_WITH_VIRTUAL, OPS_CONST_SHAPE,
                                                 OPS_UNIFORM_STAG, dx, 1);

    //============================================================
    // Initialise data structures
    //============================================================
    ops_partition("");

    int full_range[] = {-1,xmax+1, -1,ymax+1, -1,zmax+1};
    int interior[] = {0,xmax, 0,ymax, 0,zmax};
    int left_wall[] = {-1,0, 0,ymax, 0,zmax};
    int right_wall[] = {xmax,xmax+1, 0,ymax, 0,zmax};
    int mid_column[] = {29,41, 0,ymax, (zmax/2 - 4),(zmax/2 + 4)};
    ops_par_loop_init_particle_grid("init particles", lb_block, 3, interior,
              ops_arg_dat(position_grid, 3, S3D_1pt, "double", OPS_WRITE),
              ops_arg_gbl(&dx, 1, "double", OPS_READ),
              ops_arg_idx());

    ops_particle_setup_partition();
    ops_par_loop_set_one("set one", lb_block, 3, full_range,
      ops_arg_dat(rho, 1, S3D_1pt, "double", OPS_WRITE));
    ops_par_loop_set_val("set val", lb_block, 3, full_range,
      ops_arg_dat(u_x, 1, S3D_1pt, "double", OPS_WRITE),
      ops_arg_gbl(&velocity_val, 1, "double", OPS_READ));
    const int no_velocity = 0.0;
    ops_par_loop_set_val("set val", lb_block, 3, full_range,
      ops_arg_dat(u_y, 1, S3D_1pt, "double", OPS_WRITE),
      ops_arg_gbl(&no_velocity, 1, "double", OPS_READ));
    ops_par_loop_set_val("set val", lb_block, 3, full_range,
      ops_arg_dat(u_z, 1, S3D_1pt, "double", OPS_WRITE),
      ops_arg_gbl(&no_velocity, 1, "double", OPS_READ));
    ops_par_loop_set_zero("set zero", lb_block, 3, full_range,
      ops_arg_dat(temperature, 1, S3D_1pt, "double", OPS_WRITE));
    ops_par_loop_set_zero("set zero", lb_block, 3, full_range,
      ops_arg_dat(pressure, 1, S3D_1pt, "double", OPS_WRITE));

    //const double amplitude = 0.05;
    //const double width = 2.0;
    //const double params[] = {amplitude, width, xmax/2.0, ymax/2.0, zmax/2.0};

    // Stencil for bump experiment
    //ops_par_loop(bump_experiment, "bump", lb_block, 3, full_range,
    //  ops_arg_dat(u_x, 1, S3D_1pt, "double", OPS_WRITE),
    //  ops_arg_idx(),
    //  ops_arg_gbl(params, 5, "double", OPS_READ)
    //);

    // Stencil for setting equilibrium
    ops_par_loop_set_equilibrium("set equilibrium", lb_block, 3, full_range,
      ops_arg_dat(f,  27, S3D_1pt, "double", OPS_WRITE),
      ops_arg_dat(rho, 1, S3D_1pt, "double", OPS_READ),
      ops_arg_dat(u_x, 1, S3D_1pt, "double", OPS_READ),
      ops_arg_dat(u_y, 1, S3D_1pt, "double", OPS_READ),
      ops_arg_dat(u_z, 1, S3D_1pt, "double", OPS_READ),
      ops_arg_gbl(c_x, 27, "int", OPS_READ),
      ops_arg_gbl(c_y, 27, "int", OPS_READ),
      ops_arg_gbl(c_z, 27, "int", OPS_READ),
      ops_arg_gbl(w_d3q27, 27, "double", OPS_READ)
    );

    //=============================================================
    // Run simulation
    //=============================================================

    // Particle source: a disc matching the inlet, just downstream of it
    // (lattice units). Must be inside the particle domain [0, xmax-1].
    const double inlet_disc[] = {(ymax - 1) / 2.0, (zmax - 1) / 2.0, 12.0};
    const double spawn_x = 0.0;
    const int spawn_count = 10;
    const int spawn_interval = 20;
    spawn_particles(spawn_count, spawn_x, inlet_disc, particle, particle_vel, map);
    ops_particle_build_maps(particle, true);

    double cpu;
    double et;
    ops_timers(&cpu, &et);
    double inlet_velocity = 0.1;
    double inlet_density  = 1.00;
    double noise_amp = 0.5;  // transverse fluctuation, fraction of inlet velocity
    // {centre_y, centre_z, radius, u_inlet, density, timestep, noise_amp}
    double params[] = {ymax / 2.0, zmax / 2.0, 6, inlet_velocity, inlet_density, 0.0, 0.0};

    for (int timestep = 0; timestep < Nsteps; timestep++) {

      if (timestep % output_interval == 0) {
        output_grid_dat(group, timestep);
        ops_particle_print_data_to_txtfile(particle,
          ("data/particle_data_" + std::to_string(timestep) + ".txt").c_str());
      }

      // Spawn new particles in the inlet disc every spawn_interval steps
      if (timestep > 0 && timestep % spawn_interval == 0) {
        spawn_particles(spawn_count, spawn_x, inlet_disc, particle, particle_vel, map);
        ops_particle_build_maps(particle, true);
      }

      ops_par_loop_collide("collide", lb_block, 3, interior,
        ops_arg_dat(f,  27, S3D_1pt, "double", OPS_READ),
        ops_arg_dat(f_copy,  27, S3D_1pt, "double", OPS_WRITE),
        ops_arg_dat(rho, 1, S3D_1pt, "double", OPS_READ),
        ops_arg_dat(u_x, 1, S3D_1pt, "double", OPS_READ),
        ops_arg_dat(u_y, 1, S3D_1pt, "double", OPS_READ),
        ops_arg_dat(u_z, 1, S3D_1pt, "double", OPS_READ),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ),
        ops_arg_gbl(w_d3q27, 27, "double", OPS_READ),
        ops_arg_gbl(&tau, 1, "double", OPS_READ)
      );

      // Boundary conditions
      ops_par_loop_closed_boundary("boundary", lb_block, 3, full_range,
        ops_arg_dat(f_copy,  27, S3D_27, "double", OPS_RW),
        ops_arg_dat(rho, 1, S3D_27, "double", OPS_READ),
        ops_arg_dat(u_x, 1, S3D_27, "double", OPS_READ),
        ops_arg_dat(u_y, 1, S3D_27, "double", OPS_READ),
        ops_arg_dat(u_z, 1, S3D_27, "double", OPS_READ),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ),
        ops_arg_gbl(w_d3q27, 27, "double", OPS_READ),
        ops_arg_idx(),
        ops_arg_gbl(size, 3, "int", OPS_READ)
      );

      ops_par_loop_pressurised_boundary("boundary", lb_block, 3, right_wall,
        ops_arg_dat(f_copy,  27, S3D_27, "double", OPS_RW),
        ops_arg_dat(rho, 1, S3D_27, "double", OPS_READ),
        ops_arg_dat(u_x, 1, S3D_27, "double", OPS_READ),
        ops_arg_dat(u_y, 1, S3D_27, "double", OPS_READ),
        ops_arg_dat(u_z, 1, S3D_27, "double", OPS_READ),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ),
        ops_arg_gbl(w_d3q27, 27, "double", OPS_READ),
        ops_arg_idx(),
        ops_arg_gbl(size, 3, "int", OPS_READ)
      );

      //Add an obstacle just so there is some interesting turbulence
      int dims[] = {30,40, 0,ymax, (zmax/2 - 5),(zmax/2 + 5)};
      ops_par_loop_closed("obstacle", lb_block, 3, mid_column,
        ops_arg_dat(f_copy,  27, S3D_27, "double", OPS_RW),
        ops_arg_dat(rho, 1, S3D_27, "double", OPS_READ),
        ops_arg_dat(u_x, 1, S3D_27, "double", OPS_READ),
        ops_arg_dat(u_y, 1, S3D_27, "double", OPS_READ),
        ops_arg_dat(u_z, 1, S3D_27, "double", OPS_READ),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ),
        ops_arg_gbl(w_d3q27, 27, "double", OPS_READ),
        ops_arg_idx(),
        ops_arg_gbl(dims, 6, "int", OPS_READ)
      );

      params[2] = ymax/2;
      params[3] = 0.01;
      params[5] = timestep;
      params[6] = 0.0;  // no noise on the slow wall flow
      ops_par_loop_inlet("wall speed", lb_block, 3, left_wall,
        ops_arg_dat(f_copy,  27, S3D_1pt, "double", OPS_RW),
        ops_arg_idx(),
        ops_arg_gbl(params, 7, "double", OPS_READ),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ),
        ops_arg_gbl(w_d3q27, 27, "double", OPS_READ)
      );


      params[3] = 0.1;
      params[2] = 6;
      params[6] = noise_amp;
      ops_par_loop_inlet("inlet", lb_block, 3, left_wall,
        ops_arg_dat(f_copy,  27, S3D_1pt, "double", OPS_RW),
        ops_arg_idx(),
        ops_arg_gbl(params, 7, "double", OPS_READ),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ),
        ops_arg_gbl(w_d3q27, 27, "double", OPS_READ)
      );

      ops_par_loop_stream("stream", lb_block, 3, interior,
        ops_arg_dat(f, 27, S3D_1pt, "double", OPS_WRITE),
        ops_arg_dat(f_copy, 27, S3D_27, "double", OPS_READ),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ)
      );

      ops_par_loop_macro("macroscopic", lb_block, 3, interior,
        ops_arg_dat(f,  27, S3D_1pt, "double", OPS_READ),
        ops_arg_dat(rho, 1, S3D_1pt, "double", OPS_WRITE),
        ops_arg_dat(u_x, 1, S3D_1pt, "double", OPS_WRITE),
        ops_arg_dat(u_y, 1, S3D_1pt, "double", OPS_WRITE),
        ops_arg_dat(u_z, 1, S3D_1pt, "double", OPS_WRITE),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ)
      );

      //Performing particle operations (Map particles)
      double range_parts[] = {0., static_cast<double>(xmax - 1), 
                              0., static_cast<double>(ymax - 1),
                              0., static_cast<double>(zmax - 1)};
      ops_particle_par_loop(update_particle_velocity, "update particle velocity",
                            particle, 3, OPS_PARTICLE_ITERATE_LOCAL, range_parts, map,
                            ops_arg_dat_particle(particle_vel, 3, "double", particle, map, OPS_WRITE),
                            ops_arg_dat_particle(particle_pos, 3, "double", particle, map, OPS_READ),
                            ops_arg_dat(u_x, 1, S3D_8pt, "double", OPS_READ),
                            ops_arg_dat(u_y, 1, S3D_8pt, "double", OPS_READ),
                            ops_arg_dat(u_z, 1, S3D_8pt, "double", OPS_READ),
                            ops_arg_dat(position_grid, 3, S3D_8pt, "double", OPS_READ),
                            ops_arg_gbl(&dx, 1, "double", OPS_READ));

      ops_particle_par_loop(update_particle_position, "update particle position", particle,
                            3, OPS_PARTICLE_ITERATE_LOCAL, range_parts, map,
                            ops_arg_dat_particle(particle_pos, 3, "double", particle, map, OPS_WRITE),
                            ops_arg_dat_particle(particle_vel, 3, "double", particle, map, OPS_READ),
                            ops_arg_gbl(&dt, 1, "double", OPS_READ));

      // Rebuild maps and delete particles that left the domain
      build_maps(particle, timestep);
    }

    output_grid_dat(group, Nsteps);
    ops_particle_print_data_to_txtfile(particle,
      ("data/particle_data_" + std::to_string(Nsteps) + ".txt").c_str());
    ops_timing_output_stdout();

//  ops_par_loop(apply_stencil, "apply_stencil", lb_block, 3, interior,
//    ops_arg_dat(rho, 1, S3D_27, "double", OPS_READ));

    ops_exit();
}
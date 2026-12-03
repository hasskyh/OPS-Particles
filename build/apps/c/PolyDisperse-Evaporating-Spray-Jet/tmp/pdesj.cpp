#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string.h>

#define OPS_3D
#include <ops_seq_v2.h>
#include "particle_kernels.h"
#include "lattice_kernels.h"
#include "kernel_functions.h"
//#include <ops_particle_seq.h>
//#include "ops_particle_insert_del.h"

void output_grid_dat(ops_dat *group,
  int timestep) {
  //Assume rho, x, y, z
  std::string rho_out = "rho_timestep_" + std::to_string(timestep) + ".txt";
  std::string x_out = "x_timestep_" + std::to_string(timestep) + ".txt";
  std::string y_out = "y_timestep_" + std::to_string(timestep) + ".txt";
  std::string z_out = "z_timestep_" + std::to_string(timestep) + ".txt";

  ops_print_dat_to_txtfile(group[0], rho_out.c_str());
  ops_print_dat_to_txtfile(group[1], x_out.c_str());
  ops_print_dat_to_txtfile(group[2], y_out.c_str());
  ops_print_dat_to_txtfile(group[3], z_out.c_str());
}

int main(int argc, char ** argv) {
    ops_init(argc, argv, 1);

    ops_block lb_block = ops_decl_block(3, "lattice-boltzmann_grid");
    int xmax = 32;
    int ymax = 32;
    int zmax = 32;
    ops_decl_const("xmax",1,"int",&xmax);
    ops_decl_const("ymax",1,"int",&ymax);
    ops_decl_const("zmax",1,"int",&zmax);

    int size[] = {xmax, ymax, zmax};
    int base[] = {0, 0, 0}; //Zero indexed

    int d_m[]  = {-1,-1,-1};     // max boundary depths in the negative direction
    int d_p[]  = { 1, 1, 1};     // max boundary depths in the positive direction

    const double velocity_val = 0.0;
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

    ops_partition("");

    int full_range[] = {-1,xmax+1, -1,ymax+1, -1,zmax+1};
    int interior[] = {0,xmax, 0,ymax, 0,zmax};
    int left_wall[] = {-1,0, 0,ymax, 0,zmax};
    ops_par_loop(set_one, "set one", lb_block, 3, full_range,
      ops_arg_dat(rho, 1, S3D_1pt, "double", OPS_WRITE));
    ops_par_loop(set_val, "set val", lb_block, 3, full_range,
      ops_arg_dat(u_x, 1, S3D_1pt, "double", OPS_WRITE),
      ops_arg_gbl(&velocity_val, 1, "double", OPS_READ));
    ops_par_loop(set_val, "set val", lb_block, 3, full_range,
      ops_arg_dat(u_y, 1, S3D_1pt, "double", OPS_WRITE),
      ops_arg_gbl(&velocity_val, 1, "double", OPS_READ));
    ops_par_loop(set_val, "set val", lb_block, 3, full_range,
      ops_arg_dat(u_z, 1, S3D_1pt, "double", OPS_WRITE),
      ops_arg_gbl(&velocity_val, 1, "double", OPS_READ));
    ops_par_loop(set_zero, "set zero", lb_block, 3, full_range,
      ops_arg_dat(temperature, 1, S3D_1pt, "double", OPS_WRITE));
    ops_par_loop(set_zero, "set zero", lb_block, 3, full_range,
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
    ops_par_loop(set_equilibrium, "set equilibrium", lb_block, 3, full_range,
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

    double cpu;
    double et;
    ops_timers(&cpu, &et);
    double inlet_velocity = 0.1;
    double inlet_density  = 1.00;
    double params[] = {ymax / 2.0, zmax / 2.0, 6, inlet_velocity, inlet_density};
    for (int timestep = 0; timestep < 100; timestep++) {

      if (timestep % 2 == 0) {
        output_grid_dat(group, timestep);
      }

      ops_par_loop(collide, "collide", lb_block, 3, interior,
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

      ops_par_loop(open_boundary, "boundary", lb_block, 3, full_range,
        ops_arg_dat(f_copy,  27, S3D_27, "double", OPS_RW),
        ops_arg_idx(),
        ops_arg_gbl(size, 3, "int", OPS_READ)
      );

      params[3] = 0.05;
      params[2] = 32;
      ops_par_loop(inlet, "wall speed", lb_block, 3, left_wall,
        ops_arg_dat(f_copy,  27, S3D_1pt, "double", OPS_RW),
        ops_arg_idx(),
        ops_arg_gbl(params, 5, "double", OPS_READ),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ),
        ops_arg_gbl(w_d3q27, 27, "double", OPS_READ)
      );

      params[3] = 0.1;
      params[2] = 6;
      ops_par_loop(inlet, "inlet", lb_block, 3, left_wall,
        ops_arg_dat(f_copy,  27, S3D_1pt, "double", OPS_RW),
        ops_arg_idx(),
        ops_arg_gbl(params, 5, "double", OPS_READ),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ),
        ops_arg_gbl(w_d3q27, 27, "double", OPS_READ)
      );

      ops_par_loop(stream, "stream", lb_block, 3, interior,
        ops_arg_dat(f, 27, S3D_1pt, "double", OPS_WRITE),
        ops_arg_dat(f_copy, 27, S3D_27, "double", OPS_READ),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ)
      );

      ops_par_loop(macro, "macroscopic", lb_block, 3, interior,
        ops_arg_dat(f,  27, S3D_1pt, "double", OPS_READ),
        ops_arg_dat(rho, 1, S3D_1pt, "double", OPS_WRITE),
        ops_arg_dat(u_x, 1, S3D_1pt, "double", OPS_WRITE),
        ops_arg_dat(u_y, 1, S3D_1pt, "double", OPS_WRITE),
        ops_arg_dat(u_z, 1, S3D_1pt, "double", OPS_WRITE),
        ops_arg_gbl(c_x, 27, "int", OPS_READ),
        ops_arg_gbl(c_y, 27, "int", OPS_READ),
        ops_arg_gbl(c_z, 27, "int", OPS_READ)
      );
    }

    output_grid_dat(group, 100);
    ops_timing_output_stdout();

//    ops_par_loop(apply_stencil, "apply_stencil", lb_block, 3, interior,
//      ops_arg_dat(rho, 1, S3D_27, "double", OPS_READ));

    ops_exit();
}
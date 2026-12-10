// Auto-generated at 2026-12-10 18:43:19.720034 by ops-translator


//  ==================
//  Host stub function
//  ==================
#ifndef OPS_LAZY
void ops_par_loop_collide(
    const char *name,
    ops_block block,
    int dim,
    int *range,
    ops_arg arg0,
    ops_arg arg1,
    ops_arg arg2,
    ops_arg arg3,
    ops_arg arg4,
    ops_arg arg5,
    ops_arg arg6,
    ops_arg arg7,
    ops_arg arg8,
    ops_arg arg9,
    ops_arg arg10
)
{ 
#else
void ops_par_loop_collide_execute(ops_kernel_descriptor *desc)
{
    ops_block block = desc->block;
    int dim = desc->dim;
    int *range = desc->range;
    ops_arg arg0 = desc->args[0];
    ops_arg arg1 = desc->args[1];
    ops_arg arg2 = desc->args[2];
    ops_arg arg3 = desc->args[3];
    ops_arg arg4 = desc->args[4];
    ops_arg arg5 = desc->args[5];
    ops_arg arg6 = desc->args[6];
    ops_arg arg7 = desc->args[7];
    ops_arg arg8 = desc->args[8];
    ops_arg arg9 = desc->args[9];
    ops_arg arg10 = desc->args[10];
#endif

//  ======
//  Timing
//  ======
    double __t1, __t2, __c1, __c2;

    ops_arg args[11];

    args[0] = arg0;
    args[1] = arg1;
    args[2] = arg2;
    args[3] = arg3;
    args[4] = arg4;
    args[5] = arg5;
    args[6] = arg6;
    args[7] = arg7;
    args[8] = arg8;
    args[9] = arg9;
    args[10] = arg10;

#if defined(CHECKPOINTING) && !defined(OPS_LAZY)
    if (!ops_checkpointing_before(args, 11, range, 6)) return;
#endif

    if (block->instance->OPS_diags > 1)
    {
        ops_timing_realloc(block->instance, 6, "collide");
        block->instance->OPS_kernels[6].count++;
        ops_timers_core(&__c1, &__t1);
    }

#ifdef OPS_DEBUG
    ops_register_args(block->instance, args, "collide");
#endif

//  =================================================
//  compute locally allocated range for the sub-block
//  =================================================
    int start_indx[3];
    int end_indx[3];
#if defined(OPS_MPI) && !defined(OPS_LAZY)
    int arg_idx[3];
#endif

#if defined(OPS_LAZY) || !defined(OPS_MPI)
    for (int n = 0; n < 3; n++) {
        start_indx[n] = range[2*n];
        end_indx[n]   = range[2*n+1];
    }
#else
    if (compute_ranges(args, 11, block, range, start_indx, end_indx, arg_idx) < 0) return;
#endif

    int start_indx0 = start_indx[0], end_indx0 = end_indx[0];
    int start_indx1 = start_indx[1], end_indx1 = end_indx[1];
    int start_indx2 = start_indx[2], end_indx2 = end_indx[2];

//  ======================================================
//  Initialize global variable with the dimensions of dats
//  ======================================================
    int xdim0_collide = args[0].dat->size[0];
    int ydim0_collide = args[0].dat->size[1];
    int zdim0_collide = args[0].dat->size[2];
    int xdim1_collide = args[1].dat->size[0];
    int ydim1_collide = args[1].dat->size[1];
    int zdim1_collide = args[1].dat->size[2];
    int xdim2_collide = args[2].dat->size[0];
    int ydim2_collide = args[2].dat->size[1];
    int xdim3_collide = args[3].dat->size[0];
    int ydim3_collide = args[3].dat->size[1];
    int xdim4_collide = args[4].dat->size[0];
    int ydim4_collide = args[4].dat->size[1];
    int xdim5_collide = args[5].dat->size[0];
    int ydim5_collide = args[5].dat->size[1];

//  =======================================================
//  Set up initial pointers and exchange halos if necessary
//  =======================================================
    int base0 = args[0].dat->base_offset;
    double * __restrict__ f_p = (double *)(args[0].data_d + base0);
    int base1 = args[1].dat->base_offset;
    double * __restrict__ f_copy_p = (double *)(args[1].data_d + base1);
    int base2 = args[2].dat->base_offset;
    double * __restrict__ rho_p = (double *)(args[2].data_d + base2);
    int base3 = args[3].dat->base_offset;
    double * __restrict__ ux_p = (double *)(args[3].data_d + base3);
    int base4 = args[4].dat->base_offset;
    double * __restrict__ uy_p = (double *)(args[4].data_d + base4);
    int base5 = args[5].dat->base_offset;
    double * __restrict__ uz_p = (double *)(args[5].data_d + base5);

    int consts_bytes = 0;

    int *arg6h = (int *)args[6].data;
    int cx_dim = args[6].dim;

    consts_bytes += ROUND_UP(cx_dim*sizeof(int));
    int *arg7h = (int *)args[7].data;
    int cy_dim = args[7].dim;

    consts_bytes += ROUND_UP(cy_dim*sizeof(int));
    int *arg8h = (int *)args[8].data;
    int cz_dim = args[8].dim;

    consts_bytes += ROUND_UP(cz_dim*sizeof(int));
    double *arg9h = (double *)args[9].data;
    int w_dim = args[9].dim;

    consts_bytes += ROUND_UP(w_dim*sizeof(double));
    double *arg10h = (double *)args[10].data;
    int tau_dim = args[10].dim;

    consts_bytes += ROUND_UP(tau_dim*sizeof(double));

    reallocConstArrays(block->instance, consts_bytes);
    consts_bytes = 0;

    args[6].data = block->instance->OPS_consts_h + consts_bytes;
    args[6].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < cx_dim; d++)
        ((int *)args[6].data)[d] = arg6h[d];

    consts_bytes += ROUND_UP(cx_dim*sizeof(int));

    args[7].data = block->instance->OPS_consts_h + consts_bytes;
    args[7].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < cy_dim; d++)
        ((int *)args[7].data)[d] = arg7h[d];

    consts_bytes += ROUND_UP(cy_dim*sizeof(int));

    args[8].data = block->instance->OPS_consts_h + consts_bytes;
    args[8].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < cz_dim; d++)
        ((int *)args[8].data)[d] = arg8h[d];

    consts_bytes += ROUND_UP(cz_dim*sizeof(int));

    args[9].data = block->instance->OPS_consts_h + consts_bytes;
    args[9].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < w_dim; d++)
        ((double *)args[9].data)[d] = arg9h[d];

    consts_bytes += ROUND_UP(w_dim*sizeof(double));

    args[10].data = block->instance->OPS_consts_h + consts_bytes;
    args[10].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < tau_dim; d++)
        ((double *)args[10].data)[d] = arg10h[d];

    consts_bytes += ROUND_UP(tau_dim*sizeof(double));

    mvConstArraysToDevice(block->instance, consts_bytes);

    int * __restrict__ cx = (int *)args[6].data_d;
    int * __restrict__ cy = (int *)args[7].data_d;
    int * __restrict__ cz = (int *)args[8].data_d;
    double * __restrict__ w = (double *)args[9].data_d;
    double * __restrict__ tau = (double *)args[10].data_d;

#ifndef OPS_LAZY
//  ==============
//  Halo exchanges
//  ==============
    ops_H_D_exchanges_device(args, 11);
    ops_halo_exchanges(args, 11, range);
    ops_H_D_exchanges_device(args, 11);
#endif //OPS_LAZY

    if (block->instance->OPS_diags > 1) {
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[6].mpi_time += __t2 - __t1;
    }

    #pragma omp target teams distribute parallel for collapse(3)
    for (int n_z = start_indx2; n_z < end_indx2; n_z++)
    {
        for (int n_y = start_indx1; n_y < end_indx1; n_y++)
        {
            for (int n_x = start_indx0; n_x < end_indx0; n_x++)
            {

#ifdef OPS_SOA
                const  ACC<double> f(27,xdim0_collide, ydim0_collide, zdim0_collide, f_p + (n_x * 1) + (n_y * xdim0_collide * 1) + (n_z * xdim0_collide * ydim0_collide * 1));
#else
                const  ACC<double> f(27,xdim0_collide, ydim0_collide, zdim0_collide, f_p + 27 * ((n_x * 1) + (n_y * xdim0_collide * 1) + (n_z * xdim0_collide * ydim0_collide * 1)));
#endif

#ifdef OPS_SOA
                 ACC<double> f_copy(27,xdim1_collide, ydim1_collide, zdim1_collide, f_copy_p + (n_x * 1) + (n_y * xdim1_collide * 1) + (n_z * xdim1_collide * ydim1_collide * 1));
#else
                 ACC<double> f_copy(27,xdim1_collide, ydim1_collide, zdim1_collide, f_copy_p + 27 * ((n_x * 1) + (n_y * xdim1_collide * 1) + (n_z * xdim1_collide * ydim1_collide * 1)));
#endif

                const  ACC<double> rho(xdim2_collide, ydim2_collide, rho_p + (n_x * 1) + (n_y * xdim2_collide * 1) + (n_z * xdim2_collide * ydim2_collide * 1));

                const  ACC<double> ux(xdim3_collide, ydim3_collide, ux_p + (n_x * 1) + (n_y * xdim3_collide * 1) + (n_z * xdim3_collide * ydim3_collide * 1));

                const  ACC<double> uy(xdim4_collide, ydim4_collide, uy_p + (n_x * 1) + (n_y * xdim4_collide * 1) + (n_z * xdim4_collide * ydim4_collide * 1));

                const  ACC<double> uz(xdim5_collide, ydim5_collide, uz_p + (n_x * 1) + (n_y * xdim5_collide * 1) + (n_z * xdim5_collide * ydim5_collide * 1));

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
        }
    }

    if (block->instance->OPS_diags > 1)
    {
        ops_timers_core(&__c1, &__t1);
        block->instance->OPS_kernels[6].time += __t1 - __t2;
    }

#ifndef OPS_LAZY
    ops_set_dirtybit_device(args, 11);
    ops_set_halo_dirtybit3(&args[1], range);
#endif

    if (block->instance->OPS_diags > 1)
    {
//      ====================
//      Update kernel record
//      ====================
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[6].mpi_time += __t2 -__t1;
        block->instance->OPS_kernels[6].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg0);
        block->instance->OPS_kernels[6].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg1);
        block->instance->OPS_kernels[6].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg2);
        block->instance->OPS_kernels[6].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg3);
        block->instance->OPS_kernels[6].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg4);
        block->instance->OPS_kernels[6].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg5);
    }
}

#ifdef OPS_LAZY
void ops_par_loop_collide(
    const char *name,
    ops_block block,
    int dim,
    int *range,
    ops_arg arg0,
    ops_arg arg1,
    ops_arg arg2,
    ops_arg arg3,
    ops_arg arg4,
    ops_arg arg5,
    ops_arg arg6,
    ops_arg arg7,
    ops_arg arg8,
    ops_arg arg9,
    ops_arg arg10
    )
{
    ops_arg args[11];

    args[0] = arg0;
    args[1] = arg1;
    args[2] = arg2;
    args[3] = arg3;
    args[4] = arg4;
    args[5] = arg5;
    args[6] = arg6;
    args[7] = arg7;
    args[8] = arg8;
    args[9] = arg9;
    args[10] = arg10;

    create_kerneldesc_and_enque("collide", args, 11, 6, dim, 1, range, block, ops_par_loop_collide_execute);
}
#endif

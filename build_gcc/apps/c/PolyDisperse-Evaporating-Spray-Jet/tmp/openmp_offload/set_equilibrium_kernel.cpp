// Auto-generated at 2026-11-04 18:17:38.157889 by ops-translator legacy


//  ==================
//  Host stub function
//  ==================
#ifndef OPS_LAZY
void ops_par_loop_set_equilibrium(
    const char *name,
    ops_block block,
    int dim,
    int* range,
    ops_arg arg0, 
    ops_arg arg1, 
    ops_arg arg2, 
    ops_arg arg3, 
    ops_arg arg4, 
    ops_arg arg5, 
    ops_arg arg6, 
    ops_arg arg7, 
    ops_arg arg8
)
{
#else
void ops_par_loop_set_equilibrium_execute(ops_kernel_descriptor *desc)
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
#endif

//  ======
//  Timing
//  ======
    double __t1, __t2, __c1, __c2;

    ops_arg args[9];

    args[0] = arg0;
    args[1] = arg1;
    args[2] = arg2;
    args[3] = arg3;
    args[4] = arg4;
    args[5] = arg5;
    args[6] = arg6;
    args[7] = arg7;
    args[8] = arg8;

#if defined(CHECKPOINTING) && !defined(OPS_LAZY)
    if (!ops_checkpointing_before(args, 9, range, 4)) return;
#endif

    if (block->instance->OPS_diags > 1) {
        ops_timing_realloc(block->instance, 4, "set_equilibrium");
        block->instance->OPS_kernels[4].count++;
        ops_timers_core(&__c1, &__t1);
    }

#ifdef OPS_DEBUG
    ops_register_args(block->instance, args, "set_equilibrium");
#endif


//  =================================================
//  compute locally allocated range for the sub-block
//  =================================================
    int start[3];
    int end[3];
#if defined(OPS_MPI) && !defined(OPS_LAZY)
    int arg_idx[3];
#endif

#if defined(OPS_LAZY) || !defined(OPS_MPI)
    for (int n = 0; n < 3; n++) {
        start[n] = range[2*n];
        end[n]   = range[2*n+1];
    }
#else
    if (compute_ranges(args, 9, block, range, start, end, arg_idx) < 0) return;
#endif

    int start0 = start[0];
    int end0 = end[0];
    int start1 = start[1];
    int end1 = end[1];
    int start2 = start[2];
    int end2 = end[2];

    //  =====================================================
    //  Initialize global variable with the dimension of dats
    //  =====================================================
    int xdim0_set_equilibrium = args[0].dat->size[0];
    int ydim0_set_equilibrium = args[0].dat->size[1];
    int zdim0_set_equilibrium = args[0].dat->size[2];
    int xdim1_set_equilibrium = args[1].dat->size[0];
    int ydim1_set_equilibrium = args[1].dat->size[1];
    int xdim2_set_equilibrium = args[2].dat->size[0];
    int ydim2_set_equilibrium = args[2].dat->size[1];
    int xdim3_set_equilibrium = args[3].dat->size[0];
    int ydim3_set_equilibrium = args[3].dat->size[1];
    int xdim4_set_equilibrium = args[4].dat->size[0];
    int ydim4_set_equilibrium = args[4].dat->size[1];

//  =======================================================
//  Set up initial pointers and exchange halos if necessary
//  =======================================================
    int base0 = args[0].dat->base_offset;
    double * __restrict__ f_p = (double *)(args[0].data_d + base0);

    int base1 = args[1].dat->base_offset;
    double * __restrict__ rho_p = (double *)(args[1].data_d + base1);

    int base2 = args[2].dat->base_offset;
    double * __restrict__ ux_p = (double *)(args[2].data_d + base2);

    int base3 = args[3].dat->base_offset;
    double * __restrict__ uy_p = (double *)(args[3].data_d + base3);

    int base4 = args[4].dat->base_offset;
    double * __restrict__ uz_p = (double *)(args[4].data_d + base4);






    int consts_bytes = 0;

    int *arg5h = (int *)args[5].data;
    consts_bytes += ROUND_UP(args[5].dim*sizeof(int));
    int *arg6h = (int *)args[6].data;
    consts_bytes += ROUND_UP(args[6].dim*sizeof(int));
    int *arg7h = (int *)args[7].data;
    consts_bytes += ROUND_UP(args[7].dim*sizeof(int));
    double *arg8h = (double *)args[8].data;
    consts_bytes += ROUND_UP(args[8].dim*sizeof(double));

    reallocConstArrays(block->instance,consts_bytes);
    consts_bytes = 0;

    args[5].data = block->instance->OPS_consts_h + consts_bytes;
    args[5].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < args[5].dim; d++) {
        ((int *)args[5].data)[d] = arg5h[d];
    }
    consts_bytes += ROUND_UP(args[5].dim*sizeof(int));

    args[6].data = block->instance->OPS_consts_h + consts_bytes;
    args[6].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < args[6].dim; d++) {
        ((int *)args[6].data)[d] = arg6h[d];
    }
    consts_bytes += ROUND_UP(args[6].dim*sizeof(int));

    args[7].data = block->instance->OPS_consts_h + consts_bytes;
    args[7].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < args[7].dim; d++) {
        ((int *)args[7].data)[d] = arg7h[d];
    }
    consts_bytes += ROUND_UP(args[7].dim*sizeof(int));

    args[8].data = block->instance->OPS_consts_h + consts_bytes;
    args[8].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < args[8].dim; d++) {
        ((double *)args[8].data)[d] = arg8h[d];
    }
    consts_bytes += ROUND_UP(args[8].dim*sizeof(double));

    mvConstArraysToDevice(block->instance,consts_bytes);

    int * __restrict__ cx = (int *)args[5].data_d;
    int * __restrict__ cy = (int *)args[6].data_d;
    int * __restrict__ cz = (int *)args[7].data_d;
    double * __restrict__ w = (double *)args[8].data_d;

#ifndef OPS_LAZY
//  ==============
//  Halo Exchanges
//  ==============
    ops_H_D_exchanges_device(args, 9);
    ops_halo_exchanges(args, 9,range);
    ops_H_D_exchanges_device(args, 9);
#endif //OPS_LAZY

    if (block->instance->OPS_diags > 1) {
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[4].mpi_time += __t2 - __t1;
    }

    #pragma omp target teams distribute parallel for collapse(3)
    for (int n_z = start2; n_z < end2; n_z++) {
        for (int n_y = start1; n_y < end1; n_y++) {
            for (int n_x = start0; n_x < end0; n_x++) {

#ifdef OPS_SOA
                ACC<double> f(27, xdim0_set_equilibrium, ydim0_set_equilibrium, zdim0_set_equilibrium, f_p + n_x*1 + n_y * xdim0_set_equilibrium*1 + n_z * xdim0_set_equilibrium * ydim0_set_equilibrium*1);
#else
                ACC<double> f(27, xdim0_set_equilibrium, ydim0_set_equilibrium, zdim0_set_equilibrium, f_p + 27*(n_x*1 + n_y * xdim0_set_equilibrium*1 + n_z * xdim0_set_equilibrium * ydim0_set_equilibrium*1));
#endif

const ACC<double> rho(xdim1_set_equilibrium, ydim1_set_equilibrium, rho_p + n_x*1 + n_y * xdim1_set_equilibrium*1 + n_z * xdim1_set_equilibrium * ydim1_set_equilibrium*1);

const ACC<double> ux(xdim2_set_equilibrium, ydim2_set_equilibrium, ux_p + n_x*1 + n_y * xdim2_set_equilibrium*1 + n_z * xdim2_set_equilibrium * ydim2_set_equilibrium*1);

const ACC<double> uy(xdim3_set_equilibrium, ydim3_set_equilibrium, uy_p + n_x*1 + n_y * xdim3_set_equilibrium*1 + n_z * xdim3_set_equilibrium * ydim3_set_equilibrium*1);

const ACC<double> uz(xdim4_set_equilibrium, ydim4_set_equilibrium, uz_p + n_x*1 + n_y * xdim4_set_equilibrium*1 + n_z * xdim4_set_equilibrium * ydim4_set_equilibrium*1);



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
}
}

if (block->instance->OPS_diags > 1) {
ops_timers_core(&__c1, &__t1);
block->instance->OPS_kernels[4].time += __t1 - __t2;
}
#ifndef OPS_LAZY
    ops_set_dirtybit_device(args, 9);
    ops_set_halo_dirtybit3(&args[0], range);
#endif

    if (block->instance->OPS_diags > 1) {
        //  ====================
        //  Update kernel record
        //  ====================
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[4].mpi_time += __t2 - __t1;
        block->instance->OPS_kernels[4].transfer += ops_compute_transfer(dim, start, end, &arg0);
        block->instance->OPS_kernels[4].transfer += ops_compute_transfer(dim, start, end, &arg1);
        block->instance->OPS_kernels[4].transfer += ops_compute_transfer(dim, start, end, &arg2);
        block->instance->OPS_kernels[4].transfer += ops_compute_transfer(dim, start, end, &arg3);
        block->instance->OPS_kernels[4].transfer += ops_compute_transfer(dim, start, end, &arg4);
    }
}

#ifdef OPS_LAZY
void ops_par_loop_set_equilibrium(
    const char *name,
    ops_block block,
    int dim,
    int* range,
    ops_arg arg0,
    ops_arg arg1,
    ops_arg arg2,
    ops_arg arg3,
    ops_arg arg4,
    ops_arg arg5,
    ops_arg arg6,
    ops_arg arg7,
    ops_arg arg8
)
{
    ops_arg args[9];

    args[0] = arg0;
    args[1] = arg1;
    args[2] = arg2;
    args[3] = arg3;
    args[4] = arg4;
    args[5] = arg5;
    args[6] = arg6;
    args[7] = arg7;
    args[8] = arg8;

    create_kerneldesc_and_enque("set_equilibrium", args, 9, 4, dim, 1, range, block, ops_par_loop_set_equilibrium_execute);
}
#endif

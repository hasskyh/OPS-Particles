// Auto-generated at 2026-12-10 18:43:19.736857 by ops-translator


//  ==================
//  Host stub function
//  ==================
#ifndef OPS_LAZY
void ops_par_loop_macro(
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
    ops_arg arg7
)
{ 
#else
void ops_par_loop_macro_execute(ops_kernel_descriptor *desc)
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
#endif

//  ======
//  Timing
//  ======
    double __t1, __t2, __c1, __c2;

    ops_arg args[8];

    args[0] = arg0;
    args[1] = arg1;
    args[2] = arg2;
    args[3] = arg3;
    args[4] = arg4;
    args[5] = arg5;
    args[6] = arg6;
    args[7] = arg7;

#if defined(CHECKPOINTING) && !defined(OPS_LAZY)
    if (!ops_checkpointing_before(args, 8, range, 12)) return;
#endif

    if (block->instance->OPS_diags > 1)
    {
        ops_timing_realloc(block->instance, 12, "macro");
        block->instance->OPS_kernels[12].count++;
        ops_timers_core(&__c1, &__t1);
    }

#ifdef OPS_DEBUG
    ops_register_args(block->instance, args, "macro");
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
    if (compute_ranges(args, 8, block, range, start_indx, end_indx, arg_idx) < 0) return;
#endif

    int start_indx0 = start_indx[0], end_indx0 = end_indx[0];
    int start_indx1 = start_indx[1], end_indx1 = end_indx[1];
    int start_indx2 = start_indx[2], end_indx2 = end_indx[2];

//  ======================================================
//  Initialize global variable with the dimensions of dats
//  ======================================================
    int xdim0_macro = args[0].dat->size[0];
    int ydim0_macro = args[0].dat->size[1];
    int zdim0_macro = args[0].dat->size[2];
    int xdim1_macro = args[1].dat->size[0];
    int ydim1_macro = args[1].dat->size[1];
    int xdim2_macro = args[2].dat->size[0];
    int ydim2_macro = args[2].dat->size[1];
    int xdim3_macro = args[3].dat->size[0];
    int ydim3_macro = args[3].dat->size[1];
    int xdim4_macro = args[4].dat->size[0];
    int ydim4_macro = args[4].dat->size[1];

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
    int cx_dim = args[5].dim;

    consts_bytes += ROUND_UP(cx_dim*sizeof(int));
    int *arg6h = (int *)args[6].data;
    int cy_dim = args[6].dim;

    consts_bytes += ROUND_UP(cy_dim*sizeof(int));
    int *arg7h = (int *)args[7].data;
    int cz_dim = args[7].dim;

    consts_bytes += ROUND_UP(cz_dim*sizeof(int));

    reallocConstArrays(block->instance, consts_bytes);
    consts_bytes = 0;

    args[5].data = block->instance->OPS_consts_h + consts_bytes;
    args[5].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < cx_dim; d++)
        ((int *)args[5].data)[d] = arg5h[d];

    consts_bytes += ROUND_UP(cx_dim*sizeof(int));

    args[6].data = block->instance->OPS_consts_h + consts_bytes;
    args[6].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < cy_dim; d++)
        ((int *)args[6].data)[d] = arg6h[d];

    consts_bytes += ROUND_UP(cy_dim*sizeof(int));

    args[7].data = block->instance->OPS_consts_h + consts_bytes;
    args[7].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < cz_dim; d++)
        ((int *)args[7].data)[d] = arg7h[d];

    consts_bytes += ROUND_UP(cz_dim*sizeof(int));

    mvConstArraysToDevice(block->instance, consts_bytes);

    int * __restrict__ cx = (int *)args[5].data_d;
    int * __restrict__ cy = (int *)args[6].data_d;
    int * __restrict__ cz = (int *)args[7].data_d;

#ifndef OPS_LAZY
//  ==============
//  Halo exchanges
//  ==============
    ops_H_D_exchanges_device(args, 8);
    ops_halo_exchanges(args, 8, range);
    ops_H_D_exchanges_device(args, 8);
#endif //OPS_LAZY

    if (block->instance->OPS_diags > 1) {
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[12].mpi_time += __t2 - __t1;
    }

    #pragma omp target teams distribute parallel for collapse(3)
    for (int n_z = start_indx2; n_z < end_indx2; n_z++)
    {
        for (int n_y = start_indx1; n_y < end_indx1; n_y++)
        {
            for (int n_x = start_indx0; n_x < end_indx0; n_x++)
            {

#ifdef OPS_SOA
                const  ACC<double> f(27,xdim0_macro, ydim0_macro, zdim0_macro, f_p + (n_x * 1) + (n_y * xdim0_macro * 1) + (n_z * xdim0_macro * ydim0_macro * 1));
#else
                const  ACC<double> f(27,xdim0_macro, ydim0_macro, zdim0_macro, f_p + 27 * ((n_x * 1) + (n_y * xdim0_macro * 1) + (n_z * xdim0_macro * ydim0_macro * 1)));
#endif

                 ACC<double> rho(xdim1_macro, ydim1_macro, rho_p + (n_x * 1) + (n_y * xdim1_macro * 1) + (n_z * xdim1_macro * ydim1_macro * 1));

                 ACC<double> ux(xdim2_macro, ydim2_macro, ux_p + (n_x * 1) + (n_y * xdim2_macro * 1) + (n_z * xdim2_macro * ydim2_macro * 1));

                 ACC<double> uy(xdim3_macro, ydim3_macro, uy_p + (n_x * 1) + (n_y * xdim3_macro * 1) + (n_z * xdim3_macro * ydim3_macro * 1));

                 ACC<double> uz(xdim4_macro, ydim4_macro, uz_p + (n_x * 1) + (n_y * xdim4_macro * 1) + (n_z * xdim4_macro * ydim4_macro * 1));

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
        }
    }

    if (block->instance->OPS_diags > 1)
    {
        ops_timers_core(&__c1, &__t1);
        block->instance->OPS_kernels[12].time += __t1 - __t2;
    }

#ifndef OPS_LAZY
    ops_set_dirtybit_device(args, 8);
    ops_set_halo_dirtybit3(&args[1], range);
    ops_set_halo_dirtybit3(&args[2], range);
    ops_set_halo_dirtybit3(&args[3], range);
    ops_set_halo_dirtybit3(&args[4], range);
#endif

    if (block->instance->OPS_diags > 1)
    {
//      ====================
//      Update kernel record
//      ====================
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[12].mpi_time += __t2 -__t1;
        block->instance->OPS_kernels[12].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg0);
        block->instance->OPS_kernels[12].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg1);
        block->instance->OPS_kernels[12].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg2);
        block->instance->OPS_kernels[12].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg3);
        block->instance->OPS_kernels[12].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg4);
    }
}

#ifdef OPS_LAZY
void ops_par_loop_macro(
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
    ops_arg arg7
    )
{
    ops_arg args[8];

    args[0] = arg0;
    args[1] = arg1;
    args[2] = arg2;
    args[3] = arg3;
    args[4] = arg4;
    args[5] = arg5;
    args[6] = arg6;
    args[7] = arg7;

    create_kerneldesc_and_enque("macro", args, 8, 12, dim, 1, range, block, ops_par_loop_macro_execute);
}
#endif

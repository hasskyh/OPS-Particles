// Auto-generated at 2026-12-09 17:39:48.600093 by ops-translator


//  ==================
//  Host stub function
//  ==================
#ifndef OPS_LAZY
void ops_par_loop_pressurised_boundary(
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
void ops_par_loop_pressurised_boundary_execute(ops_kernel_descriptor *desc)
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
    if (!ops_checkpointing_before(args, 11, range, 7)) return;
#endif

    if (block->instance->OPS_diags > 1)
    {
        ops_timing_realloc(block->instance, 7, "pressurised_boundary");
        block->instance->OPS_kernels[7].count++;
        ops_timers_core(&__c1, &__t1);
    }

#ifdef OPS_DEBUG
    ops_register_args(block->instance, args, "pressurised_boundary");
#endif

//  =================================================
//  compute locally allocated range for the sub-block
//  =================================================
    int start_indx[3];
    int end_indx[3];
    int arg_idx[3];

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

#if defined(OPS_MPI)
#if defined(OPS_LAZY)
    sub_block_list sb = OPS_sub_block_list[block->index];
    arg_idx[0] = sb->decomp_disp[0];
    arg_idx[1] = sb->decomp_disp[1];
    arg_idx[2] = sb->decomp_disp[2];
#else
    arg_idx[0] -= start_indx[0];
    arg_idx[1] -= start_indx[1];
    arg_idx[2] -= start_indx[2];
#endif  //OPS_LAZY
#else //OPS_MPI
    arg_idx[0] = 0;
    arg_idx[1] = 0;
    arg_idx[2] = 0;
#endif //OPS_MPI

//  ======================================================
//  Initialize global variable with the dimensions of dats
//  ======================================================
    int xdim0_pressurised_boundary = args[0].dat->size[0];
    int ydim0_pressurised_boundary = args[0].dat->size[1];
    int zdim0_pressurised_boundary = args[0].dat->size[2];
    int xdim1_pressurised_boundary = args[1].dat->size[0];
    int ydim1_pressurised_boundary = args[1].dat->size[1];
    int xdim2_pressurised_boundary = args[2].dat->size[0];
    int ydim2_pressurised_boundary = args[2].dat->size[1];
    int xdim3_pressurised_boundary = args[3].dat->size[0];
    int ydim3_pressurised_boundary = args[3].dat->size[1];
    int xdim4_pressurised_boundary = args[4].dat->size[0];
    int ydim4_pressurised_boundary = args[4].dat->size[1];

//  =======================================================
//  Set up initial pointers and exchange halos if necessary
//  =======================================================
    int base0 = args[0].dat->base_offset;
    double * __restrict__ f_copy_p = (double *)(args[0].data_d + base0);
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
    double *arg8h = (double *)args[8].data;
    int w_dim = args[8].dim;

    consts_bytes += ROUND_UP(w_dim*sizeof(double));
    int *arg10h = (int *)args[10].data;
    int dims_dim = args[10].dim;

    consts_bytes += ROUND_UP(dims_dim*sizeof(int));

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

    args[8].data = block->instance->OPS_consts_h + consts_bytes;
    args[8].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < w_dim; d++)
        ((double *)args[8].data)[d] = arg8h[d];

    consts_bytes += ROUND_UP(w_dim*sizeof(double));

    args[10].data = block->instance->OPS_consts_h + consts_bytes;
    args[10].data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < dims_dim; d++)
        ((int *)args[10].data)[d] = arg10h[d];

    consts_bytes += ROUND_UP(dims_dim*sizeof(int));

    mvConstArraysToDevice(block->instance, consts_bytes);

    int * __restrict__ cx = (int *)args[5].data_d;
    int * __restrict__ cy = (int *)args[6].data_d;
    int * __restrict__ cz = (int *)args[7].data_d;
    double * __restrict__ w = (double *)args[8].data_d;
    int * __restrict__ dims = (int *)args[10].data_d;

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
        block->instance->OPS_kernels[7].mpi_time += __t2 - __t1;
    }

    #pragma omp target teams distribute parallel for collapse(3)
    for (int n_z = start_indx2; n_z < end_indx2; n_z++)
    {
        for (int n_y = start_indx1; n_y < end_indx1; n_y++)
        {
            for (int n_x = start_indx0; n_x < end_indx0; n_x++)
            {
                int idx[] = {arg_idx[0] + n_x, arg_idx[1] + n_y, arg_idx[2] + n_z};
#ifdef OPS_SOA
                 ACC<double> f_copy(27,xdim0_pressurised_boundary, ydim0_pressurised_boundary, zdim0_pressurised_boundary, f_copy_p + (n_x * 1) + (n_y * xdim0_pressurised_boundary * 1) + (n_z * xdim0_pressurised_boundary * ydim0_pressurised_boundary * 1));
#else
                 ACC<double> f_copy(27,xdim0_pressurised_boundary, ydim0_pressurised_boundary, zdim0_pressurised_boundary, f_copy_p + 27 * ((n_x * 1) + (n_y * xdim0_pressurised_boundary * 1) + (n_z * xdim0_pressurised_boundary * ydim0_pressurised_boundary * 1)));
#endif

                const  ACC<double> rho(xdim1_pressurised_boundary, ydim1_pressurised_boundary, rho_p + (n_x * 1) + (n_y * xdim1_pressurised_boundary * 1) + (n_z * xdim1_pressurised_boundary * ydim1_pressurised_boundary * 1));

                const  ACC<double> ux(xdim2_pressurised_boundary, ydim2_pressurised_boundary, ux_p + (n_x * 1) + (n_y * xdim2_pressurised_boundary * 1) + (n_z * xdim2_pressurised_boundary * ydim2_pressurised_boundary * 1));

                const  ACC<double> uy(xdim3_pressurised_boundary, ydim3_pressurised_boundary, uy_p + (n_x * 1) + (n_y * xdim3_pressurised_boundary * 1) + (n_z * xdim3_pressurised_boundary * ydim3_pressurised_boundary * 1));

                const  ACC<double> uz(xdim4_pressurised_boundary, ydim4_pressurised_boundary, uz_p + (n_x * 1) + (n_y * xdim4_pressurised_boundary * 1) + (n_z * xdim4_pressurised_boundary * ydim4_pressurised_boundary * 1));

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
        }
    }

    if (block->instance->OPS_diags > 1)
    {
        ops_timers_core(&__c1, &__t1);
        block->instance->OPS_kernels[7].time += __t1 - __t2;
    }

#ifndef OPS_LAZY
    ops_set_dirtybit_device(args, 11);
    ops_set_halo_dirtybit3(&args[0], range);
#endif

    if (block->instance->OPS_diags > 1)
    {
//      ====================
//      Update kernel record
//      ====================
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[7].mpi_time += __t2 -__t1;
        block->instance->OPS_kernels[7].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg0);
        block->instance->OPS_kernels[7].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg1);
        block->instance->OPS_kernels[7].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg2);
        block->instance->OPS_kernels[7].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg3);
        block->instance->OPS_kernels[7].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg4);
    }
}

#ifdef OPS_LAZY
void ops_par_loop_pressurised_boundary(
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

    create_kerneldesc_and_enque("pressurised_boundary", args, 11, 7, dim, 1, range, block, ops_par_loop_pressurised_boundary_execute);
}
#endif

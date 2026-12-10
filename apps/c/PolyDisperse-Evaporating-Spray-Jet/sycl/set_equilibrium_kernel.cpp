// Auto-generated at 2026-12-10 01:32:03.552380 by ops-translator


//  ==================
//  Host stub function
//  ==================
#ifndef OPS_LAZY
void ops_par_loop_set_equilibrium(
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
    if (!ops_checkpointing_before(args, 9, range, 5)) return;
#endif

    if (block->instance->OPS_diags > 1)
    {
        ops_timing_realloc(block->instance, 5, "set_equilibrium");
        block->instance->OPS_kernels[5].count++;
        ops_timers_core(&__c1, &__t1);
    }

#ifdef OPS_DEBUG
    ops_register_args(block->instance, args, "set_equilibrium");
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
    if (compute_ranges(args, 9, block, range, start_indx, end_indx, arg_idx) < 0) return;
#endif

//  ======================================================
//  Initialize global variable with the dimensions of dats
//  ======================================================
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

    int *arg5h = (int *)args[5].data;

    int *arg6h = (int *)args[6].data;

    int *arg7h = (int *)args[7].data;

    double *arg8h = (double *)args[8].data;

    int consts_bytes = 0;

    consts_bytes += ROUND_UP(arg5.dim*sizeof(int));

    consts_bytes += ROUND_UP(arg6.dim*sizeof(int));

    consts_bytes += ROUND_UP(arg7.dim*sizeof(int));

    consts_bytes += ROUND_UP(arg8.dim*sizeof(double));

    reallocConstArrays(block->instance, consts_bytes);
    consts_bytes = 0;

    consts_bytes = 0;
    arg5.data = block->instance->OPS_consts_h + consts_bytes;
    int* arg5_data_d = (int*)(block->instance->OPS_consts_d + consts_bytes);
    for (int d = 0; d < arg5.dim; d++)     ((int *)arg5.data)[d] = arg5h[d];
    consts_bytes += ROUND_UP(arg5.dim*sizeof(int));
    consts_bytes = 0;
    arg6.data = block->instance->OPS_consts_h + consts_bytes;
    int* arg6_data_d = (int*)(block->instance->OPS_consts_d + consts_bytes);
    for (int d = 0; d < arg6.dim; d++)     ((int *)arg6.data)[d] = arg6h[d];
    consts_bytes += ROUND_UP(arg6.dim*sizeof(int));
    consts_bytes = 0;
    arg7.data = block->instance->OPS_consts_h + consts_bytes;
    int* arg7_data_d = (int*)(block->instance->OPS_consts_d + consts_bytes);
    for (int d = 0; d < arg7.dim; d++)     ((int *)arg7.data)[d] = arg7h[d];
    consts_bytes += ROUND_UP(arg7.dim*sizeof(int));
    consts_bytes = 0;
    arg8.data = block->instance->OPS_consts_h + consts_bytes;
    double* arg8_data_d = (double*)(block->instance->OPS_consts_d + consts_bytes);
    for (int d = 0; d < arg8.dim; d++)     ((double *)arg8.data)[d] = arg8h[d];
    consts_bytes += ROUND_UP(arg8.dim*sizeof(double));

    mvConstArraysToDevice(block->instance, consts_bytes);

#ifndef OPS_LAZY
//  =============
//  Halo exchange
//  =============
    ops_H_D_exchanges_device(args, 9);
    ops_halo_exchanges(args, 9, range);
#endif

    if (block->instance->OPS_diags > 1) {
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[5].mpi_time += __t2 - __t1;
    }

    int start_0 = start_indx[0];
    int end_0 = end_indx[0];
    int start_1 = start_indx[1];
    int end_1 = end_indx[1];
    int start_2 = start_indx[2];
    int end_2 = end_indx[2];

    if ((end_indx[0]-start_indx[0])>0 && (end_indx[1]-start_indx[1])>0 && (end_indx[2]-start_indx[2])>0) {
        block->instance->sycl_instance->queue->submit([&](cl::sycl::handler &cgh) {

            cgh.parallel_for<class set_equilibrium_kernel>(cl::sycl::nd_range<3>(cl::sycl::range<3>(
                ((end_indx[2]-start_indx[2]-1)/block->instance->OPS_block_size_z+1)*block->instance->OPS_block_size_z,
                ((end_indx[1]-start_indx[1]-1)/block->instance->OPS_block_size_y+1)*block->instance->OPS_block_size_y,
                ((end_indx[0]-start_indx[0]-1)/block->instance->OPS_block_size_x+1)*block->instance->OPS_block_size_x)
                , cl::sycl::range<3>(
                    block->instance->OPS_block_size_z,
                    block->instance->OPS_block_size_y,
                    block->instance->OPS_block_size_x)
            )
            , [=](cl::sycl::nd_item<3> item
            ) [[intel::kernel_args_restrict]] {

                int n_z = item.get_global_id()[0]+start_2;
                int n_y = item.get_global_id()[1]+start_1;
                int n_x = item.get_global_id()[2]+start_0;

#ifdef OPS_SOA
                 ACC<double> f(27,xdim0_set_equilibrium, ydim0_set_equilibrium, zdim0_set_equilibrium, f_p + (n_x * 1) + (n_y * xdim0_set_equilibrium * 1) + (n_z * xdim0_set_equilibrium * ydim0_set_equilibrium * 1));
#else
                 ACC<double> f(27,xdim0_set_equilibrium, ydim0_set_equilibrium, zdim0_set_equilibrium, f_p + 27 * ((n_x * 1) + (n_y * xdim0_set_equilibrium * 1) + (n_z * xdim0_set_equilibrium * ydim0_set_equilibrium * 1)));
#endif
                const  ACC<double> rho(xdim1_set_equilibrium, ydim1_set_equilibrium, rho_p + (n_x * 1) + (n_y * xdim1_set_equilibrium * 1) + (n_z * xdim1_set_equilibrium * ydim1_set_equilibrium * 1));
                const  ACC<double> ux(xdim2_set_equilibrium, ydim2_set_equilibrium, ux_p + (n_x * 1) + (n_y * xdim2_set_equilibrium * 1) + (n_z * xdim2_set_equilibrium * ydim2_set_equilibrium * 1));
                const  ACC<double> uy(xdim3_set_equilibrium, ydim3_set_equilibrium, uy_p + (n_x * 1) + (n_y * xdim3_set_equilibrium * 1) + (n_z * xdim3_set_equilibrium * ydim3_set_equilibrium * 1));
                const  ACC<double> uz(xdim4_set_equilibrium, ydim4_set_equilibrium, uz_p + (n_x * 1) + (n_y * xdim4_set_equilibrium * 1) + (n_z * xdim4_set_equilibrium * ydim4_set_equilibrium * 1));

                const int *cx = arg5_data_d;
                const int *cy = arg6_data_d;
                const int *cz = arg7_data_d;
                const double *w = arg8_data_d;

// =========
// User code
// =========
                if (n_x < end_0 && n_y < end_1 && n_z < end_2) {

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

            });
        });
    }

    if (block->instance->OPS_diags > 1) {
        block->instance->sycl_instance->queue->wait();
        ops_timers_core(&__c1, &__t1);
        block->instance->OPS_kernels[5].time += __t1 - __t2;
    }

#ifndef OPS_LAZY
    ops_set_dirtybit_device(args, 9);
    ops_set_halo_dirtybit3(&args[0], range);
#endif

    if (block->instance->OPS_diags > 1) {
//      ====================
//      Update kernel record
//      ====================
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[5].mpi_time += __t2 -__t1;
        block->instance->OPS_kernels[5].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg0);
        block->instance->OPS_kernels[5].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg1);
        block->instance->OPS_kernels[5].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg2);
        block->instance->OPS_kernels[5].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg3);
        block->instance->OPS_kernels[5].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg4);
    }
}

#ifdef OPS_LAZY
void ops_par_loop_set_equilibrium(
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

    create_kerneldesc_and_enque("set_equilibrium", args, 9, 5, dim, 1, range, block, ops_par_loop_set_equilibrium_execute);
}
#endif

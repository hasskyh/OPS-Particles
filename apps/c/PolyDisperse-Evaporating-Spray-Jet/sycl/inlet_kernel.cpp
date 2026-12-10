// Auto-generated at 2026-12-10 18:43:19.813136 by ops-translator


//  ==================
//  Host stub function
//  ==================
#ifndef OPS_LAZY
void ops_par_loop_inlet(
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
    ops_arg arg6
)
{ 
#else
void ops_par_loop_inlet_execute(ops_kernel_descriptor *desc)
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
#endif

//  ======
//  Timing
//  ======
    double __t1, __t2, __c1, __c2;

    ops_arg args[7];

    args[0] = arg0;
    args[1] = arg1;
    args[2] = arg2;
    args[3] = arg3;
    args[4] = arg4;
    args[5] = arg5;
    args[6] = arg6;

#if defined(CHECKPOINTING) && !defined(OPS_LAZY)
    if (!ops_checkpointing_before(args, 7, range, 10)) return;
#endif

    if (block->instance->OPS_diags > 1)
    {
        ops_timing_realloc(block->instance, 10, "inlet");
        block->instance->OPS_kernels[10].count++;
        ops_timers_core(&__c1, &__t1);
    }

#ifdef OPS_DEBUG
    ops_register_args(block->instance, args, "inlet");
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
    if (compute_ranges(args, 7, block, range, start_indx, end_indx, arg_idx) < 0) return;
#endif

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
    int xdim0_inlet = args[0].dat->size[0];
    int ydim0_inlet = args[0].dat->size[1];
    int zdim0_inlet = args[0].dat->size[2];

//  =======================================================
//  Set up initial pointers and exchange halos if necessary
//  =======================================================
    int base0 = args[0].dat->base_offset;
    double * __restrict__ f_p = (double *)(args[0].data_d + base0);

    double *arg2h = (double *)args[2].data;

    int *arg3h = (int *)args[3].data;

    int *arg4h = (int *)args[4].data;

    int *arg5h = (int *)args[5].data;

    double *arg6h = (double *)args[6].data;

    int consts_bytes = 0;

    consts_bytes += ROUND_UP(arg2.dim*sizeof(double));

    consts_bytes += ROUND_UP(arg3.dim*sizeof(int));

    consts_bytes += ROUND_UP(arg4.dim*sizeof(int));

    consts_bytes += ROUND_UP(arg5.dim*sizeof(int));

    consts_bytes += ROUND_UP(arg6.dim*sizeof(double));

    reallocConstArrays(block->instance, consts_bytes);
    consts_bytes = 0;

    consts_bytes = 0;
    arg2.data = block->instance->OPS_consts_h + consts_bytes;
    double* arg2_data_d = (double*)(block->instance->OPS_consts_d + consts_bytes);
    for (int d = 0; d < arg2.dim; d++)     ((double *)arg2.data)[d] = arg2h[d];
    consts_bytes += ROUND_UP(arg2.dim*sizeof(double));
    consts_bytes = 0;
    arg3.data = block->instance->OPS_consts_h + consts_bytes;
    int* arg3_data_d = (int*)(block->instance->OPS_consts_d + consts_bytes);
    for (int d = 0; d < arg3.dim; d++)     ((int *)arg3.data)[d] = arg3h[d];
    consts_bytes += ROUND_UP(arg3.dim*sizeof(int));
    consts_bytes = 0;
    arg4.data = block->instance->OPS_consts_h + consts_bytes;
    int* arg4_data_d = (int*)(block->instance->OPS_consts_d + consts_bytes);
    for (int d = 0; d < arg4.dim; d++)     ((int *)arg4.data)[d] = arg4h[d];
    consts_bytes += ROUND_UP(arg4.dim*sizeof(int));
    consts_bytes = 0;
    arg5.data = block->instance->OPS_consts_h + consts_bytes;
    int* arg5_data_d = (int*)(block->instance->OPS_consts_d + consts_bytes);
    for (int d = 0; d < arg5.dim; d++)     ((int *)arg5.data)[d] = arg5h[d];
    consts_bytes += ROUND_UP(arg5.dim*sizeof(int));
    consts_bytes = 0;
    arg6.data = block->instance->OPS_consts_h + consts_bytes;
    double* arg6_data_d = (double*)(block->instance->OPS_consts_d + consts_bytes);
    for (int d = 0; d < arg6.dim; d++)     ((double *)arg6.data)[d] = arg6h[d];
    consts_bytes += ROUND_UP(arg6.dim*sizeof(double));

    mvConstArraysToDevice(block->instance, consts_bytes);

#ifndef OPS_LAZY
//  =============
//  Halo exchange
//  =============
    ops_H_D_exchanges_device(args, 7);
    ops_halo_exchanges(args, 7, range);
#endif

    if (block->instance->OPS_diags > 1) {
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[10].mpi_time += __t2 - __t1;
    }

    int start_0 = start_indx[0];
    int end_0 = end_indx[0];
    int arg_idx_0 = arg_idx[0];
    int start_1 = start_indx[1];
    int end_1 = end_indx[1];
    int arg_idx_1 = arg_idx[1];
    int start_2 = start_indx[2];
    int end_2 = end_indx[2];
    int arg_idx_2 = arg_idx[2];

    if ((end_indx[0]-start_indx[0])>0 && (end_indx[1]-start_indx[1])>0 && (end_indx[2]-start_indx[2])>0) {
        block->instance->sycl_instance->queue->submit([&](cl::sycl::handler &cgh) {

            cgh.parallel_for<class inlet_kernel>(cl::sycl::nd_range<3>(cl::sycl::range<3>(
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

                int idx[] = {arg_idx_0+n_x, arg_idx_1+n_y, arg_idx_2+n_z};

#ifdef OPS_SOA
                 ACC<double> f(27,xdim0_inlet, ydim0_inlet, zdim0_inlet, f_p + (n_x * 1) + (n_y * xdim0_inlet * 1) + (n_z * xdim0_inlet * ydim0_inlet * 1));
#else
                 ACC<double> f(27,xdim0_inlet, ydim0_inlet, zdim0_inlet, f_p + 27 * ((n_x * 1) + (n_y * xdim0_inlet * 1) + (n_z * xdim0_inlet * ydim0_inlet * 1)));
#endif

                const double *params = arg2_data_d;
                const int *cx = arg3_data_d;
                const int *cy = arg4_data_d;
                const int *cz = arg5_data_d;
                const double *w = arg6_data_d;

// =========
// User code
// =========
                if (n_x < end_0 && n_y < end_1 && n_z < end_2) {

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

    const double u_y = noise_amp * u_inlet * hash_noise(idx[1], idx[2], step, 1u);
    const double u_z = noise_amp * u_inlet * hash_noise(idx[1], idx[2], step, 2u);
    const double uu  = u_inlet*u_inlet + u_y*u_y + u_z*u_z;

    for (int i = 0; i < 27; i++) {
      double cu = cx[i]*u_inlet + cy[i]*u_y + cz[i]*u_z;
      f(i,0,0,0) = w[i] * density * (1 + 3*cu + 4.5*cu*cu - 1.5*uu);
    }
  }

                }

            });
        });
    }

    if (block->instance->OPS_diags > 1) {
        block->instance->sycl_instance->queue->wait();
        ops_timers_core(&__c1, &__t1);
        block->instance->OPS_kernels[10].time += __t1 - __t2;
    }

#ifndef OPS_LAZY
    ops_set_dirtybit_device(args, 7);
    ops_set_halo_dirtybit3(&args[0], range);
#endif

    if (block->instance->OPS_diags > 1) {
//      ====================
//      Update kernel record
//      ====================
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[10].mpi_time += __t2 -__t1;
        block->instance->OPS_kernels[10].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg0);
    }
}

#ifdef OPS_LAZY
void ops_par_loop_inlet(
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
    ops_arg arg6
    )
{
    ops_arg args[7];

    args[0] = arg0;
    args[1] = arg1;
    args[2] = arg2;
    args[3] = arg3;
    args[4] = arg4;
    args[5] = arg5;
    args[6] = arg6;

    create_kerneldesc_and_enque("inlet", args, 7, 10, dim, 1, range, block, ops_par_loop_inlet_execute);
}
#endif

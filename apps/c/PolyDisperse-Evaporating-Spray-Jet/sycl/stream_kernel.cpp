// Auto-generated at 2026-12-10 18:43:19.815978 by ops-translator


//  ==================
//  Host stub function
//  ==================
#ifndef OPS_LAZY
void ops_par_loop_stream(
    const char *name,
    ops_block block,
    int dim,
    int *range,
    ops_arg arg0,
    ops_arg arg1,
    ops_arg arg2,
    ops_arg arg3,
    ops_arg arg4
)
{ 
#else
void ops_par_loop_stream_execute(ops_kernel_descriptor *desc)
{
    ops_block block = desc->block;
    int dim = desc->dim;
    int *range = desc->range;
    ops_arg arg0 = desc->args[0];
    ops_arg arg1 = desc->args[1];
    ops_arg arg2 = desc->args[2];
    ops_arg arg3 = desc->args[3];
    ops_arg arg4 = desc->args[4];
#endif

//  ======
//  Timing
//  ======
    double __t1, __t2, __c1, __c2;

    ops_arg args[5];

    args[0] = arg0;
    args[1] = arg1;
    args[2] = arg2;
    args[3] = arg3;
    args[4] = arg4;

#if defined(CHECKPOINTING) && !defined(OPS_LAZY)
    if (!ops_checkpointing_before(args, 5, range, 11)) return;
#endif

    if (block->instance->OPS_diags > 1)
    {
        ops_timing_realloc(block->instance, 11, "stream");
        block->instance->OPS_kernels[11].count++;
        ops_timers_core(&__c1, &__t1);
    }

#ifdef OPS_DEBUG
    ops_register_args(block->instance, args, "stream");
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
    if (compute_ranges(args, 5, block, range, start_indx, end_indx, arg_idx) < 0) return;
#endif

//  ======================================================
//  Initialize global variable with the dimensions of dats
//  ======================================================
    int xdim0_stream = args[0].dat->size[0];
    int ydim0_stream = args[0].dat->size[1];
    int zdim0_stream = args[0].dat->size[2];
    int xdim1_stream = args[1].dat->size[0];
    int ydim1_stream = args[1].dat->size[1];
    int zdim1_stream = args[1].dat->size[2];

//  =======================================================
//  Set up initial pointers and exchange halos if necessary
//  =======================================================
    int base0 = args[0].dat->base_offset;
    double * __restrict__ f_p = (double *)(args[0].data_d + base0);

    int base1 = args[1].dat->base_offset;
    double * __restrict__ f_copy_p = (double *)(args[1].data_d + base1);

    int *arg2h = (int *)args[2].data;

    int *arg3h = (int *)args[3].data;

    int *arg4h = (int *)args[4].data;

    int consts_bytes = 0;

    consts_bytes += ROUND_UP(arg2.dim*sizeof(int));

    consts_bytes += ROUND_UP(arg3.dim*sizeof(int));

    consts_bytes += ROUND_UP(arg4.dim*sizeof(int));

    reallocConstArrays(block->instance, consts_bytes);
    consts_bytes = 0;

    consts_bytes = 0;
    arg2.data = block->instance->OPS_consts_h + consts_bytes;
    int* arg2_data_d = (int*)(block->instance->OPS_consts_d + consts_bytes);
    for (int d = 0; d < arg2.dim; d++)     ((int *)arg2.data)[d] = arg2h[d];
    consts_bytes += ROUND_UP(arg2.dim*sizeof(int));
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

    mvConstArraysToDevice(block->instance, consts_bytes);

#ifndef OPS_LAZY
//  =============
//  Halo exchange
//  =============
    ops_H_D_exchanges_device(args, 5);
    ops_halo_exchanges(args, 5, range);
#endif

    if (block->instance->OPS_diags > 1) {
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[11].mpi_time += __t2 - __t1;
    }

    int start_0 = start_indx[0];
    int end_0 = end_indx[0];
    int start_1 = start_indx[1];
    int end_1 = end_indx[1];
    int start_2 = start_indx[2];
    int end_2 = end_indx[2];

    if ((end_indx[0]-start_indx[0])>0 && (end_indx[1]-start_indx[1])>0 && (end_indx[2]-start_indx[2])>0) {
        block->instance->sycl_instance->queue->submit([&](cl::sycl::handler &cgh) {

            cgh.parallel_for<class stream_kernel>(cl::sycl::nd_range<3>(cl::sycl::range<3>(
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
                 ACC<double> f(27,xdim0_stream, ydim0_stream, zdim0_stream, f_p + (n_x * 1) + (n_y * xdim0_stream * 1) + (n_z * xdim0_stream * ydim0_stream * 1));
#else
                 ACC<double> f(27,xdim0_stream, ydim0_stream, zdim0_stream, f_p + 27 * ((n_x * 1) + (n_y * xdim0_stream * 1) + (n_z * xdim0_stream * ydim0_stream * 1)));
#endif
#ifdef OPS_SOA
                const  ACC<double> f_copy(27,xdim1_stream, ydim1_stream, zdim1_stream, f_copy_p + (n_x * 1) + (n_y * xdim1_stream * 1) + (n_z * xdim1_stream * ydim1_stream * 1));
#else
                const  ACC<double> f_copy(27,xdim1_stream, ydim1_stream, zdim1_stream, f_copy_p + 27 * ((n_x * 1) + (n_y * xdim1_stream * 1) + (n_z * xdim1_stream * ydim1_stream * 1)));
#endif

                const int *cx = arg2_data_d;
                const int *cy = arg3_data_d;
                const int *cz = arg4_data_d;

// =========
// User code
// =========
                if (n_x < end_0 && n_y < end_1 && n_z < end_2) {

  for (int i = 0; i < 27; i++) {
    f(i,0,0,0) = f_copy(i, -cx[i], -cy[i], -cz[i]);
  }

                }

            });
        });
    }

    if (block->instance->OPS_diags > 1) {
        block->instance->sycl_instance->queue->wait();
        ops_timers_core(&__c1, &__t1);
        block->instance->OPS_kernels[11].time += __t1 - __t2;
    }

#ifndef OPS_LAZY
    ops_set_dirtybit_device(args, 5);
    ops_set_halo_dirtybit3(&args[0], range);
#endif

    if (block->instance->OPS_diags > 1) {
//      ====================
//      Update kernel record
//      ====================
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[11].mpi_time += __t2 -__t1;
        block->instance->OPS_kernels[11].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg0);
        block->instance->OPS_kernels[11].transfer += ops_compute_transfer(dim, start_indx, end_indx, &arg1);
    }
}

#ifdef OPS_LAZY
void ops_par_loop_stream(
    const char *name,
    ops_block block,
    int dim,
    int *range,
    ops_arg arg0,
    ops_arg arg1,
    ops_arg arg2,
    ops_arg arg3,
    ops_arg arg4
    )
{
    ops_arg args[5];

    args[0] = arg0;
    args[1] = arg1;
    args[2] = arg2;
    args[3] = arg3;
    args[4] = arg4;

    create_kerneldesc_and_enque("stream", args, 5, 11, dim, 1, range, block, ops_par_loop_stream_execute);
}
#endif

// Auto-generated at 2026-12-09 17:39:48.502070 by ops-translator

__constant__ int dims_pressurised_boundary[11][2];
static int dims_pressurised_boundary_h[11][2] = {{0}};

//  =============
//  User function
//  =============
__device__ void pressurised_boundary_gpu(ACC<double> &f_copy, const ACC<double> &rho, const ACC<double> &ux, const ACC<double> &uy, const ACC<double> &uz, const int *cx, const int *cy, const int *cz, const double *w, const int *idx, const int *dims) {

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

//  ============================
//  Cuda kernel wrapper function
//  ============================
__global__ void ops_pressurised_boundary(double* __restrict arg0, int xstride_0, int ystride_0, int zstride_0, 
double* __restrict arg1, int xstride_1, int ystride_1, int zstride_1, 
double* __restrict arg2, int xstride_2, int ystride_2, int zstride_2, 
double* __restrict arg3, int xstride_3, int ystride_3, int zstride_3, 
double* __restrict arg4, int xstride_4, int ystride_4, int zstride_4, 
const int* __restrict arg5, 
const int* __restrict arg6, 
const int* __restrict arg7, 
const double* __restrict arg8, 
int arg_idx0, int arg_idx1, int arg_idx2, 
const int* __restrict arg10, 
int size0, int size1, int size2) {

    int idx_z = blockDim.z * blockIdx.z + threadIdx.z;
    int idx_y = blockDim.y * blockIdx.y + threadIdx.y;
    int idx_x = blockDim.x * blockIdx.x + threadIdx.x;

    int arg_idx[3];
    arg_idx[0] = arg_idx0+idx_x;
    arg_idx[1] = arg_idx1+idx_y;
    arg_idx[2] = arg_idx2+idx_z;

    arg0 += idx_x * xstride_0*27 + idx_y * ystride_0*27 * dims_pressurised_boundary[0][0] + idx_z * zstride_0*27 * dims_pressurised_boundary[0][0] * dims_pressurised_boundary[0][1];
    arg1 += idx_x * xstride_1*1 + idx_y * ystride_1*1 * dims_pressurised_boundary[1][0] + idx_z * zstride_1*1 * dims_pressurised_boundary[1][0] * dims_pressurised_boundary[1][1];
    arg2 += idx_x * xstride_2*1 + idx_y * ystride_2*1 * dims_pressurised_boundary[2][0] + idx_z * zstride_2*1 * dims_pressurised_boundary[2][0] * dims_pressurised_boundary[2][1];
    arg3 += idx_x * xstride_3*1 + idx_y * ystride_3*1 * dims_pressurised_boundary[3][0] + idx_z * zstride_3*1 * dims_pressurised_boundary[3][0] * dims_pressurised_boundary[3][1];
    arg4 += idx_x * xstride_4*1 + idx_y * ystride_4*1 * dims_pressurised_boundary[4][0] + idx_z * zstride_4*1 * dims_pressurised_boundary[4][0] * dims_pressurised_boundary[4][1];

    if(idx_x < size0 && idx_y < size1 && idx_z < size2) {

        ACC<double> argp0(27, dims_pressurised_boundary[0][0], dims_pressurised_boundary[0][1], 0, arg0);
        const ACC<double> argp1(dims_pressurised_boundary[1][0], dims_pressurised_boundary[1][1], arg1);
        const ACC<double> argp2(dims_pressurised_boundary[2][0], dims_pressurised_boundary[2][1], arg2);
        const ACC<double> argp3(dims_pressurised_boundary[3][0], dims_pressurised_boundary[3][1], arg3);
        const ACC<double> argp4(dims_pressurised_boundary[4][0], dims_pressurised_boundary[4][1], arg4);

        pressurised_boundary_gpu(argp0, argp1, argp2, argp3, argp4, arg5, arg6, arg7, arg8, arg_idx, arg10);

    }// End of cuda index in_range check

}// End of cuda kernel wrapper function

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

#if defined(OPS_MPI)
#if defined(OPS_LAZY)
    sub_block_list sb = OPS_sub_block_list[block->index];
    arg_idx[0] = sb->decomp_disp[0]+start_indx[0];
    arg_idx[1] = sb->decomp_disp[1]+start_indx[1];
    arg_idx[2] = sb->decomp_disp[2]+start_indx[2];
#endif  // OPS_LAZY
#else   // OPS_MPI
    arg_idx[0] = start_indx[0];
    arg_idx[1] = start_indx[1];
    arg_idx[2] = start_indx[2];
#endif  // OPS_MPI

    int xdim0 = args[0].dat->size[0];
    int ydim0 = args[0].dat->size[1];
    int xdim1 = args[1].dat->size[0];
    int ydim1 = args[1].dat->size[1];
    int xdim2 = args[2].dat->size[0];
    int ydim2 = args[2].dat->size[1];
    int xdim3 = args[3].dat->size[0];
    int ydim3 = args[3].dat->size[1];
    int xdim4 = args[4].dat->size[0];
    int ydim4 = args[4].dat->size[1];

    if (xdim0 != dims_pressurised_boundary_h[0][0] || ydim0 != dims_pressurised_boundary_h[0][1] || xdim1 != dims_pressurised_boundary_h[1][0] || ydim1 != dims_pressurised_boundary_h[1][1] || xdim2 != dims_pressurised_boundary_h[2][0] || ydim2 != dims_pressurised_boundary_h[2][1] || xdim3 != dims_pressurised_boundary_h[3][0] || ydim3 != dims_pressurised_boundary_h[3][1] || xdim4 != dims_pressurised_boundary_h[4][0] || ydim4 != dims_pressurised_boundary_h[4][1]) {
        dims_pressurised_boundary_h[0][0] = xdim0;
        dims_pressurised_boundary_h[0][1] = ydim0;
        dims_pressurised_boundary_h[1][0] = xdim1;
        dims_pressurised_boundary_h[1][1] = ydim1;
        dims_pressurised_boundary_h[2][0] = xdim2;
        dims_pressurised_boundary_h[2][1] = ydim2;
        dims_pressurised_boundary_h[3][0] = xdim3;
        dims_pressurised_boundary_h[3][1] = ydim3;
        dims_pressurised_boundary_h[4][0] = xdim4;
        dims_pressurised_boundary_h[4][1] = ydim4;

        cutilSafeCall(block->instance->ostream(), cudaMemcpyToSymbol( dims_pressurised_boundary, dims_pressurised_boundary_h, sizeof(dims_pressurised_boundary)));
    }

    int *arg5h = (int*)arg5.data;
    int *arg6h = (int*)arg6.data;
    int *arg7h = (int*)arg7.data;
    double *arg8h = (double*)arg8.data;
    int *arg10h = (int*)arg10.data;

    int x_size = MAX(0,end_indx[0]-start_indx[0]);
    int y_size = MAX(0,end_indx[1]-start_indx[1]);
    int z_size = MAX(0,end_indx[2]-start_indx[2]);

    dim3 grid( (x_size-1)/block->instance->OPS_block_size_x + 1, (y_size-1)/block->instance->OPS_block_size_y + 1, (z_size-1)/block->instance->OPS_block_size_z + 1);

    dim3 tblock(block->instance->OPS_block_size_x,block->instance->OPS_block_size_y,block->instance->OPS_block_size_z);

    int consts_bytes = 0;

    consts_bytes += ROUND_UP(arg5.dim*sizeof(int));
    consts_bytes += ROUND_UP(arg6.dim*sizeof(int));
    consts_bytes += ROUND_UP(arg7.dim*sizeof(int));
    consts_bytes += ROUND_UP(arg8.dim*sizeof(double));
    consts_bytes += ROUND_UP(arg10.dim*sizeof(int));

    reallocConstArrays(block->instance, consts_bytes);
    consts_bytes = 0;

    arg5.data = block->instance->OPS_consts_h + consts_bytes;
    arg5.data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < arg5.dim; d++)    ((int *)arg5.data)[d] = arg5h[d];
    consts_bytes += ROUND_UP(arg5.dim*sizeof(int));
    arg6.data = block->instance->OPS_consts_h + consts_bytes;
    arg6.data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < arg6.dim; d++)    ((int *)arg6.data)[d] = arg6h[d];
    consts_bytes += ROUND_UP(arg6.dim*sizeof(int));
    arg7.data = block->instance->OPS_consts_h + consts_bytes;
    arg7.data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < arg7.dim; d++)    ((int *)arg7.data)[d] = arg7h[d];
    consts_bytes += ROUND_UP(arg7.dim*sizeof(int));
    arg8.data = block->instance->OPS_consts_h + consts_bytes;
    arg8.data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < arg8.dim; d++)    ((double *)arg8.data)[d] = arg8h[d];
    consts_bytes += ROUND_UP(arg8.dim*sizeof(double));
    arg10.data = block->instance->OPS_consts_h + consts_bytes;
    arg10.data_d = block->instance->OPS_consts_d + consts_bytes;
    for (int d = 0; d < arg10.dim; d++)    ((int *)arg10.data)[d] = arg10h[d];
    consts_bytes += ROUND_UP(arg10.dim*sizeof(int));

    mvConstArraysToDevice(block->instance, consts_bytes);

    long long int dat0 = (block->instance->OPS_soa ? args[0].dat->type_size : args[0].dat->elem_size);
    long long int dat1 = (block->instance->OPS_soa ? args[1].dat->type_size : args[1].dat->elem_size);
    long long int dat2 = (block->instance->OPS_soa ? args[2].dat->type_size : args[2].dat->elem_size);
    long long int dat3 = (block->instance->OPS_soa ? args[3].dat->type_size : args[3].dat->elem_size);
    long long int dat4 = (block->instance->OPS_soa ? args[4].dat->type_size : args[4].dat->elem_size);

    char *p_a[11];

//  =======================
//  set up initial pointers
//  =======================
    long long int base0 = args[0].dat->base_offset + dat0 * 1 * (start_indx[0] * args[0].stencil->stride[0]);
    base0 = base0 + dat0 * 
                     args[0].dat->size[0] * 
                     (start_indx[1] * args[0].stencil->stride[1]);
    base0 = base0 + dat0 * 
                     args[0].dat->size[0] * 
                     args[0].dat->size[1] * 
                     (start_indx[2] * args[0].stencil->stride[2]);
    p_a[0] = (char *)args[0].data_d + base0;

    long long int base1 = args[1].dat->base_offset + dat1 * 1 * (start_indx[0] * args[1].stencil->stride[0]);
    base1 = base1 + dat1 * 
                     args[1].dat->size[0] * 
                     (start_indx[1] * args[1].stencil->stride[1]);
    base1 = base1 + dat1 * 
                     args[1].dat->size[0] * 
                     args[1].dat->size[1] * 
                     (start_indx[2] * args[1].stencil->stride[2]);
    p_a[1] = (char *)args[1].data_d + base1;

    long long int base2 = args[2].dat->base_offset + dat2 * 1 * (start_indx[0] * args[2].stencil->stride[0]);
    base2 = base2 + dat2 * 
                     args[2].dat->size[0] * 
                     (start_indx[1] * args[2].stencil->stride[1]);
    base2 = base2 + dat2 * 
                     args[2].dat->size[0] * 
                     args[2].dat->size[1] * 
                     (start_indx[2] * args[2].stencil->stride[2]);
    p_a[2] = (char *)args[2].data_d + base2;

    long long int base3 = args[3].dat->base_offset + dat3 * 1 * (start_indx[0] * args[3].stencil->stride[0]);
    base3 = base3 + dat3 * 
                     args[3].dat->size[0] * 
                     (start_indx[1] * args[3].stencil->stride[1]);
    base3 = base3 + dat3 * 
                     args[3].dat->size[0] * 
                     args[3].dat->size[1] * 
                     (start_indx[2] * args[3].stencil->stride[2]);
    p_a[3] = (char *)args[3].data_d + base3;

    long long int base4 = args[4].dat->base_offset + dat4 * 1 * (start_indx[0] * args[4].stencil->stride[0]);
    base4 = base4 + dat4 * 
                     args[4].dat->size[0] * 
                     (start_indx[1] * args[4].stencil->stride[1]);
    base4 = base4 + dat4 * 
                     args[4].dat->size[0] * 
                     args[4].dat->size[1] * 
                     (start_indx[2] * args[4].stencil->stride[2]);
    p_a[4] = (char *)args[4].data_d + base4;

//  =============
//  Halo exchange
//  =============
#ifndef OPS_LAZY
    ops_H_D_exchanges_device(args, 11);
    ops_halo_exchanges(args, 11, range);
#endif

    if (block->instance->OPS_diags > 1) { 
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[7].mpi_time += __t2 - __t1;
    }

//  ==========================================================
//  ops_dat strides for offset calculation in wrapper function
//  ==========================================================
    int xstride_0, ystride_0, zstride_0;
    xstride_0 = args[0].stencil->stride[0];    ystride_0 = args[0].stencil->stride[1];
    zstride_0 = args[0].stencil->stride[2];
    int xstride_1, ystride_1, zstride_1;
    xstride_1 = args[1].stencil->stride[0];    ystride_1 = args[1].stencil->stride[1];
    zstride_1 = args[1].stencil->stride[2];
    int xstride_2, ystride_2, zstride_2;
    xstride_2 = args[2].stencil->stride[0];    ystride_2 = args[2].stencil->stride[1];
    zstride_2 = args[2].stencil->stride[2];
    int xstride_3, ystride_3, zstride_3;
    xstride_3 = args[3].stencil->stride[0];    ystride_3 = args[3].stencil->stride[1];
    zstride_3 = args[3].stencil->stride[2];
    int xstride_4, ystride_4, zstride_4;
    xstride_4 = args[4].stencil->stride[0];    ystride_4 = args[4].stencil->stride[1];
    zstride_4 = args[4].stencil->stride[2];

//  call kernel wrapper function, passing in pointers to data
    if (x_size > 0 && y_size > 0 && z_size > 0) {

        ops_pressurised_boundary<<<grid, tblock >>> (
                   (double *)p_a[0], xstride_0, ystride_0, zstride_0, 
                   (double *)p_a[1], xstride_1, ystride_1, zstride_1, 
                   (double *)p_a[2], xstride_2, ystride_2, zstride_2, 
                   (double *)p_a[3], xstride_3, ystride_3, zstride_3, 
                   (double *)p_a[4], xstride_4, ystride_4, zstride_4, 
                   (int *)arg5.data_d, 
                   (int *)arg6.data_d, 
                   (int *)arg7.data_d, 
                   (double *)arg8.data_d, 
                   arg_idx[0], arg_idx[1], arg_idx[2], 
                   (int *)arg10.data_d, 
                   x_size, y_size, z_size);

    }

    cutilSafeCall(block->instance->ostream(), cudaGetLastError());

    if(block->instance->OPS_diags > 1) {
        cutilSafeCall(block->instance->ostream(), cudaDeviceSynchronize());
        ops_timers_core(&__c1, &__t1);
        block->instance->OPS_kernels[7].time += __t1 - __t2;
    }

#ifndef OPS_LAZY
    ops_set_dirtybit_device(args, 11);
    ops_set_halo_dirtybit3(&args[0], range);
#endif

    if (block->instance->OPS_diags > 1) {
//      ====================
//      Update kernel record
//      ====================
        ops_timers_core(&__c2, &__t2);
        block->instance->OPS_kernels[7].mpi_time += __t2 - __t1;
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

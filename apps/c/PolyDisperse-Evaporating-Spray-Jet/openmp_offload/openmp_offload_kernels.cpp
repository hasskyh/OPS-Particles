// Auto-generated at 2026-12-10 18:43:19.742244 by ops-translator

// headers
#define OPS_3D
#define OPS_API 2
#include "ops_lib_core.h"

#ifdef OPS_MPI
#include "ops_mpi_core.h"
#include <limits>
#endif

typedef struct {
    int size;
    int *xdim, *ydim, *zdim;
    int *strideX, *strideY, *strideZ;
    int *mgridStrideX, *mgridStrideY, *mgridStrideZ;
} argDims_t;

//  global constants
extern int xmax;
extern int ymax;
extern int zmax;

void ops_init_backend(){}

void ops_decl_const_char(OPS_instance *instance, int dim, char const *type, int size, char *dat, char const *name) {
    ops_execute(instance);

    if(!strcmp(name, "xmax")) {
        #pragma omp target enter data map(to:xmax)
    } else
    if(!strcmp(name, "ymax")) {
        #pragma omp target enter data map(to:ymax)
    } else
    if(!strcmp(name, "zmax")) {
        #pragma omp target enter data map(to:zmax)
    } else
    {
        throw OPSException(OPS_RUNTIME_ERROR, "error: unknown const name");
    }
}

// user kernel files
#include "init_particle_grid_kernel.cpp"
#include "set_one_kernel.cpp"
#include "set_val_kernel.cpp"
#include "set_zero_kernel.cpp"
#include "set_equilibrium_kernel.cpp"
#include "collide_kernel.cpp"
#include "closed_boundary_kernel.cpp"
#include "pressurised_boundary_kernel.cpp"
#include "closed_kernel.cpp"
#include "inlet_kernel.cpp"
#include "stream_kernel.cpp"
#include "macro_kernel.cpp"


"""Plot orthogonal mid-plane slices of the pdesj fields written by output_grid_dat().

The C++ side writes one text file per field per output step into the working
directory of the executable:
    rho_timestep_N.txt, x_timestep_N.txt, y_timestep_N.txt, z_timestep_N.txt
where x/y/z are the velocity components ux, uy, uz.

Each image has three rows (the xy, xz and yz planes through the chosen point)
and three columns: density deviation, speed with direction arrows, and ux.
The arrows sit on a fixed grid and all have the same length (direction only,
magnitude is the colour behind them). Arrows are hidden where the in-plane
speed is negligible, since the direction there is just numerical noise.

Images go into an img/ folder next to those files (or --out). When several
steps are plotted, the frames also get stitched into img/flow.gif, with the
colour scales fixed across frames so the animation shows real changes.

Usage:
    python plot_flow.py                      latest step, default data dir
    python plot_flow.py 10                   step 10
    python plot_flow.py --all --noshow       every step: PNGs plus flow.gif
    python plot_flow.py --all --fps 4        slower gif
    python plot_flow.py --dir some/folder    read from another folder
    python plot_flow.py --out some/img       write images somewhere else
    python plot_flow.py --i 8 --j 8 --k 8    where the three planes cut
                                             (default: the middle of each axis)
    python plot_flow.py --stride 4           one arrow every 4 cells
    python plot_flow.py --arrow-min 0.1      hide arrows below 10% of max speed
"""
import argparse
import glob
import os
import re
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_DIR = HERE


def read_ops_grid(filename):
    """Read a 1-component 3D dat written by ops_print_dat_to_txtfile.

    Returns an array indexed [z, y, x] with the halo layers removed.
    """
    with open(filename) as f:
        text = f.read()

    # ops_print_dat_to_txtfile appends, so a file that was not cleaned between
    # runs holds several blocks. Use the last one.
    blocks = text.split('ops_dat:')
    blocks = [b for b in blocks if b.strip()]
    if len(blocks) > 1:
        print(f"warning: {os.path.basename(filename)} holds {len(blocks)} "
              "blocks (not cleaned between runs?), using the last one")
    block = blocks[-1]

    lines = block.splitlines()
    dims = None
    data_start = None
    for i, line in enumerate(lines):
        if line.startswith('block Dims'):
            dims = [int(d) for d in re.findall(r'\[(\d+)\]', line)]
        if line.startswith('elem size'):
            data_start = i + 1
            break
    if dims is None or data_start is None or len(dims) != 3:
        raise ValueError(f"{filename}: could not parse the OPS header")

    nx, ny, nz = dims
    values = np.array(' '.join(lines[data_start:]).split(), dtype=float)
    if values.size != nx * ny * nz:
        raise ValueError(f"{filename}: expected {nx * ny * nz} values, "
                         f"found {values.size} (is this a 1-component dat?)")

    # x varies fastest in the OPS text output
    grid = values.reshape(nz, ny, nx)
    return grid[1:-1, 1:-1, 1:-1]  # drop the one-cell halo


def read_particles(filename):
    """Read particle positions written by ops_particle_print_data_to_txtfile.

    Returns an (N, 3) array of x, y, z in cell units (the same units as the
    grid indices, so they line up with the imshow pixels), or None if the
    file does not exist. Like the grid files this one is appended to, so a
    file that was not cleaned between runs holds several blocks; the last
    one is used.
    """
    if not os.path.exists(filename):
        return None
    with open(filename) as f:
        text = f.read()

    blocks = [b for b in text.split('Particle:') if b.strip()]
    if not blocks:
        return np.empty((0, 3))
    if len(blocks) > 1:
        print(f"warning: {os.path.basename(filename)} holds {len(blocks)} "
              "blocks (not cleaned between runs?), using the last one")

    rows = []
    past_header = False
    for line in blocks[-1].splitlines():
        parts = line.split()
        if not parts:
            continue
        if not past_header:
            # the column-name line is the first one starting with 'x'
            past_header = parts[0] == 'x'
            continue
        rows.append([float(v) for v in parts[:3]])
    return np.array(rows) if rows else np.empty((0, 3))


def list_steps(data_dir):
    steps = []
    for path in glob.glob(os.path.join(data_dir, 'rho_timestep_*.txt')):
        m = re.search(r'rho_timestep_(\d+)\.txt$', path)
        if m:
            steps.append(int(m.group(1)))
    return sorted(steps)


def pick(name, value, n):
    """Slice index along one axis: the middle unless given, with a range check."""
    if value is None:
        return n // 2
    if not 0 <= value < n:
        sys.exit(f"--{name} {value} is outside 0..{n - 1}")
    return value


def load_step(data_dir, step, i, j, k, rho0, slab=None, with_particles=True):
    """Return the three orthogonal slices of every field for one step.

    Each plane is a dict with 2D arrays indexed [vertical, horizontal]:
    drho, ux and speed, plus the two in-plane velocity components (a along the
    horizontal axis, b along the vertical one). It also holds px/py, the
    particle coordinates along the horizontal/vertical axes of that plane, and
    n_particles (total in the domain, or None if there is no particle file).

    slab=None projects every particle onto each plane; slab=W keeps only the
    particles within W/2 cells of the plane.
    """
    def path(name):
        return os.path.join(data_dir, f'{name}_timestep_{step}.txt')

    rho = read_ops_grid(path('rho'))
    ux = read_ops_grid(path('x'))
    uy = read_ops_grid(path('y'))
    uz = read_ops_grid(path('z'))

    nz, ny, nx = rho.shape
    i = pick('i', i, nx)
    j = pick('j', j, ny)
    k = pick('k', k, nz)

    drho = rho - rho0
    speed = np.sqrt(ux**2 + uy**2 + uz**2)

    parts = None
    if with_particles:
        parts = read_particles(os.path.join(data_dir, f'particle_data_{step}.txt'))

    def particle_xy(hcol, vcol, ncol, plane_index):
        """Particle coordinates (horizontal, vertical) for one plane."""
        if parts is None or parts.size == 0:
            return np.empty(0), np.empty(0)
        keep = np.ones(len(parts), dtype=bool)
        if slab is not None:
            keep = np.abs(parts[:, ncol] - plane_index) <= 0.5 * slab
        return parts[keep, hcol], parts[keep, vcol]

    def cut(sel, a, b, h, v, label, pxy):
        # .copy() so the small 2D slice does not keep the whole 3D array alive
        return dict(drho=drho[sel].copy(), ux=ux[sel].copy(),
                    speed=speed[sel].copy(),
                    a=a[sel].copy(), b=b[sel].copy(), h=h, v=v, label=label,
                    px=pxy[0], py=pxy[1],
                    n_particles=None if parts is None else len(parts))

    return [
        cut(np.s_[k, :, :], ux, uy, 'x', 'y', f'z = {k}',
            particle_xy(0, 1, 2, k)),                          # xy plane
        cut(np.s_[:, j, :], ux, uz, 'x', 'z', f'y = {j}',
            particle_xy(0, 2, 1, j)),                          # xz plane
        cut(np.s_[:, :, i], uy, uz, 'y', 'z', f'x = {i}',
            particle_xy(1, 2, 0, i)),                          # yz plane
    ]


def scales_over(steps_planes):
    """Colour limits that cover every frame and plane, so an animation is comparable."""
    tiny = 1e-12
    planes = [p for planes in steps_planes for p in planes]
    return dict(
        drho=max(max(np.abs(p['drho']).max() for p in planes), tiny),
        speed=max(max(p['speed'].max() for p in planes), tiny),
        ux=max(max(np.abs(p['ux']).max() for p in planes), tiny),
    )


def add_arrows(ax, a, b, stride, min_speed):
    """Unit-length direction arrows on a fixed grid.

    Normalising removes the magnitude (the heatmap shows that), and the fixed
    sampling grid stops the arrows jumping between frames. Cells whose in-plane
    speed is below min_speed get no arrow: their direction is just noise.
    """
    ny, nx = a.shape
    xs = np.arange(0, nx, stride)
    ys = np.arange(0, ny, stride)
    X, Y = np.meshgrid(xs, ys)
    A = a[::stride, ::stride]
    B = b[::stride, ::stride]
    mag = np.hypot(A, B)
    keep = mag > min_speed
    if not keep.any():
        return
    # scale_units='xy' with scale = 1/length draws an arrow `length` cells long
    ax.quiver(X[keep], Y[keep], A[keep] / mag[keep], B[keep] / mag[keep],
              angles='xy', scale_units='xy', scale=1.0 / (1.5 * stride),
              pivot='mid', color='white', width=0.004, headwidth=4,
              headlength=4.5, headaxislength=4)


def plot_step(planes, step, outfile, scales, stride, arrow_min, show):
    import matplotlib.pyplot as plt

    fig, axes = plt.subplots(3, 3, figsize=(16, 13), squeeze=False)

    for row, p in enumerate(planes):
        nv, nh = p['drho'].shape
        st = stride

        # Density deviation from rest, symmetric colour scale around zero
        ax = axes[row, 0]
        im = ax.imshow(p['drho'], origin='lower', cmap='RdBu_r',
                       vmin=-scales['drho'], vmax=scales['drho'])
        fig.colorbar(im, ax=ax, label='rho - rho0', fraction=0.046, pad=0.04)
        ax.set_title(f"Density deviation  ({p['label']})")

        # Speed, with unit direction arrows for the in-plane velocity
        ax = axes[row, 1]
        im = ax.imshow(p['speed'], origin='lower', cmap='viridis',
                       vmin=0, vmax=scales['speed'])
        fig.colorbar(im, ax=ax, label='|u|', fraction=0.046, pad=0.04)
        xs = np.arange(0, nh, st)
        ys = np.arange(0, nv, st)
        X, Y = np.meshgrid(xs, ys)
        seeds = np.column_stack([X.ravel(), Y.ravel()])
        ax.streamplot(np.arange(nh), np.arange(nv), p['a'], p['b'],
                    color='white', linewidth=0.6, density=1.3, arrowsize=0.8,
                    start_points=seeds)
        #add_arrows(ax, p['a'], p['b'], st, arrow_min * scales['speed'])
        ax.set_title(f"Speed and direction  ({p['label']})")

        # ux, symmetric colour scale
        ax = axes[row, 2]
        im = ax.imshow(p['ux'], origin='lower', cmap='RdBu_r',
                       vmin=-scales['ux'], vmax=scales['ux'])
        fig.colorbar(im, ax=ax, label='ux', fraction=0.046, pad=0.04)
        ax.set_title(f"ux  ({p['label']})")

        # Particles on top of every panel, then pin the axes to the grid so
        # the scatter cannot rescale the images
        for ax in axes[row]:
            if len(p['px']):
                ax.scatter(p['px'], p['py'], s=14, c='magenta',
                           edgecolors='black', linewidths=0.4, zorder=5)
            ax.set_xlim(-0.5, nh - 0.5)
            ax.set_ylim(-0.5, nv - 0.5)

        for ax in axes[row]:
            ax.set_xlabel(f"{p['h']} (cells)")
            ax.set_ylabel(f"{p['v']} (cells)")

    n_particles = planes[0]['n_particles']
    title = f'pdesj, step {step}'
    if n_particles is not None:
        title += f'  ({n_particles} particles)'
    fig.suptitle(title, fontsize=13)
    fig.tight_layout()
    fig.savefig(outfile, dpi=100)
    if show:
        plt.show()
    plt.close(fig)


def make_gif(frame_files, gif_path, fps):
    from PIL import Image

    # Load frames lazily, one at a time, as 256-colour images (about 1/3 the
    # memory of RGB), instead of decoding every PNG up front.
    def frame(path):
        with Image.open(path) as im:
            return im.convert('RGB').quantize(colors=256, method=Image.MEDIANCUT)

    first = frame(frame_files[0])
    first.save(gif_path, save_all=True,
               append_images=(frame(p) for p in frame_files[1:]),
               duration=int(1000 / fps), loop=0)


def _load(data_dir, step, args):
    return load_step(data_dir, step, args.i, args.j, args.k, args.rho0,
                     slab=args.slab, with_particles=not args.no_particles)


def _plot(job):
    planes, step, outfile, scales, stride, arrow_min = job
    plot_step(planes, step, outfile, scales, stride, arrow_min, False)
    return outfile


def main():
    p = argparse.ArgumentParser(description=__doc__,
                                formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('step', nargs='?', type=int, help='step to plot (default: latest)')
    p.add_argument('--dir', default=DEFAULT_DIR, help='folder holding the output files')
    p.add_argument('--out', default=None, help='image folder (default: <dir>/img)')
    p.add_argument('--i', type=int, default=None, help='x index of the yz plane')
    p.add_argument('--j', type=int, default=None, help='y index of the xz plane')
    p.add_argument('--k', type=int, default=None, help='z index of the xy plane')
    p.add_argument('--stride', type=int, default=6,
                   help='cells between streamline seed points (default 6; '
                        '1 seeds every cell and is very slow)')
    p.add_argument('--arrow-min', type=float, default=0.05,
                   help='hide arrows where in-plane speed is below this fraction '
                        'of the maximum speed (default 0.05)')
    p.add_argument('--rho0', type=float, default=1.0, help='rest density')
    p.add_argument('--slab', type=float, default=None,
                   help='only show particles within this many cells (total '
                        'thickness) of each plane; default: project all of them')
    p.add_argument('--no-particles', action='store_true',
                   help='ignore particle_data_N.txt files')
    p.add_argument('--all', action='store_true', help='plot every available step')
    p.add_argument('--fps', type=float, default=12.0, help='gif frames per second')
    p.add_argument('--noshow', action='store_true', help='save images without opening windows')
    args = p.parse_args()

    if args.noshow:
        import matplotlib
        matplotlib.use('Agg')

    data_dir = os.path.abspath(args.dir)
    steps = list_steps(data_dir)
    if not steps:
        sys.exit(f'no rho_timestep_*.txt files in {data_dir}\n'
                 'run the simulation first, or pass --dir')

    if args.all:
        chosen = steps
    elif args.step is not None:
        if args.step not in steps:
            sys.exit(f'step {args.step} not found, available: {steps}')
        chosen = [args.step]
    else:
        chosen = [steps[-1]]

    out_dir = os.path.abspath(args.out) if args.out else os.path.join(data_dir, 'img')
    os.makedirs(out_dir, exist_ok=True)

    show = not args.noshow and len(chosen) == 1
    slurm_cpus = os.environ.get('SLURM_CPUS_PER_TASK')
    if slurm_cpus is None:
        max_workers = max(1, (os.cpu_count() or 2) - 2)
    else:
        max_workers = max(1, int(slurm_cpus))
    workers = min(len(chosen), max_workers)
    if args.noshow and workers > 1:
        # Frames are independent, so load and plot them in parallel
        os.environ['MPLBACKEND'] = 'Agg'  # inherited by the worker processes
        from multiprocessing import Pool
        with Pool(workers) as pool:
            print(f'loading {len(chosen)} steps on {workers} processes...', flush=True)
            loaded = pool.starmap(_load, [(data_dir, s, args) for s in chosen])
            scales = scales_over(loaded)  # shared by all frames
            jobs = [(planes, step, os.path.join(out_dir, f'flow_t{step:05d}.png'),
                     scales, args.stride, args.arrow_min)
                    for step, planes in zip(chosen, loaded)]
            frame_files = []
            for outfile in pool.imap(_plot, jobs):
                frame_files.append(outfile)
                print(f'saved {outfile}', flush=True)
    else:
        loaded = [_load(data_dir, s, args) for s in chosen]
        scales = scales_over(loaded)  # shared by all frames
        frame_files = []
        for step, planes in zip(chosen, loaded):
            outfile = os.path.join(out_dir, f'flow_t{step:05d}.png')
            plot_step(planes, step, outfile, scales, args.stride, args.arrow_min, show)
            frame_files.append(outfile)
            print(f'saved {outfile}', flush=True)

    if len(frame_files) > 1:
        gif_path = os.path.join(out_dir, 'flow.gif')
        make_gif(frame_files, gif_path, args.fps)
        print(f'saved {gif_path}')


if __name__ == '__main__':
    main()

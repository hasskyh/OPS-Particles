import glob, os, sys

# ops_print_dat_to_txtfile appends, so clear old output before each run.
# Usage: python clean_output.py [folder]   (default: the build_gcc app folder)
HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_DIR = os.path.join(HERE, '..', '..', '..', 'build_gcc', 'apps', 'c',
                           'PolyDisperse-Evaporating-Spray-Jet')
data_dir = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else DEFAULT_DIR)

patterns = ["rho_timestep_*.txt", "x_timestep_*.txt", "y_timestep_*.txt",
            "z_timestep_*.txt", "particle_data_*.txt", "output.txt",
            os.path.join("img", "flow_t*.png"), os.path.join("img", "flow.gif")]

for pattern in patterns:
    for f in glob.glob(os.path.join(data_dir, pattern)):
        os.remove(f)
        print(f"Deleted {f}")

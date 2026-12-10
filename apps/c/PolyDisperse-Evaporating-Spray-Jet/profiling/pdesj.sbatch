#!/bin/bash
#
#SBATCH --job-name=pdesj-profile # Job name for tracking
#SBATCH --partition=tiger      # Partition you wish to use (see above for list)
#SBATCH --cpus-per-task=3      # Number of CPU threads used by your job, set this upto 128 as required.
#SBATCH --mem-per-cpu=10000     # RAM in MB needed per core (i.e. 3000MB * 128 threads = 384GB RAM)
#SBATCH --time=1-00:00:00      # Job time limiti don
#
#SBATCH --mail-type=END,FAIL,TIME_LIMIT_80 # Events to send email on, remove if you don't want this
#SBATCH --output=joboutput_%j.out # Standard out from your job
#SBATCH --error=joboutput_%j.err  # Standard error from your job

## Initialisation ##

cd /dcs/24/u5604126/OPS/OPS-Particles/apps/c/PolyDisperse-Evaporating-Spray-Jet/profiling

export OMP_NUM_THREADS="${SLURM_CPUS_PER_TASK:-1}"
export OMP_DYNAMIC=FALSE

mkdir -p data
./plot.sh clean data
perf record -F 99 -m 8 --call-graph dwarf -o perf.data -- ./pdesj_seq -OPS_DIAGS=2
perf report --stdio -i perf.data > perf-report.txt

./plot.sh --dir data --all --noshow
## Other examples:
## A Python program
# python3.14 my_program.py
#
## Excutable program (e.g. with shebang or written in C/C++)
# ~/myprogram
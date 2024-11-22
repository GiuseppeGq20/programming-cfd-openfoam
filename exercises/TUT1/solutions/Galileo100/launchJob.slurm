#!/bin/bash
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --partition=g100_usr_prod
#SBATCH --account=tra24_ofoam_0
#SBATCH --reservation=s_tra_ofoam
#SBATCH --time=00:30:00
#SBATCH --output=job-%j.out
#SBATCH --error=job-%j.out

# SET ENVIRONMENT
module load intel-oneapi-compilers/2023.2.1
module load openfoam+/v2406

# LAUNCH EXECUTABLES
blockMesh
icoFoam


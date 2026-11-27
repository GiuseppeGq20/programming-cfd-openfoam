#!/bin/bash
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --partition=dcgp_usr_prod
#SBATCH --gres=tmpfs:10g
#SBATCH --account=tra24_ofoam_0
#SBATCH --reservation=s_tra_ofoam
#SBATCH --time=00:30:00
#SBATCH --output=job-%j.out
#SBATCH --error=job-%j.out

# SET ENVIRONMENT
module load profile/global
module load openfoam+/2406--intel-oneapi-mpi--2021.10.0--oneapi--2023.2.0
module load intel-oneapi-compilers/2023.2.1

# COPY TUTORIAL CASE
cp -r $FOAM_TUTORIALS/incompressible/icoFoam/cavity/cavity .

# LAUNCH EXECUTABLES
blockMesh
icoFoam


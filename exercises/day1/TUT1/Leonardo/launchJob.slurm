#!/bin/bash
#SBATCH --nodes=1
#SBATCH --ntasks-per-node=1
#SBATCH --partition=dcgp_usr_prod
#SBATCH --gres=tmpfs:10g
#SBATCH --account=s_tra_ofoam1
#SBATCH --reservation=s_tra_ofoam1 ## Wednesay
##SBATCH --reservation=s_tra_ofoam2 ## Thursday
##SBATCH --reservation=s_tra_ofoam3 ## Friday
#SBATCH --time=00:30:00
#SBATCH --output=job-%j.out
#SBATCH --error=job-%j.out

# SET ENVIRONMENT


# COPY TUTORIAL CASE
cp -r $FOAM_TUTORIALS/incompressible/icoFoam/cavity/cavity .


# LAUNCH EXECUTABLES




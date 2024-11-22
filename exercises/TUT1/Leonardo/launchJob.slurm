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



# LAUNCH EXECUTABLES




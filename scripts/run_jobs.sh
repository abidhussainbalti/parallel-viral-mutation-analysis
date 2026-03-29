#!/bin/bash
cd ~/viral_mutation/src

echo "=== Sequential Runs ==="
./sequential ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_100.fasta
./sequential ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_1000.fasta
./sequential ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_5000.fasta
./sequential ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_10000.fasta

echo "=== Parallel Runs ==="
mpirun -np 1 ./parallel_mpi ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_10000.fasta
mpirun -np 2 ./parallel_mpi ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_10000.fasta
mpirun -np 4 ./parallel_mpi ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_10000.fasta
mpirun -np 8 ./parallel_mpi ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_10000.fasta
mpirun -np 16 ./parallel_mpi ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_10000.fasta

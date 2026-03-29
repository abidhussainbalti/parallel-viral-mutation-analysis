# Parallel Viral Mutation Frequency Analysis

## Overview
MPI-based parallel computing approach to accelerate viral genome mutation frequency analysis.
Motivated by the need for faster genomic surveillance during disease outbreaks.

## Problem
During outbreak events, institutions like NIH and WHO receive thousands of viral
genome sequences daily. Sequential analysis introduces delays of days to weeks.
This project demonstrates that MPI parallel processing reduces analysis time dramatically.

## Dataset
- Reference genome: NC_045512.2 (SARS-CoV-2 Wuhan strain, NCBI)
- Simulated patient sequences: 100, 1000, 5000, 10000 sequences
- Mutation rate: 0.1% (biologically realistic)

## Project Structure
    data/reference/       - Reference genome (NC_045512.2.fasta)
    data/simulated/       - Simulated patient sequences
    src/                  - Source code
    scripts/              - Job submission scripts
    results/              - Timing results and plots
    report/figures/       - Graphs for report

## How to Run
### Generate simulated sequences
    cd src
    python3 simulate_sequences.py 1000 0.001 ../data/simulated/sequences_1000.fasta

### Compile
    gcc -O2 -std=c99 -o sequential sequential.c
    mpicc -O2 -std=c99 -o parallel_mpi parallel_mpi.c

### Run sequential baseline
    ./sequential ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_10000.fasta

### Run parallel version
    mpirun -np 4 ./parallel_mpi ../data/reference/NC_045512.2.fasta ../data/simulated/sequences_10000.fasta

### Run all benchmarks
    bash scripts/run_jobs.sh

## Results Summary
| Processes | Time (s) | Speedup |
|-----------|----------|---------|
| Sequential| 0.9966   | 1.0x    |
| 1         | 0.3738   | 2.67x   |
| 2         | 0.1862   | 5.35x   |
| 4         | 0.0947   | 10.52x  |
| 8         | 0.0515   | 19.35x  |
| 16        | 0.0620   | 16.07x  |

## Key Finding
Optimal performance at 8 processes. Beyond 8, communication overhead outweighs
computation gains - demonstrating Amdahl's Law in practice.

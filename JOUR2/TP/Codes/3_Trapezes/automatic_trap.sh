#!/bin/bash
rm -f scalabilite_trapeze.dat
for nt in 1 2 4 8 16 32 48 60 80; do
    export OMP_NUM_THREADS=$nt
    ./trapezes
done
cat scalabilite_trapeze.dat
gnuplot trapezes.gp

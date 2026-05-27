#!/bin/bash
# Suppose que tu as compilé trois binaires : goldbach_static, goldbach_dynamic, goldbach_guided
for sched in static dynamic guided; do
    rm -f scalabilite_${sched}.dat
    for nt in 1 2 4 8 16 32 48 60 80; do
        export OMP_NUM_THREADS=$nt
        ./goldbach_${sched}
    done
done
gnuplot scalabilite.gp

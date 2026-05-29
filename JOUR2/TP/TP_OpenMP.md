# TP 02 - OpenMP

## Exercice 1

### Question 1

```bash
$ lscpu
CPU(s):                      96
  On-line CPU(s) list:       0-95
Vendor ID:                   AuthenticAMD
  Model name:                AMD EPYC 7352 24-Core Processor
    CPU family:              23
    Model:                   49
    Thread(s) per core:      2
    Core(s) per socket:      24
    Socket(s):               2
```

$2 * 24 * 2 = 96$

### Question 2

```fortran
program hello_world

   use omp_lib
   implicit none
   logical :: p
   integer :: rank, nthreads, num_procs

   ! Question 2
   print *, "Question 2"
   num_procs = omp_get_num_procs()
   print *, "Number of processors available: ", num_procs

end program hello_world

```

### Question 3

```fortran
program hello_world

   use omp_lib
   implicit none
   logical :: p
   integer :: rank, nthreads, num_procs

   ! Question 3
   print *, "Question 3"
   !$omp parallel default(private)
   !rang du thread et nombre maximal de threads
   rank = omp_get_thread_num()
   nthreads = omp_get_num_threads()
   print *, "Hello World from thread ", rank, " out of ", nthreads
   !$omp end parallel

end program hello_world
```

### Question 4

```fortran
program hello_world

   use omp_lib
   implicit none
   logical :: p
   integer :: rank, nthreads, num_procs

   ! Question 4
   ! export OMP_NUM_THREADS=4 avant l'exécution
   ! ou
   print *, "Question 4"
   !$omp parallel default(private) num_threads(5)
   rank = omp_get_thread_num()
   nthreads = omp_get_num_threads()
   print *, "Hello World from thread ", rank, " out of ", nthreads
   !$omp end parallel

end program hello_world
```

## Exercice 2

```bash
# Générer les exécutables
gfortran -fopenmp goldbach_static.f90 -o goldbach_static
gfortran -fopenmp goldbach_dynamic.f90 -o goldbach_dynamic
gfortran -fopenmp goldbach_guided.f90 -o goldbach_guided

# Générer l'image png
./auto_goldbach.sh
```

## Exercice 3

```bash
fortran -fopenmp trapezes.f90 -o trapezes && ./trapezes
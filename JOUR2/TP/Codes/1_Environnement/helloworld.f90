program hello_world

   use omp_lib
   implicit none
   logical :: p 
   integer :: rank, nthreads, num_procs
   
   ! Question 2
   print *, "########## Question 2 ##########"
   num_procs = omp_get_num_procs()
   print *, "Number of processors available: ", num_procs

   ! Question 3
   print *, "########## Question 3 ##########"
   !$omp parallel default(private)
   !rang du thread et nombre maximal de threads
   rank = omp_get_thread_num()
   nthreads = omp_get_num_threads()
   print *, "Hello World from thread ", rank, " out of ", nthreads
   !$omp end parallel

   ! Question 4
   ! export OMP_NUM_THREADS=4 avant l'exécution
   ! ou
   print *, "########## Question 4 ##########"
   !$omp parallel default(private) num_threads(5)
   rank = omp_get_thread_num()
   nthreads = omp_get_num_threads() 
   print *, "Hello World from thread ", rank, " out of ", nthreads
   !$omp end parallel

end program hello_world

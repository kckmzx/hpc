program non_reproducibility_demo
   use omp_lib
   implicit none

   integer, parameter :: N = 10**7
   real(8), allocatable :: x(:)
   real(8) :: somme
   integer :: i, run, nthreads

   ! Construction d'un tableau : grandes et petites valeurs mélangées
   allocate(x(N))
   do i = 1, N
      if (mod(i, 2) == 0) then
         x(i) =  1.0d6      ! grandes valeurs
      else
         x(i) = -1.0d6 + 1.0d-9  ! grandes valeurs opposées, avec petit biais
      end if
   end do

   write(*,'(A)') "===================================================="
   write(*,'(A)') " Démonstration de non-reproductibilité (OpenMP)"
   write(*,'(A)') "===================================================="
   write(*,'(A,I0)') " Taille du tableau : ", N
   write(*,'(A)')    ""

   ! --- Référence : somme séquentielle ---
   somme = 0.0d0
   do i = 1, N
      somme = somme + x(i)
   end do
   write(*,'(A,ES24.17)') " Somme séquentielle (référence) : ", somme
   write(*,'(A)') ""

   ! --- Plusieurs exécutions parallèles avec un nombre variable de threads ---
   write(*,'(A)') " Sommes parallèles avec OpenMP (REDUCTION) :"
   write(*,'(A)') " ----------------------------------------------------"

   do nthreads = 1, 8
      call omp_set_num_threads(nthreads)
      do run = 1, 3
         somme = 0.0d0
         !$OMP PARALLEL DO REDUCTION(+:somme) SCHEDULE(static)
         do i = 1, N
            somme = somme + x(i)
         end do
         !$OMP END PARALLEL DO
         write(*,'(A,I2,A,I1,A,ES24.17)') &
              "  nthreads = ", nthreads, "  run ", run, "  somme = ", somme
      end do
   end do

   deallocate(x)
end program non_reproducibility_demo

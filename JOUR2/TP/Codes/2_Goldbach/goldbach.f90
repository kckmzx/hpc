program prog_goldbach
   use omp_lib
   implicit none 
   integer, parameter :: N = 200000
   integer :: i, nthreads, unit_out, ios
   integer :: numpair(N/1000) 
   double precision :: t_start, t_end, t_elapsed
   ! TODO : adapter le nom du fichier selon la stratégie de scheduling utilisée
   character(len=*), parameter :: filename = "scalabilite_guided.dat"
   logical :: file_exists
   
   ! Récupération du nombre de threads utilisés
   !$OMP PARALLEL
   !$OMP SINGLE
   nthreads = omp_get_num_threads()
   !$OMP END SINGLE
   !$OMP END PARALLEL
   
   ! Calcul parallèle chronométré
   t_start = omp_get_wtime()
   
   ! ================ A FAIRE ===================
    !$OMP PARALLEL DO SCHEDULE(GUIDED)
   do i = 1000, N, 1000
      numpair(i/1000) = goldbach(i) 
   enddo
    !$OMP END PARALLEL DO
   ! ============================================
   
   
   t_end = omp_get_wtime()
   t_elapsed = t_end - t_start
   
   write(*,'(A,I0)')      "Nombre de threads : ", nthreads
   write(*,'(A,F12.6,A)') "Temps de calcul   : ", t_elapsed, " s"
   
   ! Sauvegarde dans un fichier (mode append)
   ! On écrit l'en-tête seulement si le fichier n'existe pas encore
   inquire(file=filename, exist=file_exists)
   
   open(newunit=unit_out, file=filename, status="unknown", &
       position="append", action="write", iostat=ios)
   if (ios /= 0) then
     write(*,*) "Erreur d'ouverture du fichier ", filename
     stop 1
   end if
   
   if (.not. file_exists) then
     write(unit_out,'(A)') "# nthreads   temps(s)"
   end if
   write(unit_out,'(I8,3X,F12.6)') nthreads, t_elapsed
   close(unit_out)
   
   write(*,'(A,A)') "Résultat ajouté dans : ", filename
   
contains 

function is_prime(n) result(prime)
    integer, intent(in) :: n
    logical :: prime
    integer :: i 
    if (n < 2) then
        prime = .false.
    else if (n == 2) then
        prime = .true.
    else if (mod(n, 2) == 0) then
        prime = .false.
    else
        prime = .true.
        do i = 3, nint(sqrt(real(n))), 2
            if (mod(n, i) == 0) then
                prime = .false.
                exit
            end if
        end do
    end if
end function is_prime

function goldbach(i) result(nb_pair)
    integer, intent(in) :: i
    integer :: nb_pair, j
    nb_pair = 0
    do j = 2, i / 2
        if (is_prime(j) .and. is_prime(i - j)) then
            nb_pair = nb_pair + 1
        end if
    end do
end function goldbach

end program prog_goldbach

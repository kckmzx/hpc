program calculate_pi
  use omp_lib
  implicit none
  integer, parameter :: dp = kind(1.0d0)
  real(dp) :: a, b, h, pi, x, pi_exact, error, local_pi
  integer :: n, i, nthreads, unit_out, ios
  double precision :: t_start, t_end, t_elapsed
  character(len=*), parameter :: filename = "scalabilite_trapeze.dat"
  logical :: file_exists

  ! Récupération du nombre de threads utilisés
  !$omp parallel
  !$omp single
  nthreads = omp_get_num_threads()
  !$omp end single
  !$omp end parallel

  ! Paramètres de l'intégration
  a = 0.0_dp
  b = 1.0_dp
  n = 2000000000
  h = (b - a) / n
  pi = 0.0_dp
  pi_exact = acos(-1.0_dp)

  ! Chronométrage du calcul parallèle
  t_start = omp_get_wtime()

  ! ==========  A FAIRE ==============
  !! On ne veut partager que le pi, les autres variables doivent être privées
  !$omp parallel default(shared) private(i, x, local_pi)
    local_pi = 0.0_dp
    !$omp do schedule(static)
        do i = 1, n-1
            x = a + i * h
            local_pi = local_pi + f(x)
        end do
    !$omp end do

    !$omp atomic 
    pi = pi + local_pi
  !$omp end parallel
  ! =================================

  ! Contributions des bornes
  pi = pi + (f(a) + f(b)) / 2.0_dp
  pi = pi * h

  t_end = omp_get_wtime()
  t_elapsed = t_end - t_start

  error = abs(pi - pi_exact)

  ! Affichage des résultats
  write(*,'(A,F20.15)')  'pi approche       : ', pi
  write(*,'(A,F20.15)')  'pi exact          : ', pi_exact
  write(*,'(A,ES12.4)')  'erreur absolue    : ', error
  write(*,'(A,I0)')      'Nombre de threads : ', nthreads
  write(*,'(A,F12.6,A)') 'Temps de calcul   : ', t_elapsed, ' s'

  ! Sauvegarde dans le fichier (mode append)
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
  function f(x) result(fx)
    implicit none
    real(dp), intent(in) :: x
    real(dp) :: fx
    fx = 4.0_dp / (1.0_dp + x**2)
  end function f
end program calculate_pi

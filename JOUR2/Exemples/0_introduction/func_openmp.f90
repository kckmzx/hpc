program main
    use omp_lib
    implicit none

    integer :: num_threads, max_threads, thread_id, num_threads_used, num_procs

    ! Définir le nombre de threads à utiliser
    num_threads = 4
    call omp_set_num_threads(num_threads)

    ! Obtenir le nombre maximum de threads
    max_threads = omp_get_max_threads()
    print *, "Le nombre maximum de threads OpenMP est :", max_threads

    num_procs = omp_get_num_procs()
    print *, "Le nombre maximum de coeurs physique/logique est : ", num_procs 
    
    !$omp parallel default(private)
        thread_id = omp_get_thread_num()
        num_threads_used = omp_get_num_threads()
        print *, "Thread", thread_id, "sur", num_threads_used, "threads"
    !$omp end parallel

end program main

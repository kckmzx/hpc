program statut

   use omp_lib
   implicit none
   integer :: a = 91000  
   
   !$omp parallel
      a = a + 1  
   !$omp end parallel
    
   print *, "Valeur de a : ", a

end program statut

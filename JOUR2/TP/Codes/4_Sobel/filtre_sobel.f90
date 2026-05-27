subroutine filtre_sobel(coefGx,coefGy,nrow,ncol,image)

   integer, dimension(3,3), intent(in) :: coefGx
   integer, dimension(3,3), intent(in) :: coefGy
   integer, intent(in) :: nrow
   integer, intent(in) :: ncol
   integer, dimension(nrow+2,ncol+2), intent(inout) :: image
   
   
   integer :: i, j 
   integer, dimension(nrow, ncol) :: Gx, Gy 
   
   do i=1,nrow 
      do j=1,ncol  
          Gx(i,j) = coefGx(1,1)*image(i,j) + coefGx(2,1)*image(i+1,j) + coefGx(3,1)*image(i+2,j) + &
                    coefGx(1,3)*image(i,j+2) + coefGx(2,3)*image(i+1,j+2) + coefGx(3,3)*image(i+2,j+2) 
          Gy(i,j) = coefGy(1,1)*image(i,j) + coefGy(1,2)*image(i,j+1) + coefGy(1,3)*image(i,j+2) + &
                    coefGy(3,1)*image(i+2,j) + coefGy(3,2)*image(i+2,j+1) + coefGy(3,3)*image(i+2,j+2)                
      enddo
   enddo 
   
   image(2:nrow+1,2:ncol+1) = abs(Gx(:,:)) + abs(Gy(:,:))

end subroutine 

# Compilateur c++ avec mpi
FORT = gfortran

# Flags
FORTFLAGS = -fopenmp 

SRC = ex_omp.f90 ex_f90.f90 ex_f77.f90 helloworld.f90 condition.f90 contains.f90 func_openmp.f90

PROGS = ex_omp ex_f90 ex_f77 helloworld condition contains func_openmp

all: $(PROGS)

.PHONY: clean

ex_omp: ex_omp.f90
	$(FORT) $(FORTFLAGS) $< -o $@
	
ex_f90: ex_f90.f90
	$(FORT) $(FORTFLAGS) $< -o $@
	
ex_f77: ex_f77.f
	$(FORT) $(FORTFLAGS) $< -o $@	

helloworld: helloworld.f90
	$(FORT) $(FORTFLAGS) $< -o $@

condition: condition.f90
	$(FORT) $(FORTFLAGS) $< -o $@

contains: contains.f90
	$(FORT) $(FORTFLAGS) $< -o $@

func_openmp: func_openmp.f90
	$(FORT) $(FORTFLAGS) $< -o $@

clean:
	rm -f $(PROGS)
	

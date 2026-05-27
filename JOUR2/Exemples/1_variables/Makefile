# Compilateur c++ avec mpi
FORT = gfortran

# Flags
FORTFLAGS = -fopenmp 

SRC = statut.f90 private.f90 private2.f90 threadprivate.f90 firstprivate.f90 default.f90 

PROGS = statut private private2 threadprivate firstprivate default

all: $(PROGS)

.PHONY: clean

statut: statut.f90
	$(FORT) $(FORTFLAGS) $< -o $@

private: private.f90
	$(FORT) $(FORTFLAGS) $< -o $@
	
private2: private2.f90
	$(FORT) $(FORTFLAGS) $< -o $@	
	
default: default.f90
	$(FORT) $(FORTFLAGS) $< -o $@
	
threadprivate: threadprivate.f90
	$(FORT) $(FORTFLAGS) $< -o $@	

firstprivate: firstprivate.f90
	$(FORT) $(FORTFLAGS) $< -o $@		

clean:
	rm -f $(PROGS)
	

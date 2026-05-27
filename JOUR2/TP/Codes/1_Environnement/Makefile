# Compilateur c++ avec mpi
FORT = gfortran

# Flags
FORTFLAGS = -fopenmp 

SRC = helloworld.f90 

PROGS = helloworld

all: $(PROGS)

.PHONY: clean

helloworld: helloworld.f90
	$(FORT) $(FORTFLAGS) $< -o $@

clean:
	rm -f $(PROGS)
	

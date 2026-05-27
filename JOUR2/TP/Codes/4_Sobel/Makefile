# Makefile pour compiler le programme sobel avec les subroutines dans pgma_io

# Nom du programme à générer
PROGRAM = sobel

# Fichiers sources
SRCS = $(PROGRAM).f90 pgma_io.f90 filtre_sobel.f90

# Drapeaux de compilation
FCFLAGS = -O3 -g

# Règle pour compiler le programme
all: $(PROGRAM)

# Règle pour compiler les fichiers sources
$(PROGRAM): $(SRCS)
	gfortran $(FCFLAGS) -o $(PROGRAM) $(SRCS)

# Règle pour nettoyer les fichiers générés
clean:
	rm -f $(PROGRAM) *.o *.mod

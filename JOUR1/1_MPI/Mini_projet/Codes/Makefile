# Compiler C avec MPI
MPICC = mpicc

# Flags de compilation
CFLAGS = -Wall -Wextra -O2

SEQ_PROG = laplace_seq
MPI_PROG = laplace_mpi
PYTHON = $(shell if [ -x ../../../../.venv/bin/python ]; then echo ../../../../.venv/bin/python; else echo python3; fi)
PLOT = temperature.png

all: $(SEQ_PROG) $(MPI_PROG)

$(SEQ_PROG): laplace_seq.c
	gcc laplace_seq.c -o laplace_seq -lm

$(MPI_PROG): laplace_mpi.c
	mpicc laplace_mpi.c -o laplace_mpi -lm

.PHONY: all run plot clean

run_seq: $(SEQ_PROG)
	./$(SEQ_PROG)

# Exécute le programme MPI avec n processus (défaut 4)
n ?= 4
run_mpi: $(MPI_PROG)
	mpirun -np $n ./$(MPI_PROG)

visualize: $(MPI_PROG)
	$(PYTHON) laplace.py

plot: $(SEQ_PROG)
	$(PYTHON) visualize_laplace.py out/temperature_seq.txt --output out/$(PLOT)

clean:
	rm -f $(SEQ_PROG) $(MPI_PROG) out/temperature_*.txt out/$(PLOT)
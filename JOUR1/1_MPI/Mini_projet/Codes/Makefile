# Compiler C avec MPI
MPICC = mpicc

# Flags de compilation
CFLAGS = -Wall -Wextra -O2

PROG = laplace_seq
PYTHON = $(shell if [ -x ../../../../.venv/bin/python ]; then echo ../../../../.venv/bin/python; else echo python3; fi)
PLOT = temperature.png

all: $(PROG)

$(PROG): laplace_seq.c
	$(MPICC) $(CFLAGS) $< -o $@ -lm

.PHONY: all run plot clean

run: $(PROG)
	./$(PROG)

plot: $(PROG)
	$(PYTHON) visualize_laplace.py temperature.txt --output $(PLOT)

clean:
	rm -f $(PROG) temperature.txt $(PLOT)
# Compilateur c++ avec mpi
CXX = mpic++

SRC = type_indexed2.cpp

PROGS = type_indexed2

all: $(PROGS)

.PHONY: clean

type_indexed2: type_indexed2.cpp
	$(CXX) $< -o $@
	
clean:
	rm -f $(PROGS)
	

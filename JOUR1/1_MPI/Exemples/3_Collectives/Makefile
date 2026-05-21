# Compilateur c++ avec mpi
CXX = mpic++

SRC = bcast.cpp scatter.cpp gather.cpp scatterv.cpp gatherv.cpp allgather.cpp alltoall.cpp reduction.cpp reduc_perso.cpp allreduction.cpp scan.cpp

PROGS = bcast scatter gather scatterv gatherv allgather alltoall reduction reduc_perso allreduction scan

all: $(PROGS)

.PHONY: clean

bcast: bcast.cpp
	$(CXX) $< -o $@
	
scatter: scatter.cpp 
	$(CXX) $< -o $@
	
gather: gather.cpp 
	$(CXX) $< -o $@

scatterv: scatterv.cpp 
	$(CXX) $< -o $@

gatherv: gatherv.cpp 
	$(CXX) $< -o $@
	
allgather: allgather.cpp 
	$(CXX) $< -o $@

alltoall: alltoall.cpp 
	$(CXX) $< -o $@	
	
reduction: reduction.cpp 
	$(CXX) $< -o $@	
	
allreduction: allreduction.cpp
	$(CXX) $< -o $@	
	
reduc_perso: reduc_perso.cpp 
	$(CXX) $< -o $@	
	
scan: scan.cpp 
	$(CXX) $< -o $@			

clean:
	rm -f $(PROGS)
	

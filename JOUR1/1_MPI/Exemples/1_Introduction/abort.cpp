#include <mpi.h>
#include <iostream>

int main(int argc, char** argv) {
    int rank, size;
    int error_code = 0; 

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        std::cerr << "Erreur détectée dans le processus " << rank << std::endl;
        error_code = 1; // Définir un code d'erreur
    }

    // Si une erreur est détectée, appeler MPI_Abort pour terminer tous les processus
    if (error_code != 0) {
        MPI_Abort(MPI_COMM_WORLD, error_code);
    }

    MPI_Finalize();

    return 0;
}


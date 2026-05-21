#include <iostream>
#include <vector>
#include <mpi.h>

int main(int argc, char** argv) {
    // Initialisation de MPI
    MPI_Init(&argc, &argv);

    // Nombre de processus MPI
    int nprocs;
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    // Rang du processus MPI actuel
    int rank;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    // Données à traiter sur chaque processus MPI
    int sendcount = 10;
    std::vector<int> senddata(sendcount);
    for (int i = 0; i < sendcount; i++) {
        senddata[i] = i*2 ; 
    }

    // Création du type dérivé pour sélectionner les éléments pairs
    int blocklengths[5] = {1, 1, 1, 1, 1};
    int displacements[5] = {0, 2, 4, 6, 8};
    MPI_Datatype even_type;
    MPI_Type_indexed(5, blocklengths, displacements, MPI_INT, &even_type);
    MPI_Type_commit(&even_type);

    // Création du tampon de réception pour les éléments pairs
    std::vector<int> recvdata(5);

    // Envoi des éléments pairs du vecteur du processus de rang 0 au processus de rang 1
    if (rank == 0) {
        MPI_Send(senddata.data(), 1, even_type, 1, 0, MPI_COMM_WORLD);
    } else if (rank == 1) {
        MPI_Recv(recvdata.data(), 5, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    // Affichage des éléments pairs du vecteur sur le processus de rang 1
    if (rank == 1) {
        std::cout << "Éléments pairs du vecteur : ";
        for (int i = 0; i < 5; i++) {
            std::cout << recvdata[i] << " ";
        }
        std::cout << std::endl;
    }

    // Libération du type dérivé
    MPI_Type_free(&even_type);

    // Finalisation de MPI
    MPI_Finalize();

    return 0;
}


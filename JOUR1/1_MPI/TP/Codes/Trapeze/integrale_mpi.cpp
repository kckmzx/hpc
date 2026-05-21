#include <iostream>
#include <cmath>
#include <mpi.h>

// Fonction à intégrer
double f(double x) {
    return 4.0 / (1.0 + x * x);
}

// Méthode des trapèzes pour calculer l'intégrale sur un sous-intervalle
double trapezoidalMethod(double a, double b, int n) {
    double h = (b - a) / n; // Largeur des trapèzes
    double integral = 0.5 * (f(a) + f(b)); // Initialisation avec les extrémités

    for (int i = 1; i < n; ++i) {
        double x = a + i * h;
        integral += f(x);
    }

    integral *= h; // Multiplication par la largeur des trapèzes
    return integral;
}

int main(int argc, char** argv) {
    
    // TO DO 1 : Initialisation de MPI 

    int rank, size;
    
    // TO DO 2 : Connaitre le rang et le nombre de processus 

    double a = 0.0; // Borne inférieure
    double b = 1.0; // Borne supérieure
    int n = 1000000000;   // Nombre total de trapèzes

    // Diviser l'intervalle en sous-intervalles pour chaque processus
    int local_n = n / size;
    double local_a = a + rank * (b - a) / size;
    double local_b = a + (rank + 1) * (b - a) / size;

    // Mesurer le temps de calcul
    double start_time = MPI_Wtime();

    // Calculer l'intégrale locale
    double local_integral = trapezoidalMethod(local_a, local_b, local_n);

    // Le processus maître (rang 0) additionne les résultats
    if (rank == 0) {
        double global_integral = local_integral;
        for (int source = 1; source < size; ++source) {
            double temp;
            // TO DO 3.2 : définir un MPI_Recv

            global_integral += temp;
        }

        double end_time = MPI_Wtime();
        double computation_time = end_time - start_time;

        double exactValue = M_PI ;
        double absoluteError = std::abs(global_integral - exactValue);
        double relativeError = absoluteError / exactValue;

        std::cout << "L'intégrale de 0 à 1 de 1/(1+x^2) est approximativement : " << global_integral << std::endl;
        std::cout << "La valeur exacte est : " << exactValue << std::endl;
        std::cout << "Erreur absolue : " << absoluteError << std::endl;
        std::cout << "Erreur relative : " << relativeError << std::endl;
        std::cout << "Temps de calcul : " << computation_time << " secondes" << std::endl;
    } else {
        // Les autres processus envoient leur résultat au processus maître
        // TO DO 3.1 : définir un MPI_Send 

    }

    // TO DO 4 : finaliser MPI 
    MPI_Finalize();
    return 0;
}



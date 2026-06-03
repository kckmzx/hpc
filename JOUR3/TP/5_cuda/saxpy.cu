#include <iostream>
#include <cuda_runtime.h>

// A FAIRE : Définir le kernel SAXPY
//__COMPLETER__ void saxpy(int n, float a, float *x, float *y)


int main(void)
{
    int N = 1 << 20; // Taille du problème : 1 million d'éléments

    float *x, *y, *d_x, *d_y;
    float a = 2.0f;

    // Allouer de la mémoire sur l'hôte
    x = new float[N];
    y = new float[N];

    // Initialiser les vecteurs x et y
    for (int i = 0; i < N; i++) {
        x[i] = static_cast<float>(i);
        y[i] = static_cast<float>(i * 2);
    }

    // A FAIRE : Allouer de la mémoire sur le GPU (d_x et d_y) 


    // A FAIRE : Copier les données du CPU vers le GPU 
    
    int blockSize = 256;
    int numBlocks = (N + blockSize - 1) / blockSize;
    // A FAIRE : Lancer le kernel saxpy sur le GPU
    
    // A FAIRE : Copier les résultats du GPU vers le CPU


    // Vérifier les résultats
    for (int i = 0; i < 10; i++) {
        std::cout << "y[" << i << "] = " << y[i] << std::endl;
    }

    // Libérer la mémoire
    delete[] x;
    delete[] y;
    cudaFree(d_x);
    cudaFree(d_y);

    return 0;
}


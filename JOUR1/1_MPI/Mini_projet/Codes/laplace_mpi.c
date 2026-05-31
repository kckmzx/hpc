#include <math.h>
#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define WIDTH_WITH_BORDERS (WIDTH + 2)
#define HEIGHT_WITH_BORDERS (HEIGHT + 2)
#define INITIAL_TEMPERATURE 0.0
#define INITIAL_TEMPERATURE_BORDER 100.0
#define TOLERANCE 1e-6

void initialize(double **Temperature);
void compute(double **Temperature, double **Temperature_previous,
             int *iteration, double *worst_dt);
void save_matrix(double **Temperature_previous);

int main() {

  int i, j;
  double **Temperature, **Temperature_previous;
  double worst_dt;
  int iteration = 1;
  clock_t start_time, end_time;
  double execution_time;

  // Question 7 : Initialisation MPI
  int rank, nb_proc;
  MPI_Init(NULL, NULL);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);    // Mon numéro de processus
  MPI_Comm_size(MPI_COMM_WORLD, &nb_proc); // Nombre total de processus

  // Question 9 : Topologie cartésienne 1D (découpage suivant Y)
  MPI_Comm comm_cart;
  int dims[1]    = {nb_proc}; // 1 dimension, nb_proc processus dedans
  int periods[1] = {0};       // pas périodique (pas de wrap-around)
  int coords[1];

  MPI_Cart_create(MPI_COMM_WORLD, 1, dims, periods, 1, &comm_cart);
  MPI_Cart_coords(comm_cart, rank, 1, coords); // coords[0] = ma position dans la grille

  // Question 1 : Allocation de mémoire pour les matrices Temperature et

  Temperature = (double **)malloc((HEIGHT_WITH_BORDERS) * sizeof(double *));
  Temperature_previous =
      (double **)malloc((HEIGHT_WITH_BORDERS) * sizeof(double *));
  for (i = 0; i < HEIGHT_WITH_BORDERS; i++) {
    Temperature[i] = (double *)malloc((WIDTH_WITH_BORDERS) * sizeof(double));
    Temperature_previous[i] =
        (double *)malloc((WIDTH_WITH_BORDERS) * sizeof(double));
  }

  start_time = clock();

  initialize(Temperature_previous);

  compute(Temperature, Temperature_previous, &iteration, &worst_dt);

  end_time = clock();
  execution_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;

  save_matrix(Temperature_previous);

  printf("\nMax error at iteration %d was %f\n", iteration - 1, worst_dt);
  // printf("Total time was %f seconds.\n",
  // elapsed_time.tv_sec+elapsed_time.tv_usec);
  printf("\nTemps d'execution : %.6f secondes\n", execution_time);

  // Question 1 : et ne pas oublier de désallouer les matrices !
  for (i = 0; i < HEIGHT_WITH_BORDERS; i++) {
    free(Temperature[i]);
    free(Temperature_previous[i]);
  }
  free(Temperature);
  free(Temperature_previous);

  // Question 7 : Finalisation MPI
  MPI_Finalize();

  return 0;
}

void initialize(double **Temperature_previous) {

  int i, j;
  // Question 2 : Initialisation des conditions aux bords et de la condition

  // Pour les bords, on initialise à INITIAL_TEMPERATURE_BORDER, et pour les
  // points intérieurs à INITIAL_TEMPERATURE
  for (i = 0; i < HEIGHT_WITH_BORDERS; i++) {
    for (j = 0; j < WIDTH_WITH_BORDERS; j++) {
      if (i == 0 || i == HEIGHT_WITH_BORDERS - 1 || j == 0 ||
          j == WIDTH_WITH_BORDERS - 1) {
        Temperature_previous[i][j] = INITIAL_TEMPERATURE_BORDER;
      } else {
        Temperature_previous[i][j] = INITIAL_TEMPERATURE;
      }
    }
  }
}

void compute(double **Temperature, double **Temperature_previous,
             int *iteration, double *worst_dt) {

  double dt;
  int i, j;

  *worst_dt = TOLERANCE + 1.0;

  while (*worst_dt > TOLERANCE && *iteration < 1000) {

    // Question 3 : Calcul de la nouvelle température à l'aide de la
    // discrétisation du laplacien

    // On applique simplement la formule de la discrétisation du laplacien pour
    // chaque point intérieur
    for (i = 1; i < HEIGHT_WITH_BORDERS - 1; i++) {
      for (j = 1; j < WIDTH_WITH_BORDERS - 1; j++) {
        Temperature[i][j] =
            0.25 *
            (Temperature_previous[i + 1][j] + Temperature_previous[i - 1][j] +
             Temperature_previous[i][j + 1] + Temperature_previous[i][j - 1]);
      }
    }

    // Question 4 : Calcul du critère d'arrêt et mise à jour des températures
    *worst_dt = 0.0;

    // On calcule la différence maximale entre les températures actuelles et
    // précédentes pour déterminer si on a atteint la tolérance
    for (i = 1; i < HEIGHT_WITH_BORDERS - 1; i++) {
      for (j = 1; j < WIDTH_WITH_BORDERS - 1; j++) {
        dt = fabs(Temperature[i][j] - Temperature_previous[i][j]);
        if (dt > *worst_dt) {
          *worst_dt = dt;
        }
      }
    }

    // On met à jour les températures précédentes pour la prochaine itération
    for (i = 1; i < HEIGHT_WITH_BORDERS - 1; i++) {
      for (j = 1; j < WIDTH_WITH_BORDERS - 1; j++) {
        Temperature_previous[i][j] = Temperature[i][j];
      }
    }

    (*iteration)++;
  }
}

void save_matrix(double **Temperature_previous) {

  int i, j;
  FILE *file = fopen("temperature.txt", "w");

  for (i = 0; i < HEIGHT_WITH_BORDERS; i++) {
    for (j = 0; j < WIDTH_WITH_BORDERS; j++) {
      fprintf(file, "%lf ", Temperature_previous[i][j]);
    }
    fprintf(file, "\n");
  }

  fclose(file);
}

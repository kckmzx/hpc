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

// Question 11 : Calcule le nombre de lignes intérieures pour ce processus
int local_dim(int rank, int nb_proc) {
  int base  = HEIGHT / nb_proc; // lignes de base pour chaque processus
  int reste = HEIGHT % nb_proc; // lignes restantes à distribuer
  // Les 'reste' premiers processus reçoivent une ligne de plus
  return (rank < reste) ? base + 1 : base;
}

void initialize(double **Temperature_previous, int local_height, int rank, int nb_proc);
void comm_mpi(double **Temperature_previous, int local_height,
              int voisin_nord, int voisin_sud,
              MPI_Datatype ligne_type, MPI_Comm comm_cart);
void compute(double **Temperature, double **Temperature_previous,
             int *iteration, double *worst_dt, int local_height,
             int voisin_nord, int voisin_sud,
             MPI_Datatype ligne_type, MPI_Comm comm_cart);
void save_matrix(double **Temperature_previous, int local_height, int rank, int nb_proc);

int main() {

  int i, j;
  double **Temperature, **Temperature_previous;
  double worst_dt;
  int iteration = 1;

  // Question 7 : Initialisation MPI
  int rank, nb_proc;
  MPI_Init(NULL, NULL);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);    // Mon numéro de processus
  MPI_Comm_size(MPI_COMM_WORLD, &nb_proc); // Nombre total de processus

  // Question 9 : Topologie cartésienne 1D (découpage suivant Y)
  MPI_Comm comm_cart;
  int dims[1]    = {nb_proc};
  int periods[1] = {0};       // pas périodique
  int coords[1];

  MPI_Cart_create(MPI_COMM_WORLD, 1, dims, periods, 1, &comm_cart);
  MPI_Cart_coords(comm_cart, rank, 1, coords);

  // Question 10 : Définition des voisins nord et sud
  int voisin_nord, voisin_sud;
  MPI_Cart_shift(comm_cart, 0, 1, &voisin_nord, &voisin_sud);

  // Question 12 : Type dérivé représentant une ligne de la matrice
  MPI_Datatype ligne_type;
  MPI_Type_contiguous(WIDTH_WITH_BORDERS, MPI_DOUBLE, &ligne_type);
  MPI_Type_commit(&ligne_type); // obligatoire avant toute utilisation

  // Question 11 : Taille locale de la matrice
  // local_height = nombre de lignes intérieures de ce processus
  // + 2 lignes fantômes (nord et sud) → local_height + 2 lignes au total
  int local_height = local_dim(rank, nb_proc);
  int local_height_with_ghosts = local_height + 2;

  // Allocation des matrices locales (lignes fantômes incluses)
  Temperature = (double **)malloc(local_height_with_ghosts * sizeof(double *));
  Temperature_previous = (double **)malloc(local_height_with_ghosts * sizeof(double *));
  for (i = 0; i < local_height_with_ghosts; i++) {
    Temperature[i] = (double *)malloc(WIDTH_WITH_BORDERS * sizeof(double));
    Temperature_previous[i] = (double *)malloc(WIDTH_WITH_BORDERS * sizeof(double));
  }

  double start_time = MPI_Wtime(); // MPI_Wtime est plus adapté que clock() en parallèle

  initialize(Temperature_previous, local_height, rank, nb_proc);

  compute(Temperature, Temperature_previous, &iteration, &worst_dt, local_height,
           voisin_nord, voisin_sud, ligne_type, comm_cart);

  double end_time = MPI_Wtime();

  save_matrix(Temperature_previous, local_height, rank, nb_proc);

  if (rank == 0) {
    printf("\nMax error at iteration %d was %f\n", iteration - 1, worst_dt);
    printf("\nTemps d'execution : %.6f secondes\n", end_time - start_time);
  }

  // Désallocation
  for (i = 0; i < local_height_with_ghosts; i++) {
    free(Temperature[i]);
    free(Temperature_previous[i]);
  }
  free(Temperature);
  free(Temperature_previous);

  // Question 12 : Libération du type dérivé
  MPI_Type_free(&ligne_type);

  // Question 7 : Finalisation MPI
  MPI_Finalize();

  return 0;
}

void initialize(double **Temperature_previous, int local_height, int rank, int nb_proc) {

  int i, j;
  int local_height_with_ghosts = local_height + 2;

  // Calcule le décalage global de ce processus (quelle ligne globale correspond
  // à ma première ligne locale ?)
  int offset = 0;
  for (i = 0; i < rank; i++) {
    offset += local_dim(i, nb_proc);
  }

  for (i = 0; i < local_height_with_ghosts; i++) {
    int global_i = offset + i; // indice global correspondant à la ligne locale i
    for (j = 0; j < WIDTH_WITH_BORDERS; j++) {
      // Bord gauche, bord droit
      if (j == 0 || j == WIDTH_WITH_BORDERS - 1) {
        Temperature_previous[i][j] = INITIAL_TEMPERATURE_BORDER;
      }
      // Bord nord global (première ligne de toute la plaque)
      else if (global_i == 0) {
        Temperature_previous[i][j] = INITIAL_TEMPERATURE_BORDER;
      }
      // Bord sud global (dernière ligne de toute la plaque)
      else if (global_i == HEIGHT_WITH_BORDERS - 1) {
        Temperature_previous[i][j] = INITIAL_TEMPERATURE_BORDER;
      }
      // Points intérieurs
      else {
        Temperature_previous[i][j] = INITIAL_TEMPERATURE;
      }
    }
  }
}

void comm_mpi(double **Temperature_previous, int local_height,
              int voisin_nord, int voisin_sud,
              MPI_Datatype ligne_type, MPI_Comm comm_cart) {

  MPI_Status status;
  int local_height_with_ghosts = local_height + 2;

  // Échange avec le voisin NORD :
  // → j'envoie ma première ligne réelle (indice 1)
  // ← je reçois dans mon fantôme nord (indice 0)
  MPI_Sendrecv(Temperature_previous[1],                    // ce que j'envoie
               1, ligne_type, voisin_nord, 0,              // vers le nord
               Temperature_previous[0],                    // où je reçois
               1, ligne_type, voisin_nord, 0,              // depuis le nord
               comm_cart, &status);

  // Échange avec le voisin SUD :
  // → j'envoie ma dernière ligne réelle (indice local_height)
  // ← je reçois dans mon fantôme sud (indice local_height+1)
  MPI_Sendrecv(Temperature_previous[local_height],         // ce que j'envoie
               1, ligne_type, voisin_sud, 0,               // vers le sud
               Temperature_previous[local_height_with_ghosts - 1], // où je reçois
               1, ligne_type, voisin_sud, 0,               // depuis le sud
               comm_cart, &status);
}

void compute(double **Temperature, double **Temperature_previous,
             int *iteration, double *worst_dt, int local_height,
             int voisin_nord, int voisin_sud,
             MPI_Datatype ligne_type, MPI_Comm comm_cart) {

  double dt;
  int i, j;
  int local_height_with_ghosts = local_height + 2;

  *worst_dt = TOLERANCE + 1.0;

  while (*worst_dt > TOLERANCE && *iteration < 1000) {

    // Question 13 : échange des lignes fantômes avant le calcul
    comm_mpi(Temperature_previous, local_height,
             voisin_nord, voisin_sud, ligne_type, comm_cart);

    for (i = 1; i < local_height_with_ghosts - 1; i++) {
      for (j = 1; j < WIDTH_WITH_BORDERS - 1; j++) {
        Temperature[i][j] =
            0.25 *
            (Temperature_previous[i + 1][j] + Temperature_previous[i - 1][j] +
             Temperature_previous[i][j + 1] + Temperature_previous[i][j - 1]);
      }
    }

    // Calcul du worst_dt LOCAL (sur la bande de ce processus)
    double worst_dt_local = 0.0;
    for (i = 1; i < local_height_with_ghosts - 1; i++) {
      for (j = 1; j < WIDTH_WITH_BORDERS - 1; j++) {
        dt = fabs(Temperature[i][j] - Temperature_previous[i][j]);
        if (dt > worst_dt_local) worst_dt_local = dt;
      }
    }

    // Question 14 : réduction globale → tous les processus obtiennent le max
    MPI_Allreduce(&worst_dt_local, worst_dt, 1, MPI_DOUBLE, MPI_MAX, comm_cart);

    for (i = 1; i < local_height_with_ghosts - 1; i++) {
      for (j = 1; j < WIDTH_WITH_BORDERS - 1; j++) {
        Temperature_previous[i][j] = Temperature[i][j];
      }
    }

    (*iteration)++;
  }
}

void save_matrix(double **Temperature_previous, int local_height, int rank, int nb_proc) {
    int i;
    MPI_File fh;
    MPI_Status status;

    // 1. Calculer le nombre de lignes globales qui précèdent ce processus
    int global_line_offset = 0;
    for (i = 0; i < rank; i++) {
        global_line_offset += local_dim(i, nb_proc);
    }

    // Si on veut inclure le bord global Nord (ligne 0 globale), le processus 0 s'en charge.
    // Pour simplifier l'alignement et correspondre à la taille globale brute (HEIGHT_WITH_BORDERS),
    // chaque processus écrit ses lignes locales réelles.
    // L'indice local commence à 1 (pour sauter le fantôme nord) et va jusqu'à local_height.
    
    // Taille d'une ligne en octets
    MPI_Offset line_size = WIDTH_WITH_BORDERS * sizeof(double);
    
    // Position de départ de ce processus dans le fichier (en octets)
    // On ajoute +1 au décalage de lignes pour laisser la place au bord Nord global (écrit par le Proc 0)
    MPI_Offset my_offset = (global_line_offset + 1) * line_size;
    
    // Cas particulier : Le Processus 0 doit aussi écrire la toute première ligne (le bord Nord global)
    // Et le dernier processus doit écrire la toute dernière ligne (le bord Sud global)
    
    // Ouvrir le fichier de manière collective (tous les processus ouvrent le même fichier)
    // MPI_MODE_CREATE : crée le fichier s'il n'existe pas
    // MPI_MODE_WRONLY : ouverture en écriture seule
    MPI_File_open(MPI_COMM_WORLD, "out/temperature_mpi.bin", 
                  MPI_MODE_CREATE | MPI_MODE_WRONLY, 
                  MPI_INFO_NULL, &fh);

    // Écriture des lignes intérieures réelles du processus
    for (i = 1; i <= local_height; i++) {
        // Calcul de la position précise pour la ligne i
        MPI_Offset current_line_offset = my_offset + (i - 1) * line_size;
        
        // On positionne la vue ou le pointeur de fichier
        MPI_File_seek(fh, current_line_offset, MPI_SEEK_SET);
        
        // Écriture collective / individuelle de la ligne (sans le formatage texte lent)
        MPI_File_write(fh, Temperature_previous[i], WIDTH_WITH_BORDERS, MPI_DOUBLE, &status);
    }

    // Le processus 0 écrit la ligne de bordure Nord globale au tout début (offset 0)
    if (rank == 0) {
        MPI_File_seek(fh, 0, MPI_SEEK_SET);
        MPI_File_write(fh, Temperature_previous[0], WIDTH_WITH_BORDERS, MPI_DOUBLE, &status);
    }

    // Le dernier processus écrit la ligne de bordure Sud globale à la toute fin
    if (rank == nb_proc - 1) {
        int local_height_with_ghosts = local_height + 2;
        MPI_Offset total_lines = HEIGHT_WITH_BORDERS;
        MPI_File_seek(fh, (total_lines - 1) * line_size, MPI_SEEK_SET);
        MPI_File_write(fh, Temperature_previous[local_height_with_ghosts - 1], WIDTH_WITH_BORDERS, MPI_DOUBLE, &status);
    }

    // Fermeture du fichier
    MPI_File_close(&fh);
}

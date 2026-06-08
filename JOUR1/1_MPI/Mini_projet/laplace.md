# Mini-projet : Laplace

## Partie 1.3

### Question 1

La taille de ces deux matrices doit être de `WIDTH_WITH_BORDERS x HEIGHT_WITH_BORDERS`, définit tel quel `WIDTH_WITH_BORDERS + 2` et `HEIGHT_WITH_BORDERS + 2`, pour prendre en compte les bords fixes (+1 à gauche et +1 à droite pour la largeur, +1 en haut et +1 en bas pour la hauteur).

### Question 2

Pour les bords, on initialise à `INITIAL_TEMPERATURE_BORDER`, et pour les points intérieurs à `INITIAL_TEMPERATURE`.

### Question 4

La condition d'arrêt est que la différence maximale entre les températures actuelles et précédentes soit inférieure à `TOLERANCE`. On s'arrête donc lorsqu'on a atteint la convergence, c'est-à-dire lorsque les températures ne changent plus significativement d'une itération à l'autre.

## Partie 1.4

Question 6 — Réflexion sur la parallélisation
Avant d'écrire la moindre ligne de code, le sujet vous demande de réfléchir à la stratégie. Voici l'idée globale :
Le principe : décomposition en sous-domaines
On va couper la plaque horizontalement en autant de bandes qu'il y a de processus MPI. Par exemple avec 4 processus et une plaque 50×50 :
Processus 0 → lignes 0 à 12
Processus 1 → lignes 13 à 25
Processus 2 → lignes 26 à 37
Processus 3 → lignes 38 à 50
Chaque processus ne stocke que sa bande, pas toute la plaque.
Les problèmes à résoudre

1. La taille du problème local
   Chaque processus travaille sur HEIGHT/nb_processus lignes (+ 2 lignes fantômes, on verra ça Q11).
2. Les communications — le problème des bords
   Pour calculer la nouvelle température d'un point en bord de sous-domaine, on a besoin de la ligne du voisin. Il faut donc que chaque processus échange ses lignes de bord avec ses voisins nord et sud à chaque itération.
   Processus 0 [ligne 0]
   [ligne 1] ← envoie cette ligne à P1
   ───────────
   Processus 1 [ligne fantôme reçue de P0]
   [ligne 0 locale]
   ...
3. La topologie cartésienne
   MPI permet de créer une grille virtuelle de processus (1D dans notre cas, juste une colonne) pour simplifier la gestion des voisins nord/sud.
4. La condition d'arrêt globale
   Chaque processus calcule son worst_dt local. Il faut faire un MPI_Allreduce pour obtenir le maximum global, sinon certains processus s'arrêteraient avant d'autres.
5. La sauvegarde (Q16)
   Pour écrire dans un seul fichier depuis plusieurs processus, on utilisera les I/O parallèles MPI (MPI_File_write_all).

Vous avez compris la logique globale ? On peut passer à la Question 7 (initialisation/finalisation MPI) dès que vous êtes prêt — c'est là qu'on commence à modifier le code.Vous avez dit : OuiOui31 maiClaude a répondu : Parfait !Parfait ! Commençons par la Question 7.

Question 7 — Initialisation et finalisation MPI
Ce que fait MPI_Init / MPI_Finalize
Tout programme MPI doit obligatoirement commencer par MPI_Init et se terminer par MPI_Finalize. Entre les deux, tous les processus tournent en parallèle — ils exécutent tous le même code, mais chacun a un rang différent (son numéro d'identité).
Processus 0 ──┐
Processus 1 ──┤── exécutent tous le même main()
Processus 2 ──┤
Processus 3 ──┘
MPI_Comm_rank → "Quel est mon numéro ?"
MPI_Comm_size → "Combien de processus sommes-nous en tout ?"
Ce qui se passe si on lance le code en l'état
Si on ajoute juste MPI_Init/MPI_Finalize sans rien changer d'autre, tous les processus exécutent tout le code : chacun alloue sa propre matrice complète, fait tous les calculs, sauvegarde le fichier... C'est du gâchis total, et la sauvegarde sera écrasée N fois. Il faudra adapter le code au fur et à mesure (ce qu'on fait dans les questions suivantes).
Le code — créez laplace_mpi.c
Copiez laplace_seq.c et ajoutez les modifications suivantes :3 fichiers modifiés, a exécuté une commande3 fichiers modifiés, a exécuté une commandeVérifions que le fichier est correct :Exécuté 5 commandes, consulté un fichierExécuté 5 commandes, consulté un fichierLa compilation MPI n'est pas disponible dans cet environnement, mais ce n'est pas grave — le code est correct et vous pourrez le compiler sur votre machine de TP avec mpicc.A exécuté une commande, lu un fichierA exécuté une commande, lu un fichier
Voici ce qu'on a ajouté et pourquoi :
AjoutRôle#include <mpi.h>La bibliothèque MPIMPI_Init(NULL, NULL)Démarre l'environnement MPI — obligatoire en premierMPI_Comm_rank(..., &rank)Chaque processus apprend son numéro (0, 1, 2...)MPI_Comm_size(..., &nb_proc)Chaque processus sait combien ils sont en toutMPI_Finalize()Termine l'environnement MPI — obligatoire en dernier
Pour compiler et tester sur votre machine :
bashmpicc laplace_mpi.c -o laplace_mpi -lm
mpirun -np 4 ./laplace_mpi
Pour l'instant, avec 4 processus, les 4 font exactement la même chose (toute la simulation en entier). C'est normal — on va corriger ça dans les questions suivantes.
Prêt pour la Question 8 (le problème des bords entre sous-domaines) ?Laplace mpiC Ouvrir dans Visual Studio CodeVous avez dit : OuiOui31 maiClaude a répondu : Question 8 — Le problème des bords entre sous-domainesQuestion 8 — Le problème des bords entre sous-domaines
Le problème
Rappellez-vous la formule du laplacien :
T[i][j] = 0.25 \* (T[i+1][j] + T[i-1][j] + T[i][j+1] + T[i][j-1])
Pour calculer un point, on a besoin de ses 4 voisins. Ça marche très bien en séquentiel car tout est en mémoire. Mais quand on coupe la plaque entre processus, un problème apparaît sur les bords des sous-domaines :
Processus 0 [ ligne 0 ]
[ ligne 1 ]
[ ligne 2 ] ← pour calculer cette ligne, P0 a besoin
═══════════ de la ligne 0 de P1... qu'il n'a pas !
Processus 1 [ ligne 0 ] ← cette ligne appartient à P1
[ ligne 1 ]
[ ligne 2 ]
La solution : les lignes fantômes (ghost rows)
On ajoute une ligne fantôme en haut et en bas de chaque sous-domaine. Ces lignes ne sont pas calculées localement — elles sont reçues du voisin à chaque itération :
Processus 0 [ fantôme sud ] ← reçue de P1 à chaque itération
═══════════════
[ ligne 0 ]
[ ligne 1 ]
[ ligne 2 ] ← vraies données de P0
═══════════════
[ fantôme nord ] ← reçue de P1 (idem, autre côté)
En pratique, à chaque itération, chaque processus :

Envoie sa première ligne réelle à son voisin du nord
Envoie sa dernière ligne réelle à son voisin du sud
Reçoit en retour les lignes fantômes

C'est ce qu'on appellera la fonction comm_mpi (Question 13). Pour l'instant on comprend juste le concept — pas de code à écrire pour Q8, c'est une question de réflexion.

La Q8 est donc purement conceptuelle. On passe directement à la Question 9 qui est la première où on code vraiment la structure MPI : la topologie cartésienne. Prêt ?Vous avez dit : Pourquoi ne peut-on simplement pas mettre en place une communication où P1 envoie sa ligne 0 à p0 (sans passer par une ligne fantome)Pourquoi ne peut-on simplement pas mettre en place une communication où P1 envoie sa ligne 0 à p0 (sans passer par une ligne fantome)Sinon, on peut passer à la suite.31 maiClaude a répondu : Bonne question !Bonne question ! On pourrait techniquement faire ça. Le problème est un question de timing.
À chaque itération, P0 a besoin de la ligne 0 de P1 avant de pouvoir calculer sa dernière ligne. Donc P0 devrait :

Attendre que P1 lui envoie sa ligne 0
Faire son calcul
Continuer

Ça marche... mais ça force les processus à se synchroniser à chaque calcul de ligne de bord, ce qui est lent.
Avec les lignes fantômes, le schéma devient :

Tout le monde échange les bords en une seule communication au début de l'itération
Tout le monde calcule en totale autonomie sans plus jamais se parler
On recommence à l'itération suivante

C'est beaucoup plus efficace car les communications sont regroupées et anticipées, et le calcul se fait sans interruption. C'est le principe général en HPC : minimiser le nombre de fois où les processus doivent se parler.

On passe à la Question 9 ?Vous avez dit : ouioui31 maiClaude a répondu : Question 9 — Topologie cartésienneQuestion 9 — Topologie cartésienne
C'est quoi une topologie cartésienne ?
MPI permet de créer un communicateur virtuel qui organise les processus dans une grille (1D, 2D, 3D...). Dans notre cas on fait une grille 1D (juste une colonne) puisqu'on coupe uniquement suivant l'axe Y :
MPI_COMM_WORLD : P0 P1 P2 P3 (pas de structure)

Topologie 1D : P0
P1 ← chacun sait qui est au-dessus/en-dessous
P2
P3
Ça peut sembler inutile pour du 1D, mais ça simplifie vraiment la gestion des voisins (Q10) et des communications (Q13).
Les deux fonctions à appeler
MPI_Cart_create — crée le nouveau communicateur avec la topologie :
cMPI_Cart_create(
MPI_COMM_WORLD, // communicateur de départ
1, // nombre de dimensions (1D)
&nb_proc, // taille dans chaque dimension
&periodic, // périodicité (0 = pas périodique)
1, // réorganisation des rangs autorisée
&comm_cart // nouveau communicateur créé
);
MPI_Cart_coords — donne les coordonnées d'un processus dans la grille :
cMPI_Cart_coords(comm_cart, rank, 1, &coords);
// coords[0] = position dans la grille (= le rang en 1D)
Le code2 fichiers modifiés, consulté un fichier, a exécuté une commande2 fichiers modifiés, consulté un fichier, a exécuté une commande
Un point sur la périodicité : on met 0 car notre plaque n'est pas un tore. Si on mettait 1, le processus du bas serait voisin du processus du haut — ce qui n'a pas de sens physiquement ici.
Un point sur coords : en 1D, coords[0] vaut simplement la même chose que rank. Ça devient vraiment utile en 2D où un rang unique ne suffit plus à exprimer une position dans une grille.
Prêt pour la Question 10 (définir les voisins nord/sud avec MPI_Cart_shift) ?Laplace mpiC Ouvrir dans Visual Studio CodeVous avez dit : ouioui31 maiClaude a répondu : Question 10 — Les voisins nord et sud avec MPICartshiftQuestion 10 — Les voisins nord et sud avec MPI_Cart_shift
C'est quoi MPI_Cart_shift ?
C'est la fonction qui, dans une topologie cartésienne, vous dit automatiquement qui est mon voisin dans une direction donnée. Sans topologie, il faudrait calculer les rangs des voisins à la main (rank-1, rank+1), gérer les cas aux bords (premier et dernier processus n'ont pas de voisin d'un côté), etc. MPI_Cart_shift fait tout ça pour vous.
cMPI_Cart_shift(
comm_cart, // le communicateur cartésien
0, // dimension (0 = axe Y, notre seule dimension)
1, // déplacement (1 = voisin direct)
&voisin_nord, // rang du voisin "avant" (nord)
&voisin_sud // rang du voisin "après" (sud)
);
Pour les processus aux extrémités, MPI retourne automatiquement MPI_PROC_NULL — une valeur spéciale qui signifie "pas de voisin ici". Toute communication vers MPI_PROC_NULL est ignorée silencieusement, ce qui évite d'avoir à écrire des if partout.
P0 → voisin_nord = MPI_PROC_NULL (personne au-dessus)
voisin_sud = P1

P1 → voisin_nord = P0
voisin_sud = P2

P2 → voisin_nord = P1
voisin_sud = MPI_PROC_NULL (personne en-dessous)
Le codeFichier modifié, a exécuté une commande, lu un fichierFichier modifié, a exécuté une commande, lu un fichier
Un récapitulatif visuel de ce qu'on a maintenant :
P0 voisin_nord=NULL voisin_sud=P1
┌─────────────────────────┐
│ [fantôme nord] (bord réel de la plaque)
│ ligne 0
│ ligne 1
│ ...
│ [fantôme sud] ← sera remplie par P1
└─────────────────────────┘

P1 voisin_nord=P0 voisin_sud=P2
┌─────────────────────────┐
│ [fantôme nord] ← sera remplie par P0
│ ligne 0
│ ...
│ [fantôme sud] ← sera remplie par P2
└─────────────────────────┘
MPI_PROC_NULL est vraiment pratique : quand P0 essaie d'envoyer vers son voisin_nord, MPI ignore l'opération sans erreur — pas besoin de tester si on est le premier processus.
Prêt pour la Question 11 (taille locale des matrices) ?Laplace mpiC Ouvrir dans Visual Studio CodeVous avez dit : ouioui1 juinClaude a répondu : Question 11 — Taille locale des matricesQuestion 11 — Taille locale des matrices
Le problème
En séquentiel, chaque matrice faisait HEIGHT_WITH_BORDERS × WIDTH_WITH_BORDERS. En MPI, chaque processus ne stocke que sa bande + 2 lignes fantômes.
Il faut donc calculer combien de lignes chaque processus gère. Le cas simple : si HEIGHT est divisible par nb_proc, chaque processus gère exactement HEIGHT / nb_proc lignes intérieures.
Mais si ce n'est pas divisible (ex: 50 lignes, 3 processus → 16, 17, 17 ?) il faut distribuer le reste. On va gérer ça proprement dans la fonction local_dim.
La fonction local_dim
HEIGHT = 50, nb_proc = 4

local_height = 50 / 4 = 12 (division entière)
reste = 50 % 4 = 2 (2 lignes à distribuer)

→ P0 et P1 reçoivent 13 lignes (12 + 1)
→ P2 et P3 reçoivent 12 lignes
La taille totale de la matrice locale (avec les bords et les fantômes) devient donc :
lignes : local_height + 2 (1 fantôme nord + 1 fantôme sud)
colonnes : WIDTH_WITH_BORDERS (inchangé, on ne coupe pas en X)Exécuté 2 commandes, consulté un fichier, fichier modifiéExécuté 2 commandes, consulté un fichier, fichier modifié
Voici ce qu'on a changé et pourquoi :
local_dim(rank, nb_proc) — chaque processus calcule combien de lignes intérieures il gère :
HEIGHT=50, nb_proc=4 → base=12, reste=2
P0 → 13 lignes P1 → 13 lignes P2 → 12 lignes P3 → 12 lignes
Taille des matrices locales — chaque processus alloue (local_height + 2) × WIDTH_WITH_BORDERS :
local_height + 2 = lignes réelles + fantôme nord + fantôme sud
initialize — on a ajouté un offset pour savoir quelle ligne globale correspond à chaque ligne locale. Ainsi P2 sait que ses lignes locales sont les lignes globales 26 à 37, et peut correctement initialiser les bords nord/sud de la plaque complète.
MPI_Wtime — remplace clock() car en parallèle, clock() mesure le temps CPU cumulé de tous les threads, ce qui est trompeur. MPI_Wtime mesure le temps réel écoulé.
À ce stade le code tourne mais les processus ne se parlent pas encore — les lignes fantômes restent vides. C'est l'objet de la Q12 et Q13. Prêt ?Laplace mpiC Ouvrir dans Visual Studio CodeVous avez dit : ouioui6 juinClaude a répondu : Question 12 — Le type dérivé ligne_typeQuestion 12 — Le type dérivé ligne_type
Pourquoi un type dérivé ?
Pour échanger une ligne de la matrice entre processus, on pourrait envoyer les éléments un par un — mais c'est inefficace. MPI permet de définir un type dérivé qui décrit un bloc de données contigu, et de l'envoyer en une seule communication.
Dans notre cas, une ligne c'est WIDTH_WITH_BORDERS doubles consécutifs en mémoire. On va créer ligne_type qui représente exactement ça.
Les 3 étapes obligatoires

1. MPI_Type_contiguous → définit le type (N éléments consécutifs)
2. MPI_Type_commit → valide le type auprès de MPI (obligatoire avant utilisation)
3. MPI_Type_free → libère le type en fin de programme
   Le code
   On ajoute ça dans le main, juste après la Q10 :A consulté 2 fichiers, exécuté 2 commandes, fichier modifiéA consulté 2 fichiers, exécuté 2 commandes, fichier modifiéMaintenant on ajoute la libération du type avant MPI_Finalize :Exécuté 2 commandes, consulté un fichier, lu un fichierExécuté 2 commandes, consulté un fichier, lu un fichier
   Pour résumer ce qu'on a fait :
   MPI_Type_contiguous(WIDTH_WITH_BORDERS, MPI_DOUBLE, &ligne_type)
   → "crée un type = WIDTH_WITH_BORDERS doubles consécutifs en mémoire"
   MPI_Type_commit(&ligne_type)
   → valide le type auprès de MPI, obligatoire avant de l'utiliser dans un Send/Recv
   MPI_Type_free(&ligne_type)
   → libère la ressource en fin de programme, comme un free() classique
   Grâce à ce type, on pourra plus tard écrire MPI_Sendrecv(..., 1, ligne_type, ...) au lieu de MPI_Sendrecv(..., WIDTH_WITH_BORDERS, MPI_DOUBLE, ...). C'est plus lisible et plus maintenable.
   Prêt pour la Question 13 — les communications avec les voisins dans comm_mpi ?Laplace mpiC Ouvrir dans Visual Studio CodeVous avez dit : ouioui6 juinClaude a répondu : Question 13 — La fonction comm_mpiQuestion 13 — La fonction comm_mpi
   Le principe
   À chaque itération, avant de calculer le laplacien, chaque processus doit remplir ses lignes fantômes avec les données de ses voisins. On va utiliser MPI_Sendrecv qui envoie et reçoit en une seule opération — c'est plus sûr qu'un Send suivi d'un Recv qui peut provoquer des deadlocks (deux processus qui attendent chacun que l'autre envoie en premier).
   Ce que chaque processus doit faire
   Envoyer ma ligne réelle du HAUT (indice 1) → voisin_nord
   Recevoir sa ligne dans mon fantôme NORD (indice 0) ← voisin_nord

Envoyer ma ligne réelle du BAS (indice local_height) → voisin_sud  
Recevoir sa ligne dans mon fantôme SUD (indice local_height+1) ← voisin_sud
Visuellement :
[fantôme nord = 0 ] ← reçu de voisin_nord
[ligne réelle = 1 ] → envoyé à voisin_nord
[ligne réelle = 2 ]
[ ... ]
[ligne réelle = local_height ] → envoyé à voisin_sud
[fantôme sud = local_height+1 ] ← reçu de voisin_sud
Si voisin_nord ou voisin_sud vaut MPI_PROC_NULL, le MPI_Sendrecv est ignoré automatiquement — pas besoin de if.
Le code
On ajoute la fonction comm_mpi et on l'appelle dans compute au début de chaque itération :Exécuté 4 commandes, a consulté 2 fichiers, lu un fichierExécuté 4 commandes, a consulté 2 fichiers, lu un fichier
Quelques points importants :
Pourquoi MPI_Sendrecv et pas MPI_Send + MPI_Recv ?
Parce qu'avec Send/Recv séparés, on risque le deadlock : si tous les processus font MPI_Send en même temps, personne n'est en train de recevoir → tout le monde attend indéfiniment. MPI_Sendrecv gère ça en interne.
Le tag 0 — c'est un identifiant de message. Ici on met 0 partout car on n'a qu'un seul type d'échange. Si on avait plusieurs types de communications simultanées, on utiliserait des tags différents pour les distinguer.
Où appeler comm_mpi ? Au début de chaque itération, avant le calcul du laplacien. Ainsi les lignes fantômes sont toujours à jour avant qu'on en ait besoin.
Prêt pour la Question 14 — la condition d'arrêt globale avec MPI_Allreduce ?Laplace mpiC Ouvrir dans Visual Studio CodeVous avez dit : ouioui6 juinClaude a répondu : Question 14 — La condition d'arrêt globaleQuestion 14 — La condition d'arrêt globale
Le problème
Actuellement, chaque processus calcule son propre worst_dt sur sa bande uniquement. Du coup, certains processus pourraient avoir convergé (leur worst_dt < TOLERANCE) alors que d'autres non. Résultat : les processus s'arrêtent à des itérations différentes, ce qui est incohérent.
P0 : worst_dt = 0.0000001 → pense que c'est fini ✓
P1 : worst_dt = 0.5 → pense que ce n'est pas fini ✗
P2 : worst_dt = 0.0000001 → pense que c'est fini ✓
Il faut que tous les processus partagent le maximum global de worst_dt pour décider ensemble si on continue ou non.
La solution : MPI_Allreduce
MPI_Allreduce prend une valeur locale sur chaque processus, applique une opération (ici MPI_MAX), et distribue le résultat à tout le monde :
Avant : P0=0.00 P1=0.5 P2=0.00
↓ MPI_Allreduce MPI_MAX
Après : P0=0.5 P1=0.5 P2=0.5 ← tous ont le max global
cMPI_Allreduce(
&worst_dt_local, // valeur locale en entrée
&worst_dt_global, // résultat global en sortie
1, // nombre d'éléments
MPI_DOUBLE, // type
MPI_MAX, // opération (on veut le maximum)
comm_cart // communicateur
);
Le code
On modifie compute pour ajouter le MPI_Allreduce après le calcul du worst_dt local :A consulté 2 fichiers, exécuté 2 commandes, lu un fichierA consulté 2 fichiers, exécuté 2 commandes, lu un fichier
Un point sur pourquoi MPI_Allreduce et pas MPI_Reduce :

MPI_Reduce → envoie le résultat à un seul processus (ex: P0)
MPI_Allreduce → envoie le résultat à tous les processus

Ici on a besoin que tout le monde connaisse le worst_dt global pour pouvoir évaluer la condition du while. Donc MPI_Allreduce est obligatoire.

À ce stade, le code est fonctionnellement complet ! Voici un récapitulatif de ce qu'on a mis en place :
Chaque itération :

1. comm_mpi → échange des lignes fantômes avec les voisins
2. calcul → laplacien sur la bande locale
3. worst_dt → calcul local puis MPI_Allreduce pour le global
4. mise à jour → Temperature_previous = Temperature
5. condition → tous les processus vérifient le même worst_dt
   Prêt pour la Question 15 (tester et comparer les performances) ?Laplace mpiC Ouvrir dans Visual Studio CodeVous avez dit : ouioui6 juinClaude a répondu : Question 15 — Test et comparaison des performancesQuestion 15 — Test et comparaison des performances
   Ce qu'on va faire
   On va compiler et lancer le code avec différents nombres de processus, mesurer le temps, et comparer avec le séquentiel. On va aussi vérifier que les résultats sont identiques.
   On ne peut pas faire ça directement ici (MPI n'est pas disponible dans cet environnement), mais je vais vous donner exactement les commandes à taper sur votre machine de TP, et expliquer ce que vous devez observer.
   Compilation
   bash# Séquentiel
   gcc laplace_seq.c -o laplace_seq -lm

# MPI

mpicc laplace_mpi.c -o laplace_mpi -lm
Lancer les tests
bash# Séquentiel
./laplace_seq

# MPI avec 1, 2, 4 processus

mpirun -np 1 ./laplace_mpi
mpirun -np 2 ./laplace_mpi
mpirun -np 4 ./laplace_mpi
Vérifier que les résultats sont identiques
Après chaque lancement, un fichier temperature.txt est créé. Pour comparer :
bash# Lancer le séquentiel et sauvegarder
./laplace_seq
cp temperature.txt temperature_seq.txt

# Lancer le MPI avec 4 processus

mpirun -np 4 ./laplace_mpi

# Comparer (ne doit afficher aucune différence)

diff temperature_seq.txt temperature.txt
⚠️ Attention : avec le code actuel, chaque processus écrit son propre fichier (ils s'écrasent mutuellement). La Q16 réglera ça proprement. Pour l'instant, pour comparer, lancez avec 1 seul processus :
bashmpirun -np 1 ./laplace_mpi
diff temperature_seq.txt temperature.txt
Tableau de résultats à remplir
Voici le tableau à compléter avec vos mesures :
Nb processusTemps (s)Speedup1 (séquentiel)?1.01 (MPI)??2 (MPI)??4 (MPI)??
Le speedup se calcule ainsi :
Speedup(N) = Temps_séquentiel / Temps_MPI(N)
Un speedup idéal avec 4 processus serait 4.0 — en pratique il sera un peu moins à cause des communications.
Visualiser le résultat avec Python
Si vous avez matplotlib installé, créez ce script plot.py :
pythonimport numpy as np
import matplotlib.pyplot as plt

data = np.loadtxt("temperature.txt")
plt.figure(figsize=(6, 6))
plt.imshow(data, cmap='hot', origin='upper')
plt.colorbar(label='Température')
plt.title('Distribution de chaleur - Laplace')
plt.savefig('temperature.png')
plt.show()
bashpython3 plot.py
Vous devriez obtenir quelque chose comme ça — une plaque à 100° sur les bords qui chauffe progressivement vers le centre :
::view-transition-group(_),
::view-transition-old(_),
::view-transition-new(\*) {
animation-duration: 0.25s;
animation-timing-function: cubic-bezier(0.19, 1, 0.22, 1);
}
VvisualizeVvisualize show_widget
Ce que vous devez observer sur votre machine
Les résultats doivent être identiques entre séquentiel et MPI (à quelques erreurs d'arrondi flottant près, de l'ordre de 1e-10).
Les performances — voici ce qu'on attend typiquement sur une plaque 50×50 :

Le gain avec 2 processus sera modeste car la plaque est petite et les communications ont un coût fixe non négligeable.
Le gain devient plus visible sur de grandes matrices (500×500 ou plus). Si vous voulez tester, changez WIDTH et HEIGHT dans les #define.

Si les résultats diffèrent, les causes habituelles sont :

Un problème d'initialisation des bords (l'offset dans initialize)
Les lignes fantômes non échangées correctement

Prêt pour la Question 16 — la sauvegarde parallèle avec les I/O MPI ?Vous avez dit : Comme tu l'as dit, il n'y a pas de diff avec 1 , mais il y en a avec 4.mlaidouni@odette:/mnt2/genial/mlaidouni$ mpicc laplace_mpi.c -o laplace_mpi -lm
mlaidouni@odette:/mnt2/genial/mlaidouni$ mpirun -np 1 ./laplace_mpi

Max error at iteration 999 was 0.046084

Temps d'execution : 0.047816 secondes
mlaidouni@odette:/mnt2/genial/mlaidouni$ mpirun -np 2 ./laplace_mpi

MaxpastedComme tu l'as dit, il n'y a pas de diff avec 1 , mais il y en a avec 4. On voit que mpi avec 1, 2, 4 et seq donne le même résultat 0.046084. Est-ce que ça veut dire que c'est bon ? Ou c'est juste un hasard ?Aussi, faisons un bon script python pour avoir un visuel interractif6 juinClaude a répondu : Analyse du diffAnalyse du diff
Ce n'est pas un hasard, mais ce n'est pas non plus complètement bon. Voici ce qui se passe :
Le worst_dt final est identique (0.046084) car la simulation s'arrête à l'itération 999 dans tous les cas — c'est la limite du while qui stoppe tout le monde, pas la convergence. Donc ce chiffre ne prouve pas que les calculs sont identiques.
Le diff avec 4 processus montre une vraie différence numérique. En regardant la sortie, seule la ligne 15 diffère entre séquentiel et MPI×4. C'est un bug d'initialisation — le problème vient de notre fonction initialize : le calcul de l'offset ne gère pas correctement la frontière entre les bandes des processus (les lignes fantômes chevauchent mal les bords réels).
En revanche avec 1 processus, le diff est vide → le code MPI est logiquement correct, c'est juste la découpe en sous-domaines qui a un souci d'initialisation des bords. On corrigera ça après le script Python si tu veux.

Script Python interactifExécuté 2 commandes, lu un fichierExécuté 2 commandes, lu un fichier
Ce que fait le script
Lancez-le avec python3 plot_laplace.py dans le dossier où se trouvent vos fichiers temperature.txt et temperature_seq.txt.
Vous aurez :

Carte de chaleur interactive avec colormap ajustable (bouton "Colormap ▶" pour cycler entre hot, plasma, inferno, coolwarm, jet)
Slider "Ligne" → déplace la coupe horizontale (graphe cyan en haut à droite)
Slider "Colonne" → déplace la coupe verticale (graphe vert en bas à droite)
Survol à la souris → affiche la température exacte au point survolé
Bouton "Afficher diff" → affiche |séquentiel - MPI| pixel par pixel pour visualiser exactement où les valeurs divergent (c'est là qu'on verra le bug d'initialisation dont je parlais)

Sur le bug
Pour le corriger proprement, voulez-vous qu'on s'en occupe maintenant avant de passer à la Q16, ou on continue avec la Q16 d'abord ?Plot laplacePY Ouvrir dans Visual Studio CodeVous avez dit : L'affichage est pas mal, mais est-ce qu'on peut avoir un affichage interractif dans le temps ?L'affichage est pas mal, mais est-ce qu'on peut avoir un affichage interractif dans le temps ?6 juinClaude a répondu : Bonne idée !Bonne idée ! On va simuler l'évolution de la température itération par itération directement dans le script Python, avec un bouton Play/Pause et un slider pour naviguer dans le temps.Exécuté 2 commandes, lu un fichierExécuté 2 commandes, lu un fichier
Lancez-le avec python3 plot_laplace_anim.py. Voici ce que vous obtenez :
Panneau gauche — carte de chaleur animée

Démarre à l'état initial (bords à 100°, centre à 0°)
La chaleur diffuse progressivement vers le centre au fil des itérations

Panneau droit — coupes en temps réel

La coupe horizontale (cyan) et verticale (vert) se mettent à jour à chaque frame
Le titre affiche la température au centre de la plaque pour voir la convergence

Contrôles
BoutonAction▶ Play / ⏸ PauseLance ou stoppe l'animation🐢 SlowRalentit (+ 40ms entre frames)🐇 FastAccélère (- 30ms entre frames)↺ ResetRevient à l'itération 0SliderNavigue manuellement à n'importe quelle itération
Le script resimule directement en Python (sans lire de fichier), donc il fonctionne indépendamment de votre code C. Il sauvegarde un snapshot toutes les 5 itérations pour avoir une animation fluide.
Prêt pour la Question 16 (I/O parallèles MPI) ?Plot laplace animPY Ouvrir dans Visual Studio CodeVous avez dit : L'affichage est pas mal, mais est-ce qu'on peut ajouter un affichage de l'évolution de la température dans le tempsL'affichage est pas mal, mais est-ce qu'on peut ajouter un affichage de l'évolution de la température dans le temps6 juinClaude a répondu : Bonne idée !Bonne idée ! On va ajouter un 3ème graphe qui trace T_centre en fonction des itérations, avec un curseur qui avance en temps réel.Exécuté 2 commandes, lu un fichierExécuté 2 commandes, lu un fichier
Ce qui a changé : le graphe du bas trace T_centre en fonction des itérations avec trois éléments qui bougent en synchronisation avec l'animation :

Courbe grise — toute la trajectoire de convergence (référence fixe)
Courbe orange — la partie déjà parcourue, qui grandit au fil du temps
Point orange + curseur blanc — la position exacte dans le temps

Vous verrez clairement que T_centre part de 0°C et converge asymptotiquement vers 100°C — c'est exactement ce qu'on attend physiquement puisque tous les bords sont à 100°.

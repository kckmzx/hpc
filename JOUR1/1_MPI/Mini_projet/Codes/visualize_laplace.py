import os
import matplotlib.pyplot as plt
import numpy as np

# Chemins du fichier de données
file_path = "out/temperature_seq.txt"

# Vérification de l'existence du fichier
if not os.path.exists(file_path):
    print(
        f"Erreur : Le fichier '{file_path}' n'a pas été trouvé."
        "\nAssurez-vous d'avoir exécuté votre code C et créé le dossier 'out/'."
    )
    exit()

# Chargement de la matrice de température
# Le fichier contient des lignes de valeurs séparées par des espaces
temperature_matrix = np.loadtxt(file_path)

# Configuration de la figure d'affichage
plt.figure(figsize=(8, 6))

# Création de la carte de chaleur (Heatmap)
# cmap='hot' est idéal pour la température (du noir/rouge vers le jaune/blanc)
# origin='upper' correspond à l'indexation de la matrice C (ligne 0 en haut)
img = plt.imshow(temperature_matrix, cmap="hot", origin="upper")

# Ajout d'une barre de légende pour les températures
cbar = plt.colorbar(img)
cbar.set_label("Température (°C)", fontsize=12)

# Titres et étiquettes des axes
plt.title("Laplace séquentiel", fontsize=14)
plt.xlabel("Largeur (X)", fontsize=12)
plt.ylabel("Hauteur (Y)", fontsize=12)

# Optimisation de la disposition et affichage
plt.tight_layout()
plt.show()
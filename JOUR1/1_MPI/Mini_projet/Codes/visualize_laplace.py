#!/usr/bin/env python3

"""Visualisation de la solution finale du mini-projet de Laplace."""

from __future__ import annotations

import argparse
from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np


def load_temperature_matrix(path: Path) -> np.ndarray:
    if not path.exists():
        raise FileNotFoundError(f"Fichier introuvable: {path}")
    matrix = np.loadtxt(path)
    if matrix.ndim != 2:
        raise ValueError(f"Format inattendu dans {path}: matrice 2D attendue")
    return matrix


def plot_temperature(matrix: np.ndarray, output: Path | None = None) -> None:
    fig, ax = plt.subplots(figsize=(7, 6), constrained_layout=True)
    image = ax.imshow(matrix, origin="lower", cmap="inferno", interpolation="nearest")
    ax.set_title("Distribution finale de température")
    ax.set_xlabel("Indice x")
    ax.set_ylabel("Indice y")
    fig.colorbar(image, ax=ax, label="Température")

    if output is None:
        plt.show()
    else:
        fig.savefig(output, dpi=150)
        print(f"Figure sauvegardée dans {output}")


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Affiche la matrice de température générée par laplace_seq."
    )
    parser.add_argument(
        "input",
        nargs="?",
        default="temperature.txt",
        help="Fichier texte produit par le solveur C (défaut: temperature.txt)",
    )
    parser.add_argument(
        "--output",
        type=str,
        default=None,
        help="Chemin d'enregistrement optionnel de la figure (PNG, PDF, etc.)",
    )
    return parser.parse_args()


def main() -> None:
    args = parse_args()
    temperature_file = Path(args.input)
    output_file = Path(args.output) if args.output else None
    matrix = load_temperature_matrix(temperature_file)
    plot_temperature(matrix, output_file)


if __name__ == "__main__":
    main()
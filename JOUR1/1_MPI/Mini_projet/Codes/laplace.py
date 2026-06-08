import numpy as np
import matplotlib.pyplot as plt
import matplotlib.colors as mcolors
from matplotlib.widgets import Slider, Button, RadioButtons
import sys
import os

# --- Chargement des données ---
def load_temperature(filepath):
    return np.loadtxt(filepath)

def try_load(path):
    try:
        return load_temperature(path)
    except Exception as e:
        return None

# Cherche les fichiers disponibles
files = {
    "temperature.txt": "Résultat courant",
    "temperature_seq.txt": "Séquentiel",
}
available = {k: v for k, v in files.items() if os.path.exists(k)}

if not available:
    print("Aucun fichier temperature.txt trouvé. Génération de données synthétiques...")
    N = 52
    T = np.zeros((N, N))
    T[0, :] = T[-1, :] = T[:, 0] = T[:, -1] = 100.0
    for _ in range(500):
        T[1:-1, 1:-1] = 0.25 * (T[2:, 1:-1] + T[:-2, 1:-1] + T[1:-1, 2:] + T[1:-1, :-2])
    available = {"synthetic": "Données synthétiques"}
    data_store = {"synthetic": T}
else:
    data_store = {k: load_temperature(k) for k in available}

current_key = list(available.keys())[0]
data = data_store[current_key]

# --- Figure ---
fig = plt.figure(figsize=(12, 7))
fig.suptitle("Visualisation interactive — Équation de Laplace", fontsize=14, fontweight='bold')

ax_main  = fig.add_axes([0.05, 0.15, 0.45, 0.75])
ax_hline = fig.add_axes([0.55, 0.55, 0.40, 0.30])
ax_vline = fig.add_axes([0.55, 0.15, 0.40, 0.30])

colormaps = ['hot', 'plasma', 'inferno', 'coolwarm', 'jet']
current_cmap = [colormaps[0]]

# --- Affichage principal ---
im = ax_main.imshow(data, cmap=current_cmap[0], origin='upper',
                    vmin=0, vmax=100, interpolation='bilinear')
cbar = fig.colorbar(im, ax=ax_main, label='Température (°C)')
ax_main.set_title(available[current_key])
ax_main.set_xlabel("x")
ax_main.set_ylabel("y")

N_rows, N_cols = data.shape
hline_idx = [N_rows // 2]
vline_idx = [N_cols // 2]

hline_marker = ax_main.axhline(hline_idx[0], color='cyan', linewidth=1.5, linestyle='--', label='Coupe H')
vline_marker = ax_main.axvline(vline_idx[0], color='lime',  linewidth=1.5, linestyle='--', label='Coupe V')
ax_main.legend(fontsize=8, loc='lower right')

# Point interactif
dot, = ax_main.plot([], [], 'wo', markersize=6)
annot = ax_main.annotate("", xy=(0,0), xytext=(10,10), textcoords="offset points",
                          bbox=dict(boxstyle="round", fc="black", alpha=0.6),
                          color='white', fontsize=8)
annot.set_visible(False)

# --- Coupes ---
hline_plot, = ax_hline.plot(data[hline_idx[0], :], color='cyan', linewidth=1.5)
ax_hline.set_xlim(0, N_cols - 1)
ax_hline.set_ylim(0, 105)
ax_hline.set_title(f"Coupe horizontale — ligne {hline_idx[0]}", fontsize=9)
ax_hline.set_ylabel("T (°C)")
ax_hline.grid(True, alpha=0.3)
ax_hline.axhline(100, color='red', linewidth=0.8, linestyle=':')

vline_plot, = ax_vline.plot(data[:, vline_idx[0]], color='lime', linewidth=1.5)
ax_vline.set_xlim(0, N_rows - 1)
ax_vline.set_ylim(0, 105)
ax_vline.set_title(f"Coupe verticale — colonne {vline_idx[0]}", fontsize=9)
ax_vline.set_ylabel("T (°C)")
ax_vline.set_xlabel("indice")
ax_vline.grid(True, alpha=0.3)
ax_vline.axhline(100, color='red', linewidth=0.8, linestyle=':')

# --- Slider coupe H ---
ax_sl_h = fig.add_axes([0.05, 0.07, 0.20, 0.03])
sl_h = Slider(ax_sl_h, 'Ligne', 0, N_rows - 1, valinit=hline_idx[0], valstep=1, color='cyan')

# --- Slider coupe V ---
ax_sl_v = fig.add_axes([0.30, 0.07, 0.20, 0.03])
sl_v = Slider(ax_sl_v, 'Colonne', 0, N_cols - 1, valinit=vline_idx[0], valstep=1, color='lime')

# --- Bouton colormap ---
ax_btn = fig.add_axes([0.56, 0.07, 0.12, 0.05])
btn_cmap = Button(ax_btn, 'Colormap ▶', color='0.85')

def next_cmap(event):
    idx = (colormaps.index(current_cmap[0]) + 1) % len(colormaps)
    current_cmap[0] = colormaps[idx]
    im.set_cmap(current_cmap[0])
    btn_cmap.label.set_text(f'{current_cmap[0]} ▶')
    fig.canvas.draw_idle()

btn_cmap.on_clicked(next_cmap)

# --- Bouton diff (si 2 fichiers dispo) ---
if len(data_store) >= 2:
    ax_btn2 = fig.add_axes([0.70, 0.07, 0.12, 0.05])
    btn_diff = Button(ax_btn2, 'Afficher diff', color='0.85')
    showing_diff = [False]

    def toggle_diff(event):
        keys = list(data_store.keys())
        if not showing_diff[0]:
            d1, d2 = data_store[keys[0]], data_store[keys[1]]
            if d1.shape == d2.shape:
                diff = np.abs(d1 - d2)
                im.set_data(diff)
                im.set_clim(0, diff.max() or 1e-10)
                ax_main.set_title("Différence absolue |seq - mpi|")
                showing_diff[0] = True
                btn_diff.label.set_text('Résultat normal')
        else:
            im.set_data(data)
            im.set_clim(0, 100)
            ax_main.set_title(available[current_key])
            showing_diff[0] = False
            btn_diff.label.set_text('Afficher diff')
        fig.canvas.draw_idle()

    btn_diff.on_clicked(toggle_diff)

# --- Callbacks sliders ---
def update_h(val):
    i = int(sl_h.val)
    hline_idx[0] = i
    hline_marker.set_ydata([i, i])
    hline_plot.set_ydata(data[i, :])
    ax_hline.set_title(f"Coupe horizontale — ligne {i}", fontsize=9)
    fig.canvas.draw_idle()

def update_v(val):
    j = int(sl_v.val)
    vline_idx[0] = j
    vline_marker.set_xdata([j, j])
    vline_plot.set_ydata(data[:, j])
    ax_vline.set_title(f"Coupe verticale — colonne {j}", fontsize=9)
    fig.canvas.draw_idle()

sl_h.on_changed(update_h)
sl_v.on_changed(update_v)

# --- Souris : affiche température au survol ---
def on_move(event):
    if event.inaxes != ax_main:
        annot.set_visible(False)
        dot.set_data([], [])
        fig.canvas.draw_idle()
        return
    j, i = int(event.xdata + 0.5), int(event.ydata + 0.5)
    if 0 <= i < N_rows and 0 <= j < N_cols:
        T_val = data[i, j]
        dot.set_data([j], [i])
        annot.xy = (j, i)
        annot.set_text(f"({i},{j})\n{T_val:.2f}°C")
        annot.set_visible(True)
    fig.canvas.draw_idle()

fig.canvas.mpl_connect('motion_notify_event', on_move)

plt.savefig('laplace_preview.png', dpi=100, bbox_inches='tight')
plt.show()
print("Fenêtre interactive ouverte.")
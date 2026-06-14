import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation
from matplotlib.widgets import Slider, Button

# --- Simulation ---
def simulate(N=52, max_iter=999, tolerance=1e-6, save_every=5):
    T = np.zeros((N, N))
    T[0, :] = T[-1, :] = T[:, 0] = T[:, -1] = 100.0
    Tn = T.copy()
    snapshots, iterations, t_centers, worst_dts = [T.copy()], [0], [0.0], [100.0]

    for it in range(1, max_iter + 1):
        Tn[1:-1, 1:-1] = 0.25 * (
            T[2:, 1:-1] + T[:-2, 1:-1] +
            T[1:-1, 2:] + T[1:-1, :-2]
        )
        worst_dt = np.max(np.abs(Tn[1:-1, 1:-1] - T[1:-1, 1:-1]))
        T[1:-1, 1:-1] = Tn[1:-1, 1:-1]

        if it % save_every == 0 or worst_dt < tolerance:
            snapshots.append(T.copy())
            iterations.append(it)
            t_centers.append(T[N//2, N//2])
            worst_dts.append(worst_dt)
        if worst_dt < tolerance:
            break

    return snapshots, iterations, np.array(t_centers), np.array(worst_dts)

# Tente de lire le fichier binaire MPI s'il existe
import os
mpi_bin = "temperature_mpi.bin"
data_from_file = None
if os.path.exists(mpi_bin):
    raw = np.fromfile(mpi_bin, dtype=np.float64)
    side = int(round(len(raw) ** 0.5))
    if side * side == len(raw):
        data_from_file = raw.reshape((side, side))
        print(f"Fichier MPI chargé : {mpi_bin} ({side}x{side})")

print("Simulation en cours...")
snapshots, iterations, t_centers, worst_dts = simulate()
n_frames = len(snapshots)
N = snapshots[0].shape[0]
mid = N // 2
print(f"{n_frames} frames, convergence à l'itération {iterations[-1]}")

# --- Layout ---
fig = plt.figure(figsize=(14, 8))
fig.suptitle("Évolution temporelle — Équation de Laplace", fontsize=13, fontweight='bold')

ax_map   = fig.add_axes([0.04, 0.22, 0.35, 0.68])   # heatmap
ax_hplot = fig.add_axes([0.44, 0.57, 0.53, 0.31])   # coupe H
ax_vplot = fig.add_axes([0.44, 0.22, 0.53, 0.27])   # coupe V
ax_conv  = fig.add_axes([0.04, 0.00, 0.93, 0.14])   # convergence (bas)

# --- Heatmap ---
im = ax_map.imshow(snapshots[0], cmap='hot', origin='upper',
                   vmin=0, vmax=100, interpolation='bilinear', animated=True)
fig.colorbar(im, ax=ax_map, label='T (°C)', fraction=0.046)
title_map = ax_map.set_title("Itération 0")
ax_map.set_xlabel("x"); ax_map.set_ylabel("y")
ax_map.axhline(mid, color='cyan', linewidth=1, linestyle='--', alpha=0.6)
ax_map.axvline(mid, color='lime', linewidth=1, linestyle='--', alpha=0.6)

# --- Coupes ---
hplot, = ax_hplot.plot(snapshots[0][mid, :], color='cyan', linewidth=1.5)
ax_hplot.set_xlim(0, N-1); ax_hplot.set_ylim(-2, 105)
ax_hplot.set_ylabel("T (°C)"); ax_hplot.grid(True, alpha=0.3)
ax_hplot.axhline(100, color='red', linewidth=0.7, linestyle=':')
ax_hplot.set_xticklabels([])
title_hplot = ax_hplot.set_title(f"Coupe H — ligne {mid}  |  T_centre = 0.00°C", fontsize=9)

vplot, = ax_vplot.plot(snapshots[0][:, mid], color='lime', linewidth=1.5)
ax_vplot.set_xlim(0, N-1); ax_vplot.set_ylim(-2, 105)
ax_vplot.set_ylabel("T (°C)"); ax_vplot.set_xlabel("indice"); ax_vplot.grid(True, alpha=0.3)
ax_vplot.axhline(100, color='red', linewidth=0.7, linestyle=':')
ax_vplot.set_title(f"Coupe V — colonne {mid}", fontsize=9)

# --- Graphe convergence ---
# Courbe complète en gris clair (référence)
ax_conv.plot(iterations, t_centers, color='0.75', linewidth=1.2, zorder=1)
ax_conv.set_xlim(iterations[0], iterations[-1])
ax_conv.set_ylim(-2, 105)
ax_conv.set_xlabel("Itération"); ax_conv.set_ylabel("T_centre (°C)")
ax_conv.set_title("Évolution de la température au centre de la plaque", fontsize=9)
ax_conv.axhline(100, color='red', linewidth=0.7, linestyle=':', label='100°C (bords)')
ax_conv.grid(True, alpha=0.3)
ax_conv.legend(fontsize=8, loc='lower right')

# Courbe animée en orange (ce qui a été parcouru)
conv_line, = ax_conv.plot([], [], color='orange', linewidth=2, zorder=2)
# Curseur vertical
conv_cursor = ax_conv.axvline(iterations[0], color='white', linewidth=1.5, linestyle='--', zorder=3)
# Point courant
conv_dot, = ax_conv.plot([], [], 'o', color='orange', markersize=6, zorder=4)

# --- Survol ---
annot = ax_map.annotate("", xy=(0,0), xytext=(10,10), textcoords="offset points",
                         bbox=dict(boxstyle="round", fc="black", alpha=0.65),
                         color='white', fontsize=8)
annot.set_visible(False)
dot, = ax_map.plot([], [], 'wo', markersize=5)

# --- Widgets ---
ax_sl   = fig.add_axes([0.04, 0.17, 0.60, 0.025])
ax_play = fig.add_axes([0.67, 0.155, 0.07, 0.05])
ax_slow = fig.add_axes([0.75, 0.155, 0.07, 0.05])
ax_fast = fig.add_axes([0.83, 0.155, 0.07, 0.05])
ax_rst  = fig.add_axes([0.91, 0.155, 0.07, 0.05])

sl      = Slider(ax_sl,   'Frame', 0, n_frames-1, valinit=0, valstep=1, color='orange')
btn_pl  = Button(ax_play, '▶ Play',  color='0.85')
btn_sl  = Button(ax_slow, '🐢 Slow', color='0.85')
btn_fs  = Button(ax_fast, '🐇 Fast', color='0.85')
btn_rs  = Button(ax_rst,  '↺ Reset', color='0.85')

state = {'playing': False, 'interval': 80, 'frame': 0}
ani_ref = [None]

# --- Draw ---
def draw_frame(idx):
    idx = max(0, min(int(idx), n_frames - 1))
    state['frame'] = idx
    snap = snapshots[idx]

    im.set_data(snap)
    hplot.set_ydata(snap[mid, :])
    vplot.set_ydata(snap[:, mid])

    it = iterations[idx]
    tc = t_centers[idx]
    title_map.set_text(f"Itération {it}")
    title_hplot.set_text(f"Coupe H — ligne {mid}  |  T_centre = {tc:.2f}°C")

    # Convergence : courbe parcourue + curseur + point
    conv_line.set_data(iterations[:idx+1], t_centers[:idx+1])
    conv_cursor.set_xdata([it, it])
    conv_dot.set_data([it], [tc])

    sl.set_val(idx)
    fig.canvas.draw_idle()

def on_slider(val):
    if not state['playing']:
        draw_frame(int(val))

sl.on_changed(on_slider)

def step(_):
    if not state['playing']:
        return
    nxt = state['frame'] + 1
    if nxt >= n_frames:
        state['playing'] = False
        btn_pl.label.set_text('▶ Play')
        return
    draw_frame(nxt)

def toggle_play(event):
    state['playing'] = not state['playing']
    if state['playing']:
        btn_pl.label.set_text('⏸ Pause')
        ani_ref[0] = animation.FuncAnimation(
            fig, step, interval=state['interval'], cache_frame_data=False)
    else:
        btn_pl.label.set_text('▶ Play')
        if ani_ref[0]:
            ani_ref[0].event_source.stop()
            ani_ref[0] = None

def slower(event):
    state['interval'] = min(state['interval'] + 40, 500)
    if ani_ref[0]: ani_ref[0].event_source.interval = state['interval']

def faster(event):
    state['interval'] = max(state['interval'] - 30, 20)
    if ani_ref[0]: ani_ref[0].event_source.interval = state['interval']

def restart(event):
    state['playing'] = False
    btn_pl.label.set_text('▶ Play')
    if ani_ref[0]:
        ani_ref[0].event_source.stop()
        ani_ref[0] = None
    draw_frame(0)

btn_pl.on_clicked(toggle_play)
btn_sl.on_clicked(slower)
btn_fs.on_clicked(faster)
btn_rs.on_clicked(restart)

def on_move(event):
    if event.inaxes != ax_map:
        annot.set_visible(False); dot.set_data([], [])
        fig.canvas.draw_idle(); return
    j, i = int(event.xdata + 0.5), int(event.ydata + 0.5)
    snap = snapshots[state['frame']]
    if 0 <= i < N and 0 <= j < N:
        dot.set_data([j], [i])
        annot.xy = (j, i)
        annot.set_text(f"({i},{j})\n{snap[i,j]:.2f}°C")
        annot.set_visible(True)
    fig.canvas.draw_idle()

fig.canvas.mpl_connect('motion_notify_event', on_move)

# Superpose les données MPI si disponibles
if data_from_file is not None:
    ax_mpi = fig.add_axes([0.04, 0.22, 0.17, 0.34])
    ax_mpi.imshow(data_from_file, cmap='hot', origin='upper', vmin=0, vmax=100)
    ax_mpi.set_title("Résultat MPI\n(fichier binaire)", fontsize=8)
    ax_mpi.set_xticks([]); ax_mpi.set_yticks([])

draw_frame(0)
plt.show()

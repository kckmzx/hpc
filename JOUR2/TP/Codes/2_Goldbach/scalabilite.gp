# scalabilite.gp
# Étude de scalabilité OpenMP - Goldbach
# Compare plusieurs schedules s'ils sont disponibles
# Usage : gnuplot scalabilite.gp

# --- Détection des fichiers disponibles ---
files    = "scalabilite_static.dat scalabilite_dynamic.dat scalabilite_guided.dat"
labels   = "STATIC DYNAMIC GUIDED"
colors   = "#1f77b4 #d62728 #2ca02c"
points   = "7 9 5"

existing_files  = ""
existing_labels = ""
existing_colors = ""
existing_points = ""
nfiles = 0

do for [i=1:words(files)] {
    f = word(files, i)
    if (system(sprintf("test -f %s && echo 1 || echo 0", f)) eq "1") {
        existing_files  = existing_files  . " " . f
        existing_labels = existing_labels . " " . word(labels, i)
        existing_colors = existing_colors . " " . word(colors, i)
        existing_points = existing_points . " " . word(points, i)
        nfiles = nfiles + 1
        print sprintf("Fichier trouvé : %s (%s)", f, word(labels, i))
    }
}

if (nfiles == 0) {
    print "Aucun fichier scalabilite_*.dat trouvé."
    print "Convention attendue : scalabilite_static.dat, scalabilite_dynamic.dat, scalabilite_guided.dat"
    exit
}

# --- Récupération du temps de référence T(1) pour chaque fichier ---
do for [i=1:nfiles] {
    f = word(existing_files, i)
    val = system(sprintf("awk '$1==1 {print $2; exit}' %s", f))
    eval(sprintf("T1_%d = real('%s')", i, val))
    print sprintf("T(1) pour %s = %s s", word(existing_labels, i), val)
}

# --- Style général ---
set terminal pngcairo size 1400,450 enhanced font "Helvetica,11"
set output "scalabilite.png"
set multiplot layout 1,3 title "Étude de scalabilité OpenMP - Goldbach" font ",13"

set grid
set key top right
set xlabel "Nombre de threads"

# --- 1. Temps de calcul ---
set title "Temps de calcul"
set ylabel "Temps (s)"
set logscale xy
plot for [i=1:nfiles] word(existing_files, i) using 1:2 \
        with linespoints lw 2 pt int(word(existing_points, i)) ps 1.2 \
        lc rgb word(existing_colors, i) title word(existing_labels, i)
unset logscale

# --- 2. Speedup ---
set title "Speedup"
set ylabel "S(p) = T(1) / T(p)"
plot for [i=1:nfiles] word(existing_files, i) \
        using 1:(value(sprintf("T1_%d", i))/$2) \
        with linespoints lw 2 pt int(word(existing_points, i)) ps 1.2 \
        lc rgb word(existing_colors, i) title word(existing_labels, i), \
     x with lines lw 1.5 dt 2 lc rgb "black" title "Idéal (y = x)"

# --- 3. Efficacité ---
set title "Efficacité"
set ylabel "E(p) = S(p) / p"
set yrange [0:1.2]
plot for [i=1:nfiles] word(existing_files, i) \
        using 1:(value(sprintf("T1_%d", i))/$2/$1) \
        with linespoints lw 2 pt int(word(existing_points, i)) ps 1.2 \
        lc rgb word(existing_colors, i) title word(existing_labels, i), \
     1 with lines lw 1.5 dt 2 lc rgb "black" title "Idéal (E = 1)"

unset multiplot
unset output

print "Graphique sauvegardé : scalabilite.png"

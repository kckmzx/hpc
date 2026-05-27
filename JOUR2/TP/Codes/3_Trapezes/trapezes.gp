# trapezes.gp
# Étude de scalabilité OpenMP - Méthode des trapèzes
# Usage : gnuplot trapezes.gp

T1 = real(system("awk '$1==1 {print $2; exit}' scalabilite_trapeze.dat"))
print sprintf("T(1) = %f s", T1)

set terminal pngcairo size 1200,400 enhanced font "Helvetica,11"
set output "scalabilite_trapeze.png"
set multiplot layout 1,3 title "Étude de scalabilité OpenMP - Méthode des trapèzes" font ",13"

set grid
set key top right
set xlabel "Nombre de threads"

# --- 1. Temps de calcul ---
set title "Temps de calcul"
set ylabel "Temps (s)"
set logscale xy
plot "scalabilite_trapeze.dat" using 1:2 with linespoints \
        lw 2 pt 7 ps 1.2 lc rgb "#1f77b4" title "Mesuré"
unset logscale

# --- 2. Speedup ---
set title "Speedup"
set ylabel "S(p) = T(1) / T(p)"
plot "scalabilite_trapeze.dat" using 1:(T1/$2) with linespoints \
        lw 2 pt 7 ps 1.2 lc rgb "#d62728" title "Mesuré", \
     x with lines lw 1.5 dt 2 lc rgb "black" title "Idéal (y = x)"

# --- 3. Efficacité ---
set title "Efficacité"
set ylabel "E(p) = S(p) / p"
set yrange [0:1.1]
plot "scalabilite_trapeze.dat" using 1:(T1/$2/$1) with linespoints \
        lw 2 pt 7 ps 1.2 lc rgb "#2ca02c" title "Mesuré", \
     1 with lines lw 1.5 dt 2 lc rgb "black" title "Idéal (E = 1)"

unset multiplot
unset output

print "Graphique sauvegardé : scalabilite_trapeze.png"

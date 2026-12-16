set terminal pngcairo size 1200,1200
set output "confronto.png"

set xrange [0:100]
set xlabel "x"
set ylabel "u"

set multiplot layout 3,2

set yrange [-0.5:1.5]
set title "Condizione iniziale"
plot "condIniziali.txt" using 1:2 with lines title "t = 0"

set autoscale y
set title "FTCS"
plot "condIniziali.txt" using ($1+10):2 with lines title "esatta", \
     "ftcs.txt" using 1:2 with lines title "FTCS"

set yrange [-0.5:1.5]
set title "LAX"
plot "condIniziali.txt" using ($1+10):2 with lines title "esatta", \
     "lax.txt" using 1:2 with lines title "LAX"

set title "Upwind 1"
plot "condIniziali.txt" using ($1+10):2 with lines title "esatta", \
     "upwind1.txt" using 1:2 with lines title "upwind 1"

set autoscale y
set title "Upwind 2"
plot "condIniziali.txt" using ($1+10):2 with lines title "esatta", \
     "upwind2.txt" using 1:2 with lines title "upwind 2"

set yrange [-0.5:1.5]
set title "Lax-Wendroff"
plot "condIniziali.txt" using ($1+10):2 with lines title "esatta", \
     "laxwendroff.txt" using 1:2 with lines title "Lax-Wendroff"

unset multiplot
set output
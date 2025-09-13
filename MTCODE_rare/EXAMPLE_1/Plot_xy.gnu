set terminal wxt persist title "GnuPlot"
unset key
set grid
set pointsize .3
plot "plot.xy" using 1:2 with lines linecolor rgb "blue" 
set terminal wxt persist title "GnuPlot"
set title " cs_new " 
unset key
set grid
set pointsize .3
plot  "gf0.xy" , "gf1.xy" , "gf2.xy" , "gf3.xy" , "gf4.xy" , "gf5.xy" , "gf6.xy" , "gf7.xy" using 1:2 with lines linecolor rgb "blue"  
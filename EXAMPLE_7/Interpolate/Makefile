
all:interpolate_helm main

interpolate_helm:interpolate_helm.c
	gcc -c interpolate_helm.c      readhelm.c 

main: interpolate_helm.o readhelm.o
	gcc  main.c      interpolate_helm.o readhelm.o -lm -o interpolate4
	gcc  main_disp.c interpolate_helm.o readhelm.o -lm -o interpolate4_disp
	mv interpolate4 ../
	mv interpolate4_disp ../

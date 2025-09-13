
all:interpolate_helm main 

interpolate_helm:interpolate_helm.c
	gcc -c interpolate_helm.c readhelm.c
	gcc  greater_than.c -o greater_than
	mv greater_than ../greater_than

main: interpolate_helm.o readhelm.o
	gcc  main.c interpolate_helm.o readhelm.o -lm -o main
	mv main ../inter_gf

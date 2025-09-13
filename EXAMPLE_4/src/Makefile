


all clean static install :
	gcc -c genutils.c logging.c  
	gcc cut_sac.c sacio.a genutils.o logging.o -lm -o cut_sac
	gcc dist_sac.c sacio.a genutils.o logging.o distaz.c -lm -o dist_sac

	gcc distance_sac.c sacio.a genutils.o logging.o distaz.c -lm -o distance_sac
	gcc azimuth_sac.c sacio.a genutils.o logging.o distaz.c -lm -o azimuth_sac

	gfortran make_green.f -o model_exe
	mv cut_sac ../
	mv dist_sac ../
	mv distance_sac ../
	mv azimuth_sac ../
	mv model_exe ../
	rm *.o


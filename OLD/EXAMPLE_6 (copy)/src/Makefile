


all clean static install :
#	gcc -c genutils.c logging.c  
#	gcc cut_sac.c sacio.a genutils.o logging.o -lm -o cut_sac
	gcc dist_azi_sac.c sacio.a distaz.c -lm -o dist_azi_sac

	gcc distance_sac.c sacio.a distaz.c -lm -o distance_sac
	gcc azimuth_sac.c sacio.a distaz.c -lm -o azimuth_sac

	gfortran make_green.f -o model_exe
	cp dist_azi_sac ../
	cp distance_sac ../
	cp azimuth_sac ../
	cp model_exe ../



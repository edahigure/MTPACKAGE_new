CFLAGS	= 
FFLAGS 	= 


#NRC=/data/SOFTWARE_PACKAGES/num_recipes_c_v2/nrcv2.a
#NRC=/usr/contrib/src/num_recipes_c_v2/nrcv2.a
NRC=nrcv2.a
ALL	= tdmt_invc_iso libget libstd tdmt_msgs_scan tdmt_redi_sched get_resp sac2helm window  bin2sac sac2bin fromHelm mkHelm putmech putmt   wvint9 psigl correlate 
PROGLIST= tdmt_msgs_scan tdmt_redi_sched get_resp sac2helm window tdmt_invc bin2sac sac2bin fromHelm mkHelm putmech putmt   wvint9 FKRPROG mtmanip




all:	$(ALL)

tdmt_msgs_scan: tdmt_msgs_scan.c getenv_utils.c
	gcc -o tdmt_msgs_scan tdmt_msgs_scan.c getenv_utils.c
	\mv tdmt_msgs_scan ./BIN

tdmt_redi_sched: tdmt_redi_sched.c distaz.c getenv_utils.c
	gcc -o tdmt_redi_sched tdmt_redi_sched.c distaz.c getenv_utils.c -lm
	\mv tdmt_redi_sched ./BIN

get_resp: get_resp.c getenv_utils.c getpar.c 
	gcc -o get_resp get_resp.c getenv_utils.c getpar.c 
	\mv get_resp ./BIN

sac2helm: sac2helm.c getpar.c 
	gcc -o sac2helm sac2helm.c getpar.c 
	\mv sac2helm ./BIN

sac2bin: sac2bin.c getpar.c 
	gcc -o sac2bin sac2bin.c getpar.c 
	\mv sac2bin ./BIN

putmech:  putmech.c readhelm.c getpar.c 
	gcc -g -o putmech putmech.c readhelm.c getpar.c  -lm
	\mv putmech ./BIN

putmt:  putmt.c readhelm.c getpar.c 
	gcc -g -o putmt putmt.c readhelm.c getpar.c  -lm
	\mv putmt ./BIN

window: window.c getpar.c 
	gcc -o window window.c getpar.c 
	\mv window ./BIN

correlate: correlate.cpp correlate.h
	g++ -c correlate.cpp 
#	$(CXX) -c $(CXXFLAGS) $(INCPATH) -o my_util.o my_util.cpp


tdmt_invc_new: libstd  tdmt_invc_linux_new.c correlate.o 
	gcc -c -O tdmt_invc_linux_new.c minvdbl_linux.c  readhelm.c mt_plot6iso2_linux2.c fitcheck2.c  -lm
	gfortran -c -O fmap_subs_linux.f
	g++ -o tdmt_invc_new tdmt_invc_linux_new.o minvdbl_linux.o correlate.o readhelm.o mt_plot6iso2_linux2.o fitcheck2.o fmap_subs_linux.o $(NRC) libstd.a -lm
	\cp tdmt_invc_new  /home/edahi/Desktop/metodo_de_inversion_sin_magnitud
	\mv tdmt_invc_new ./BIN


tdmt_invc: libstd  tdmt_invc_linux.c correlate.o 
	gcc -c -O tdmt_invc_linux.c minvdbl_linux.c  readhelm.c mt_plot6iso2_linux2.c fitcheck2.c  -lm
	gfortran -c -O fmap_subs_linux.f
	g++ -o tdmt_invc tdmt_invc_linux.o minvdbl_linux.o correlate.o readhelm.o mt_plot6iso2_linux2.o fitcheck2.o fmap_subs_linux.o $(NRC) libstd.a -lm

	\cp tdmt_invc  /home/edahi/Desktop/Sismos_golfo_todos/done_2002-10-03-mw65-gulf-of-california

	\mv tdmt_invc ./BIN


tdmt_invc_mod: libstd  tdmt_invc_linux_mod.c correlate.o 
	gcc -c -O tdmt_invc_linux_mod.c minvdbl_linux.c  readhelm.c mt_plot6iso2_linux2.c fitcheck2.c  -lm
	gfortran -c -O fmap_subs_linux.f
#	f77 -g -c fmap_subs.f
	gfortran  -lstdc++  -o tdmt_invc_mod tdmt_invc_linux_mod.o minvdbl_linux.o correlate.o readhelm.o mt_plot6iso2_linux2.o fitcheck2.o fmap_subs_linux.o $(NRC) libstd.a -lm
	\mv tdmt_invc_mod ./BIN



tdmt_invc_iso: libstd  tdmt_invc_linux_iso.c correlate.o 
	gcc -c -O tdmt_invc_linux_iso.c minvdbl_linux.c  readhelm.c mt_plot6iso2_linux2.c fitcheck2.c mt_plot_dat.c -lm
#	gfortran -c -O fmap_subs.f
	f77 -g -c fmap_subs.f

	c++ -o tdmt_invc_iso tdmt_invc_linux_iso.o minvdbl_linux.o correlate.o readhelm.o mt_plot6iso2_linux2.o fitcheck2.o fmap_subs.o mt_plot_dat.o $(NRC) libstd.a -lm
	\cp tdmt_invc_iso  /home/edahi/Desktop/Sismos_golfo_ISO/done_2003-04-15-mw55-gulf-of-california

	\mv tdmt_invc_iso ./BIN



mtmanip: mtmanip_new.f mtmanip_module.f


	gfortran   -o mtmanip  mtmanip_new.f fmap_subs.o 




fromHelm: fromHelm5.c fixbase.c getpar.c
	gcc -o fromHelm fromHelm5.c fixbase.c getpar.c
	\mv fromHelm ./BIN

mkHelm: mkHelm2.c getpar.c
	gcc -o mkHelm mkHelm2.c getpar.c
	\mv mkHelm ./BIN

bin2sac: bin2sac.c getpar.c 
	gcc -o bin2sac bin2sac.c getpar.c 
	\mv bin2sac ./BIN

libget: 
	(cd ./GETPAR; make libget)

libstd: libget.a 
	(cd ./STDPLT/plotsubs; make)

psigl:
	(cd ./STDPLT/devs/psigl; make)





##FK-Integration routines provided by Chandan Saikia
FKRPROG: FKRPROG.f
	gfortran  -O3 FKRPROG.f -o FKRPROG
	mv FKRPROG ./BIN

wvint9: wvint9.f cwrite.o
	cc -c cwrite.c
	gfortran wvint9.f cwrite.o -o wvint9
	mv wvint9 ./BIN

##Cleanup routine

cleanup:
	(\rm *.o libget.a libstd.a)
	(cd BIN;\rm $(PROGLIST))
	(cd GETPAR;make cleanup)
	(cd STDPLT;make cleanup)

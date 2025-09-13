#include<sys/file.h>
#include<stdio.h>
#include <math.h>
#include<stdlib.h>
#include <unistd.h>

#include"getpar.h"
/*convert headerless binary file (fromHelm.c generated) to SAC binary file */
void main(ac,av)
 int  ac;
 char **av;
 {
 int i, npts, year, jday, hour, min, sec, msec, ihd[40];
 float dt, B=0.0, E, fhd[70], *tr, evla, evlo, stla, stlo, dist;
 float azi, bazi, cmpaz, cmpinc;
 char chd[8][24], ename[16], sname[8];

 float stime;


/* Initialize Header */
for(i=0;i<40;i++) ihd[i]=-12345;
for(i=0;i<70;i++) fhd[i]=-12345.00;
for(i=0;i<8;i++)  sprintf(chd[i],"-12345  -12345  -12345  ");
sprintf(ename,"-12345  -12345  ");
sprintf(sname,"-12345  ");

/* Set Essential Parameters */
ihd[35]=1;                  /*Sets file to evenly spaced*/
ihd[15]=1;                  /*Sets file type to Timeseries*/
ihd[6]=6;                   /*Variable Name Internal */


setpar(ac,av);
mstpar("npts","d",&npts);
  ihd[9]=npts;
mstpar_f("dt","f",&dt);
  fhd[0]=dt;


stime=0.0;
year=1993;
jday=016;
hour=6;
min=29;
sec=0;
msec=0;



//if(getpar("stime","f",&B))
//  fhd[5]=B;

  fhd[5]=stime;
//if(getpar("year","d",&year))
   ihd[0]=year;
//if(getpar("jday","d",&jday))
   ihd[1]=jday;
//if(getpar("hour","d",&hour))
   ihd[2]=hour;
//if(getpar("min","d",&min))
   ihd[3]=min;
//if(getpar("sec","d",&sec))
   ihd[4]=sec;
//if(getpar("msec","d",&msec))
   ihd[5]=msec;

//getpar("ename","s",ename);         /*Event   name*/
sprintf(ename,"Synth");

//getpar("sname","s",sname);         /*Station name*/

if(getpar_f("cmpaz","f",&cmpaz))
   fhd[57]=cmpaz;
if(getpar_f("cmpinc","f",&cmpinc))
   fhd[58]=cmpinc;

if(getpar_f("stla","f",&stla))       /*Station lat and lon.*/
   {
   fhd[31]=stla;
   fprintf(stderr,"%f\n",fhd[31]);
   }
if(getpar_f("stlo","f",&stlo))
   fhd[32]=stlo;
if(getpar_f("evla","f",&evla))          /*Event lat and lon.*/
   fhd[35]=evla;
if(getpar_f("evlo","f",&evlo))
   fhd[36]=evlo;
if(getpar_f("dist","f",&dist))
   fhd[50]=dist;
if(getpar_f("azi","f",&azi))
   fhd[51]=azi;
if(getpar_f("bazi","f",&bazi))
   fhd[52]=bazi;
endpar();
sprintf(chd[0],"%-8s%-16s",sname,ename);
fhd[6]=B+fhd[0]*(ihd[9]-1);        /*Set E variable*/
tr=(float *)malloc(sizeof(float)*npts);
read(0,tr,npts*sizeof(float));

write(1,fhd,70*4);  /*Write Sac Float Field*/
write(1,ihd,40*4);  /*Write Sac Int   Field*/
write(1,chd,24*8);  /*Write Sac Char. Field*/
write(1,tr,ihd[9]*4); /*Write timeseries file*/
}



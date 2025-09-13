#include<sys/file.h>
#include<fcntl.h>
#include<stdio.h>
#include <math.h>

#include <stdlib.h>
#include <string.h>
#include "sacio.h"
#include "libmseed.h"

/*Merge SAC binary */
hptime_t ms_time2hptime_int (int year, int day, int hour,
                             int min, int sec, int usec);
int read_s(FILE *in, char *string);
int parse_date(char *str_name,BTime *btime);
int split_name(char str_time[][500],char *str_name);
int split_date(char str_date[3][10],char *str_name_cp);
int my_eval(char *command);
float **matrixf( long nrh,  long nch);

int read_s(FILE *in, char *string)
{
 char dum, dummy[300];
 int ok=-1;

 for(;;)
  {ok=fscanf(in,"%s", dummy);
   if(dummy[0]=='#' && strlen(dummy)>1 && dummy[strlen(dummy)-1]=='#') {}
   else if(dummy[0]=='#') {do{ok=fscanf(in,"%c", &dum);} while(dum!='#');}
   else                   {strcpy(string, dummy); break;} }
 return  ok;   
}

int my_eval(char *command)
{
    int status;
    status=system(command);
    fprintf(stderr,"command: %s\n",command);
    if(status==-1){
    fprintf(stderr,"cannot execute command: %s\n",command);
    return -1;
    }
    return 1;
}

#define N_MAX 500000
#define N_MAX_ST 1000

#define FALSE   0
#define TRUE    1

int main( int ac, char *av[] )
{

   int i,k;
   int N_files;

   FILE *fp;

   char str[N_MAX_ST],str_list[N_MAX_ST][300],lista_file[300];

   int n_tr;
   float dt[N_MAX_ST], *tr[N_MAX_ST];

   float beg[N_MAX_ST],del;
   float *yarray;
   
   double delta;
   int nlen, nerr, max = N_MAX;
   char kname[ 300 ] ;

   int N_total;
   float *y_total;
    
   hptime_t  T1[N_MAX_ST],T2[N_MAX_ST];
   BTime *btime;
   char mdtimestr[300];
   char mdtimestr_1[300];
    
   char mdtimestr_2[300];
   char mdtimestr_3[300];
   char command[300];
   flag subseconds=1;


   char str_file[300];    
   char out_dir[300];



   char str_list_0[300]; 
   float stla,stlo,stel;     
   float cmpaz,cmpinc,t1,t2;

//    int np;
    int ntr_new,n1,n2;
 
    i=0;
       
    yarray=(float *) malloc((size_t)((N_MAX)*sizeof(float)));

    
    strcpy(str_file,av[1]);
    strcpy(str_list_0,av[1]);

    rsac1( str_file, yarray, &n_tr, &beg[0], &del, &max, &nerr, strlen( str_file ) );

    printf("n_tr: %d\n",n_tr);

    n1=atoi(av[2]);
    n2=atoi(av[3]);

     

    if(n1<0 || n1>n2 || n1>n_tr || n2>n_tr ){
    fprintf(stderr,"Time out of range\n");
     return -1;
    }



    
//salva el header del primer sismograma 
    
    int nzyear,nzjday,nzhour,nzmin,nzsec,nzmsec;
    
    getnhv("NZYEAR", &nzyear, &nerr, strlen("NZYEAR"));
    if(nerr != 0) { nzyear=0;}
//    printf("nzyear: %d\n",nzyear);


    
    getnhv("NZJDAY", &nzjday, &nerr, strlen("NZJDAY"));
    if(nerr != 0) { nzjday=0;}
//    printf("NZJDAY: %d\n",nzjday);
    
    getnhv("NZHOUR", &nzhour, &nerr, strlen("NZHOUR"));
    if(nerr != 0) { nzhour=0;}
//    printf("NZHOUR: %d\n",nzhour);
    
    getnhv("NZMIN", &nzmin, &nerr, strlen("NZMIN"));
    if(nerr != 0) { nzmin=0;}
//    printf("NZMIN: %d\n",nzmin);
    
    getnhv("NZSEC", &nzsec, &nerr, strlen("NZSEC"));
    if(nerr != 0) { nzsec=0;}
//    printf("NZSEC: %d\n",nzsec);
    
    getnhv("NZMSEC", &nzmsec, &nerr, strlen("NZMSEC"));
    if(nerr != 0) { nzmsec=0;}
//    printf("NZMSEC: %d\n",nzmsec);


    getfhv("STLA",   &stla,     &nerr, strlen("STLA"));
    if(nerr != 0) { stla=0;}
//    printf("STLA: %f\n",stla);

    getfhv("STLO",   &stlo,     &nerr, strlen("STLO"));
    if(nerr != 0) { stlo=0;}
//    printf("STLO: %f\n",stlo);

    getfhv("STEL",   &stel,     &nerr, strlen("STEL"));
    if(nerr != 0) { stel=0;}
//    printf("STEL: %f\n",stel);

    getfhv("CMPAZ", &cmpaz, &nerr, strlen("CMPAZ"));
    if(nerr != 0) { cmpaz=0;}
//    printf("CMPAZ: %f\n",cmpaz);

    
    getfhv("CMPINC", &cmpinc, &nerr, strlen("CMPINC"));
    if(nerr != 0) { cmpinc=0;}
//    printf("CMPINC: %f\n",cmpinc);

       
    int year[N_MAX_ST],jday[N_MAX_ST],hour[N_MAX_ST],min[N_MAX_ST],sec[N_MAX_ST],msec[N_MAX_ST];
    
    year[0]= nzyear;
    jday[0]=nzjday;
    hour[0]=nzhour;
    min[0]=nzmin;
    sec[0]=nzsec;
    msec[0]=nzmsec;
    
    N_total=n2-n1;    

    printf("n1: %d\n",n1);
    printf("n2: %d\n",n2);

    printf("N_total: %d\n",N_total);
                    
//comienza el llenado de los datos
           
    y_total=    (float*)malloc((size_t) ( (n_tr)*sizeof(float) ) );
//    y_total=    (float*)malloc((size_t) ( (N_total)*sizeof(float) ) );

 
   for(int k=n1;k<=n2;k++){   
//		printf("[%d] = %f\n",k,yarray[k]);
	   y_total[k-n1]=yarray[k];
   }


//   for(int k=0;k<n_tr;k++){   
//		printf("[%d] = %f\n",k,yarray[0][k]);
//	   y_total[k]=yarray[k];
//   }






   //termina llenado de datos y comienza llenado del header
    
    char str_name[200][500];
    char str_list_2[9][30];
    char kname_new[500];
    char file[300];
    int N_name;
    
/*    
    split_name(str_name,str_list_0);
    strcpy ( kname , str_list_0) ;
    strcat(kname,"_merged");

*/

    hptime_t TI,TF;


        
    TI=ms_time2hptime_int (year[0], jday[0], hour[0],min[0], sec[0], msec[0])+(hptime_t)((beg[0])*1e6)*1+(del*n1)*1e6;
    TF=TI+(del*n2)*1e6;

    btime=    (BTime*)malloc((size_t) ( sizeof(BTime) ) );
    ms_hptime2btime (TI, btime);

/*
    printf("btime[1]:%d\n",  btime->year);
    printf("btime[2]:%d\n",  btime->day );
    printf("btime[3]:%d\n",  btime->hour );
    printf("btime[4]:%d\n",  btime->min );
    printf("btime[5]:%d\n",  btime->sec  );
    printf("btime[6]:%d\n",  btime->unused);
    printf("btime[7]:%d\n",  btime->fract );
*/


    strcpy(kname,"");



    N_name=split_name(str_name,str_file);
    for(int k=0;k<N_name-2;k++){

        if(k!=2 && k!=3 && k!=4 && k!=5 )      
        sprintf(kname,"%s%s.",kname,str_name[k]); 

        if(k==2 )      
        sprintf(kname,"%s%02d.",kname,btime->hour); 

        if(k==3 )      
        sprintf(kname,"%s%02d.",kname,btime->min); 

        if(k==4 )      
        sprintf(kname,"%s%02d.",kname,btime->sec); 

        if(k==5 )      
        sprintf(kname,"%s%04d.",kname,btime->fract); 


    }

    sprintf(kname,"%s%s_cut",kname,str_name[N_name-1]); 


//    printf("kname: %s\n",kname);

    setfhv("STLA",   &stla,     &nerr, strlen("STLA"));
    setfhv("STLO",   &stlo,     &nerr, strlen("STLO"));
    setfhv("STEL",   &stel,     &nerr, strlen("STEL"));
    



    float  xdummy[1];
    int lovrok;
    
    lovrok=1;
    nzhour=btime->hour;
    nzmin=btime->min;
    nzsec=btime->sec;
    nzmsec=btime->fract;

    setnhv(  "NPTS",  &N_total, &nerr, strlen("NPTS")   );
    setlhv("LOVROK",  &lovrok , &nerr, strlen("LOVROK") );    
    setnhv("NZYEAR",  &nzyear , &nerr, strlen("NZYEAR") );   
    setnhv("NZJDAY",  &nzjday , &nerr, strlen("NZJDAY") );
    setnhv("NZHOUR",  &nzhour , &nerr, strlen("NZHOUR") );
    setnhv("NZMIN" ,  &nzmin  , &nerr, strlen("NZMIN")  );
    setnhv("NZSEC" ,  &nzsec  , &nerr, strlen("NZSEC")  );
    setnhv("NZMSEC",  &nzmsec , &nerr, strlen("NZMSEC") );
       
    setfhv("CMPAZ" ,  &cmpaz  , &nerr, strlen("CMPAZ")  );
    
    setfhv("CMPINC",  &cmpinc , &nerr, strlen("CMPINC")   );
    
//    printf("kname: %s\n",kname);    
    wsac0 ( kname, xdummy, y_total, &nerr, strlen(kname));
    
    return 1;
    
    

}



int split_name(char str_time[][500],char *str_name_cp)
{



  int k;
  char str[] ="- This, a sample string.";
  char * pch;
//  printf ("Splitting string \"%s\" into tokens:\n",str);
  pch = strtok (str_name_cp," ,.-");

  if(pch != NULL)
  strcpy(str_time[0],pch);   

//  printf("%s\n",str_time[0]);
  k=1;
  while (pch != NULL)
  {

    pch = strtok (NULL, ".");
    if(pch != NULL){
    strcpy(str_time[k],pch);   
//   printf("str_time[%d]%s\n",k,str_time[k]);

    k++;}
  }


   return k;

}



int parse_date(char *str_name_cp,BTime *btime)
{

   char str_time[6][300];
   char * pch,serial_num[5];
   char * str_name;

   int  year, jday, hour, min, sec, msec;


   str_name=(char*)malloc((size_t) ( 300*sizeof(char) ) );
   strcpy(str_name,str_name_cp);


   pch = strtok (str_name,".");
   strcpy(str_time[0],pch);
   for(int k=1;k<6;k++)
   {
      pch = strtok (NULL, ".");
      strcpy(str_time[k],pch);     
   }

   year=atoi(str_time[0]);

   jday=atoi(str_time[1]);

   hour=atoi(str_time[2]);

   min=atoi(str_time[3]);

   sec=atoi(str_time[4]);

   msec=atoi(str_time[5]);

   btime->year=year;
   btime->day=jday;
   btime->hour=hour;
   btime->min=min;
   btime->sec=sec;
   btime->unused=0.0;
   btime->fract=msec;
    return 1;

}

float **matrixf( long nrh,  long nch)
/* allocate a float matrix with subscript range m[0..nrh][0..nch] */
{
	long i, nrow=nrh+1,ncol=nch+1;
	float **m;

	/* allocate pointers to rows */
	m=(float **) malloc((size_t)((nrow)*sizeof(float*)));
	if (!m) fprintf(stderr,"allocation failure");

	/* allocate rows and set pointers to them */
	m[0]=(float *) malloc((size_t)((nrow*ncol)*sizeof(float)));
	if (!m[0]) fprintf(stderr,"allocation failure");

	for(i=1;i<=nrh;i++) m[i]=m[i-1]+ncol;

	/* return pointer to array of pointers to rows */
	return m;
}


int split_date(char str_date[3][10],char *str_name_cp)
{
    
    char * pch;
    char *str_name;
    
    str_name=(char*)malloc((size_t) (300*sizeof(char) ) );
    
    strcpy(str_name,str_name_cp);
    

    strcpy(str_date[0],pch);
    for(int k=1;k<3;k++)
    {
        pch = strtok (NULL, ".- ");
        strcpy(str_date[k],pch);
    }
    
    return 1;
    
}

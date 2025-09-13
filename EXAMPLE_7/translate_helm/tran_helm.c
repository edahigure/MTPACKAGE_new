#include"tran_helm.h"
#include"readhelm.h"
#include"util_math.h"
#include<stdlib.h>



float **fmatrix(long nrl, long nrh, long ncl, long nch)
/* allocate a float matrix with subscript range m[nrl..nrh][ncl..nch] */
{
	long i, nrow=nrh-nrl+1,ncol=nch-ncl+1;
	float **m;
   int MY_END=1;
	/* allocate pointers to rows */
	m=(float **) malloc((size_t)((nrow+MY_END)*sizeof(float*)));
	if (!m) printf("allocation failure 1 in matrix()");
	m += MY_END;
	m -= nrl;

	/* allocate rows and set pointers to them */
	m[nrl]=(float *) malloc((size_t)((nrow*ncol+MY_END)*sizeof(float)));
	if (!m[nrl]) printf("allocation failure 2 in matrix()");
	m[nrl] += MY_END;
	m[nrl] -= ncl;

	for(i=nrl+1;i<=nrh;i++) m[i]=m[i-1]+ncol;

	/* return pointer to array of pointers to rows */
	return m;
}


int main( int argc, char *argv[] )
{
   int i,j,l,N,Np,Z,k,ntr,vsize,nn,*npts;

   float  *tmp_2,*tmp_5,*dt,junk;

   char infile[50],outfile[50],line[100];
   char line_1[100],line_2[100],line_3[100],line_4[100];

   int  N_BIG;

   float *u1,*u2,*u3,*u4,*u5,*u6,*u7,*u8,*u9,*u10;
   float **u;
   float **u_cp;
   FILE *fp,*fd;

   char str[500];

   vectorc DAT;



   float *pv;

   float offset=0.0, t0=0.0, mul=1.0;

   char c_form[512];
   char form[32]= "(6e14.7)";
   int perline, cnt, left, f_width,nread;
   float time_traslation;



   strcpy( infile, argv[1] ) ;
   strcpy( outfile, argv[2] ) ;
   time_traslation=atof(argv[3]);



   npts=(int *)malloc(sizeof(int)*10);
   dt  =(float *)malloc(sizeof(float)*10);


   N_BIG=10000;
   tmp_2=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );
   tmp_5=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );

   fd=fopen(infile,"r");
   fgets(line_1,100,fd);
   sscanf(line_1,"%d",&N);
   fgets(line_2,100,fd);
   sscanf(line_2,"%s",form);
   fgets(line_3,100,fd);
   fgets(line_4,100,fd);
   sscanf(line_4,"%d %f",&vsize,&junk);
   fclose(fd);


   readhelm(infile,&ntr,npts,dt,tmp_2);    /*Open and Read Green's Func*/
   nn=npts[0];

   printf("%s\n",infile);

   DAT.zeros(nn);


   u=fmatrix(0, N_BIG, 0, ntr);
   u_cp=fmatrix(0, N_BIG, 0, ntr);

   for(int k=0;k<ntr;k++){
   for(j=0 ; j < nn ; j++){
      u[j][k]=tmp_2[j+k*nn];
      u_cp[j][k]=0;
//    printf("%e\n",u[j][k]);
   }}



   u1  =(float *)malloc(nn*sizeof(float));


   for(int k=0;k<ntr;k++){

       for(int j=0 ; j < nn ; j++){
         u1[j]=u[j][k];
       }

       for(int  j=0 ; j < nn ; j++){
         DAT[j]=u1[j];   //OJO: la transformada de fourier comienza el incide de los vectores en 1
       }

       my_fft_0( DAT,nn,1);

       for(int j=0 ; j < nn ; j++){
          DAT[j]=1.0/nn*exp(-2*pi*I*j/(nn*dt[0]) *time_traslation)*DAT[j];  //aplica un traslado de varios segundos a la señal
       }

       my_fft_0( DAT,nn,-1);

       for(int j=0 ; j < nn ; j++){
          u1[j]=DAT[j].re(); 
          u_cp[j][k]=u1[j];
       }

//    plot(nn,dt[0],u1);

   }


   for(int k=0;k<ntr;k++){
   for(j=0 ; j < nn ; j++){
      tmp_5[j+k*nn]=u_cp[j][k];
//      printf("%e\n",tmp_5[j+k*nn]);
   }}





    if( (fd=fopen( outfile, "w" ))==NULL){
        printf( "%s NOT FOUND\n", outfile ) ;
        return -1;
    }

    perline = chkform_B(form,c_form,&f_width);
//    printf("perline:%d\n",perline);

    fprintf(fd,"%s",line_1);
    fprintf(fd,"%s\n",form);
    fprintf(fd,"%s",line_3);
    fprintf(fd,"%s",line_4);
    int cont=0,  nt=npts[0];
    double temp;


    pv = tmp_5;
    for (int l=0 ; l < ntr ; l++)
    {
        cnt = nt / perline;
        left = nt % perline;

        for (int i=0;i<cnt;i++)
        {
           for (int j=0;j<perline;j++) fprintf(fd,c_form,*pv++);
           putc('\n',fd);
        }
        if(left)
        {
           for (int j=0;j<left;j++) fprintf(fd,c_form,*pv++);
           putc('\n',fd);
        }

        if ( l != (ntr - 1))
        {
           fprintf(fd,"%s",line_3);
           fprintf(fd,FORM4a,nt,dt[0],mul);
        }
    }
    fclose(fd); 


return -1;



}

void plot(int nn,float dt,float *y)
{

   FILE *fd,*fp;
   
	fd=fopen("plot.xy","w");  
	for(int j=0 ; j < nn ; j++){
		fprintf(fd,"%f %e\n", dt*j,y[j]); 
	}
   fclose(fd);
   

   fp=fopen("Plot_xy.gnu","w");
   fprintf(fp,"set terminal wxt persist title \"GnuPlot\"\n");

   fprintf(fp,"unset key\n");
   fprintf(fp,"set grid\n");
   fprintf(fp,"set pointsize .3\n");
   
   fprintf(fp,"plot \"plot.xy\" using 1:2 with lines linecolor rgb \"blue\" ");

   fclose(fp);
   system("gnuplot Plot_xy.gnu");
   system("rm Plot_xy.gnu ");
//   system("rm plot.xy");



}


int chkform_B(char *f_form,char *c_form,int *f_width)
{
   int i, cnt, not_done, found_num, num, con1, con2;
   char *px_form, *pf_form, *pn;

   px_form = x_form;
   *f_width = 0;

   for(i=0;i<32;i++) if (f_form[i] == '(') break;
   if (i == 32) {
      fprintf(stderr,"mkHelm:  Bad format, no '(', continuing...\n");
      *px_form++ = '(';
      i = 0;
   }
   else {
      *px_form++ = f_form[i];
      i++;
   }
   pf_form = &(f_form[i]);
   cnt = 32 - i;
   not_done = TRUE;
   for (i=0;i<cnt && not_done;i++) {
      
      if (isspace(*pf_form)) {
         pf_form++;
         fprintf(stderr,"mkHelm:  Avoid blanks in format\n");
      }

      else if (isdigit(*pf_form)) {
         pn = px_form;
         *px_form++ = *pf_form++;
         while(isdigit(*pf_form)) {
            *px_form++ = *pf_form++;
            i++;
         }
         *px_form = '\0';
         if ((found_num = sscanf(pn,"%d",&num)) != 1) {
            fprintf(stderr,"mkHelm:  unknown format error\n");
            exit(-1);
         }
      }

      else switch (*pf_form) {
         case 'e':
         case 'E':
            *px_form++ = *pf_form++;
            if ((sscanf(pf_form,"%d.%d",&con1,&con2)) != 2)
            {
               fprintf(stderr,"mkHelm:  e-format error\n");
               exit(-1);
            }
            if (con1 < con2 + 7)
            {
               fprintf(stderr,"mkHelm:  e-format error\n");
               exit(-1);
            }
            sprintf(c_form,"%%%d.%de%c",con1,con2,'\0');
            sprintf(px_form,"%d.%d)%c",con1,con2,'\0');
            not_done = FALSE;
            break;
         
         case 'f':
         case 'F':
            *px_form++ = *pf_form++;
            if ((sscanf(pf_form,"%d.%d",&con1,&con2)) != 2)
            {
               fprintf(stderr,"mkHelm:  f-format error\n");
               exit(-1);
            }
            if (con1 < con2 + 3)
            {
               fprintf(stderr,"mkHelm:  f-format error\n");
               exit(-1);
            }
            sprintf(c_form,"%%%d.%df%c",con1,con2,'\0');
            sprintf(px_form,"%d.%d)%c",con1,con2,'\0');
	    *f_width = con1;
            not_done = FALSE;
            break;

         case 'g':
         case 'G':
            *px_form++ = *pf_form++;
            if ((sscanf(pf_form,"%d.%d",&con1,&con2)) != 2)
            {
               fprintf(stderr,"mkHelm:  g-format error\n");
               exit(-1);
            }
            if (con1 < con2 + 3)
            {
               fprintf(stderr,"mkHelm:  g-format error\n");
               exit(-1);
            }
            sprintf(c_form,"%%%d.%dg%c",con1,con2,'\0');
            sprintf(px_form,"%d.%d)%c",con1,con2,'\0');
            not_done = FALSE;
            break;
         
         default:
            if (found_num) {
               fprintf(stderr,"mkHelm:  unknown format error\n");
               exit(-1);
            }
            fprintf(stderr,"mkHelm:  Bad characters in format continuing...\n");
            pf_form++;
            i++;
            break;
         }
   }
   not_done = FALSE;
   for(i=0;i<32;i++) {
      if (f_form[i] == ')') break;
      if (f_form[i] == '\0') not_done = TRUE;
   }
   if (i == 32 || not_done)
      fprintf(stderr,"mkHelm:  Bad format, no ')', continuing...\n");
   for (i=0;i<32;i++) f_form[i] = x_form[i];
   if (found_num) return(num);
   return(1);
}













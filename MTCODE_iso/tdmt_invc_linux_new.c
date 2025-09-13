/* Moment Tensor Inversion */
/* Uses previously determined Green's functions in D. Helmbergers format*/

#include<string.h>

#include"tdmt_invb.h"
#include"readhelm.h"

void gaussj();
int correlate(),fclose();
void minvdbl();
void m0dcf_();
void fitcheck();
void mt_plot();

FILE *fopen(), *par,*fd, *fd1, *fd2, *fd3, *out;

float u_tangential(double strike,double dip, double slip,double Az,double g1,double g2);
float u_radial(double strike,double dip, double slip,double Az,double g3,double g4,double g5,double g9);
float u_vert(double strike,double dip, double slip,double Az,double g6,double g7,double g8,double g10);

void fitting_error(float dip,float  slip,float strike,int *nsta,float **fit_err);
float **fmatrix(long nrl, long nrh, long ncl, long nch);
float* linearSystem_A(float **row,float *B_cp,int nc);
float* linearSystem_B(float **B,float *b,int nc);
void print_M(float **B, int N);
void save_data(float dip,float  slip,float strike,char *file_save);
char * newstr(int N);
void aux_plane(float dip,float slip,float strike,float *aux);
char * newstr(int N)
{
  return (char*) malloc((N)*sizeof(char) );
}




#define NSTAMAX 50
void main(void)
{
    float dip,slip,strike,**fit_err_0,**fit_err_1,**fit_err_2,**fit_err_3,**fit_err_dip,**fit_err_slip,**fit_err_strike;
    float *vec_fit_err;
    float vec_ATe[3];
    float vec_theta[3];
    float delta_angle;
    float **matrix_A;
    float **matrix_AT;
    float **matrix_ATA;
    float **row;
    float **matrix_inv_ATA;
    float *vec_B;
    float *vec_x1;
    float *vec_x2;
    float *vec_x3;
    float sum;
    float dip_min,slip_min,strike_min;
    float min=100000000;
    float min_err=10000000;
    float suma;
    float N_dip;
    float N_slip;
    float N_strike;
    char *file_save;
    float aux[3];

    file_save= newstr(100);
 
    strcpy(file_save,"data_results.out");

    

    int nsta,cont;


    delta_angle=.000001;


    matrix_ATA    =fmatrix(0,3, 0, 3);
    matrix_inv_ATA=fmatrix(0,3, 0, 3);

    row=fmatrix(1,3, 1, 3);
    vec_B=(float *)malloc(sizeof(float)*3);
    vec_x1=(float *)malloc(sizeof(float)*3);
    vec_x2=(float *)malloc(sizeof(float)*3);
    vec_x3=(float *)malloc(sizeof(float)*3);

    fit_err_0=fmatrix(0,NSTAMAX, 0, 3);
    fit_err_1=fmatrix(0,NSTAMAX, 0, 3);
    fit_err_2=fmatrix(0,NSTAMAX, 0, 3);
    fit_err_3=fmatrix(0,NSTAMAX, 0, 3);

    fit_err_dip=fmatrix(0,NSTAMAX, 0, 3);
    fit_err_slip=fmatrix(0,NSTAMAX, 0, 3);
    fit_err_strike=fmatrix(0,NSTAMAX, 0, 3);


    fprintf(stderr,"Here Ok\n");


    dip=86.0*PI/180.0;
    slip=172.0*PI/180.0;
    strike=312.0*PI/180.0;
//    fitting_error( dip,slip,strike, &nsta,fit_err_0);

//    return  ;


    N_dip=3;
    N_slip=3;
    N_strike=3;


    strike=0.0*PI/180.0;
    for(int i=0;i<N_strike;i++){
    slip=0.0*PI/180.0;
    for(int j=0;j<N_slip;j++){
    dip=0.0*PI/180.0;
    for(int k=0;k<N_dip;k++){

    fitting_error( dip,slip,strike, &nsta,fit_err_0);

   

    suma=0;
    for(int ii=0;ii<3;ii++){
    for(int jj=0;jj<nsta*3;jj++){
    suma=suma+pow(fit_err_0[jj][ii],2);
    }}

    if( suma < min_err )
    {

        dip_min=dip;
        slip_min=slip;
        strike_min=strike;

        fprintf(stderr," dip = %f\n",dip);       
        fprintf(stderr," slip = %f\n",slip);
        fprintf(stderr," strike = %f\n",strike);


        fprintf(stderr," suma(%d,%d,%d)=%f\n",k,j,i,suma);
        min_err=suma;
    }



      dip=dip+PI/(2.0*(float)N_dip);

    }
      slip=slip+PI/N_slip;
    }

      strike=strike+2*PI/N_strike;
    }


    dip=dip_min;
    slip=slip_min;
    strike=strike_min;


    dip=86.0*PI/180.0;
    slip=172.0*PI/180.0;
    strike=312.0*PI/180.0;


    fprintf(stderr,"final dip = %f\n",dip);       
    fprintf(stderr,"final slip = %f\n",slip);
    fprintf(stderr,"final strike = %f\n",strike);



    for(int iter=1;iter<=50;iter++){  ///Begin Iteration cicle


    fitting_error( dip,slip,strike, &nsta,fit_err_0);


    suma=0;
    for(int i=0;i<3;i++){
    for(int j=0;j<nsta*3;j++){
    suma=suma+pow(fit_err_0[j][i],2);
    }}
    fprintf(stderr,"suma=%f\n",suma);




    matrix_A=fmatrix(0,nsta*9, 0, 3);
    matrix_AT=fmatrix( 0, 3,0,nsta*9);
    vec_fit_err=(float *)malloc(sizeof(float)*nsta*9);

    for(int i=0;i<nsta*3;i++){
    for(int j=0;j<3;j++){
      matrix_A[i][j]=0.0;
//      fprintf(stderr,"matrix_A[%d][%d] : %f\n",i,j,matrix_A[i][j]);

    }}


    fitting_error( dip+delta_angle,slip,strike, &nsta,fit_err_1);
    fitting_error( dip,slip+delta_angle,strike, &nsta,fit_err_2);
    fitting_error( dip,slip,strike+delta_angle, &nsta,fit_err_3);

//    fprintf(stderr,"nsta: %d\n",nsta);

    cont=0;
    for(int i=0;i<nsta;i++)
    {         
        fit_err_dip[i][0]=(fit_err_1[i][0]-fit_err_0[i][0])/delta_angle;
        fit_err_dip[i][1]=(fit_err_1[i][1]-fit_err_0[i][1])/delta_angle;
        fit_err_dip[i][2]=(fit_err_1[i][2]-fit_err_0[i][2])/delta_angle;       

        fit_err_slip[i][0]=(fit_err_2[i][0]-fit_err_0[i][0])/delta_angle;
        fit_err_slip[i][1]=(fit_err_2[i][1]-fit_err_0[i][1])/delta_angle;
        fit_err_slip[i][2]=(fit_err_2[i][2]-fit_err_0[i][2])/delta_angle;       

        fit_err_strike[i][0]=(fit_err_3[i][0]-fit_err_0[i][0])/delta_angle;
        fit_err_strike[i][1]=(fit_err_3[i][1]-fit_err_0[i][1])/delta_angle;
        fit_err_strike[i][2]=(fit_err_3[i][2]-fit_err_0[i][2])/delta_angle;       

        vec_fit_err[cont]  =fit_err_0[i][0];
        vec_fit_err[cont+1]=fit_err_0[i][1];
        vec_fit_err[cont+2]=fit_err_0[i][2];

//the index of matrix A[i][j] the i goes 3 per station, the first is the tangential, then the radial, and last the z
        matrix_A[cont][0]  =fit_err_dip[i][0];
        matrix_A[cont+1][0]=fit_err_dip[i][1];
        matrix_A[cont+2][0]=fit_err_dip[i][2];
                                                     
        matrix_A[cont][1]  =fit_err_slip[i][0];
        matrix_A[cont+1][1]=fit_err_slip[i][1];
        matrix_A[cont+2][1]=fit_err_slip[i][2];
   
        matrix_A[cont][2]  =fit_err_strike[i][0];
        matrix_A[cont+1][2]=fit_err_strike[i][1];
        matrix_A[cont+2][2]=fit_err_strike[i][2];
        cont=cont+3;

//        fprintf(stderr,"%d\n",cont);


    fprintf(stderr,"ind[%d] err_dip_1: %e err_dip_2: %e err_dip_3: %e \n",i,fit_err_dip[i][0],fit_err_dip[i][1],fit_err_dip[i][2]);
    fprintf(stderr,"ind[%d] err_dip_1: %e err_dip_2: %e err_dip_3: %e \n",i,fit_err_slip[i][0],fit_err_slip[i][1],fit_err_slip[i][2]);
    fprintf(stderr,"ind[%d] err_dip_1: %e err_dip_2: %e err_dip_3: %e \n",i,fit_err_strike[i][0],fit_err_strike[i][1],fit_err_strike[i][2]);

    fprintf(stderr,"ind[%d] err_1: %e err_2: %e err_3: %e \n",i,fit_err_0[i][0],fit_err_0[i][1],fit_err_0[i][2]);
    fprintf(stderr,"ind[%d] err_1: %e err_2: %e err_3: %e \n",i,fit_err_1[i][0],fit_err_1[i][1],fit_err_1[i][2]);
    fprintf(stderr,"ind[%d] err_1: %e err_2: %e err_3: %e \n",i,fit_err_dip[i][0],fit_err_dip[i][1],fit_err_dip[i][2]);
    }




//    for(int i=0;i<nsta*3;i++){
//      fprintf(stderr,"vec_fit_err[%d] : %f\n",i,vec_fit_err[i]);
//    }

    for(int i=0;i<nsta*3;i++){
    for(int j=0;j<3;j++){

      matrix_AT[j][i]=matrix_A[i][j];
//      fprintf(stderr,"matrix_AT[%d][%d] : %f\n",i,j,matrix_AT[j][i]);

    }}


    float suma;
    for(int i=0;i<3;i++){
    for(int j=0;j<3;j++){

      suma=0;
      for(int k=0;k<nsta*3;k++){
      suma=suma+matrix_AT[i][k]*matrix_A[k][j];
      }
      matrix_ATA[i][j]=suma;

    }}

    for(int i=0;i<3;i++){
    for(int j=0;j<3;j++){

      fprintf(stderr,"matrix_ATA(%d,%d) = %f\n",i+1,j+1,matrix_ATA[i][j]);

    }}

    
    for(int i=0;i<3;i++){
    suma=0;
    for(int k=0;k<nsta*3;k++){
      suma=suma+matrix_AT[i][k]*vec_fit_err[k];
    }
    vec_ATe[i]=suma;
    fprintf(stderr,"vec_ATe(%d) = %e\n",i+1,vec_ATe[i]);
    }



    for(int i=0;i<3;i++){
       suma=0.0;
       for(int j=0;j<3;j++){
//      fprintf(stderr,"matrix_ATA[%d][%d] : %f\n",i,j,matrix_ATA[i][j]);
       row[i+1][j+1] =  matrix_ATA[i][j];


//      fprintf(stderr,"suma[%d] : %f\n",i,suma);
      
//         suma=suma+matrix_ATA[i][j]*vec_ATe[j];

       }
//      vec_theta[i]=suma;
//      fprintf(stderr,"vec_theta[%d] : %f\n",i,vec_theta[i]);
    }


    vec_B[0]=1;
    vec_B[1]=0;
    vec_B[2]=0;

    vec_x1=linearSystem_A(matrix_ATA,vec_B,3);
    fprintf(stderr,"%f %f %f\n",vec_x1[0], vec_x1[1],vec_x1[2]);


    vec_B[0]=0;
    vec_B[1]=1;
    vec_B[2]=0;

    vec_x2=linearSystem_A(matrix_ATA,vec_B,3);
    fprintf(stderr,"%f %f %f\n", vec_x2[0],vec_x2[1],vec_x2[2]);


    vec_B[0]=0;
    vec_B[1]=0;
    vec_B[2]=1;

    vec_x3=linearSystem_A(matrix_ATA,vec_B,3);
    fprintf(stderr,"%f %f %f\n", vec_x3[0],vec_x3[1],vec_x3[2]);



  

    matrix_inv_ATA[0][0]=vec_x1[0];
    matrix_inv_ATA[0][1]=vec_x1[1];
    matrix_inv_ATA[0][2]=vec_x1[2];

    matrix_inv_ATA[1][0]=vec_x2[0];
    matrix_inv_ATA[1][1]=vec_x2[1];
    matrix_inv_ATA[1][2]=vec_x2[2];

    matrix_inv_ATA[2][0]=vec_x3[0];
    matrix_inv_ATA[2][1]=vec_x3[1];
    matrix_inv_ATA[2][2]=vec_x3[2];




    for(int i=0;i<3;i++){
       suma=0;    
       for(int k=0;k<3;k++){
       suma= suma+  matrix_inv_ATA[i][k]*vec_ATe[k];
       }

       vec_theta[i]=suma;
//       fprintf(stderr,"vec_ATe: %f\n",vec_theta[i]);
    }

    dip=dip-vec_theta[0];
    slip=slip-vec_theta[1];
    strike=strike-vec_theta[2];  

    fprintf(stderr,"dip: %f\n",dip*180/PI);
    fprintf(stderr,"slip: %f\n",slip*180/PI);      
    fprintf(stderr,"strike: %f\n",strike*180/PI);            

    
    if(sqrt(pow(vec_theta[0],2)+pow(vec_theta[1],2)+pow(vec_theta[2],2))<min)
    {
       dip_min=dip;
       slip_min=slip;
       strike_min=strike;
       min= sqrt(pow(vec_theta[0],2)+pow(vec_theta[1],2)+pow(vec_theta[2],2));
    }


    }  ///End Iteration cicle

    fprintf(stderr,"min: %f\n",min);
    fprintf(stderr,"dip_min: %f\n",dip_min*180/PI);
    fprintf(stderr,"slip_min: %f\n",slip_min*180/PI);      
    fprintf(stderr,"strike_min: %f\n",strike_min*180/PI);            

    save_data(dip_min,slip_min,strike_min,file_save);
    aux_plane(dip_min,slip_min,strike_min,aux);
     

    return;
    

}

void fitting_error(float dip,float  slip,float strike,int *nsta_cp,float **fit_err)
{
    int i,j,l,N,Np,Z,k,ntr,nsta,vsize,nn,*npts,wflag=0;
    int cnt1, cnt2, cnt3, np2,QUAL,plotflag,WCNT;
    float *W, *tmpp,*tmp,*dt, cormax, mindist, dist,E,VR,junk;
    double **AIV,**AJ, **B;
    struct MOMENT M;
    struct DATA *ss;
    struct GREEN *gg;
    char infile[50],line[50];
 /**Variables needed for implementation of R Urhammers MT decomposition**/
 /**Algorythms**/
    char d_axis[3];
    int d_mtrep;
    double d_mf[6],d_mt[3][3],d_d[3],d_v[3][3],d_miso[3][3],d_mdc[3][3],
    d_mclvd[3][3],d_m0,d_mw,d_plunge[3],d_azimuth[3],d_strike[3],
    d_slip[3],d_dip[3],d_pcdc,d_pcclvd,d_pciso;
    float gfscale=1.0e+20; /*Dyne cm*/
 /**************/
    float Mo, Mw, Strike, Rake, Dip, Pdc, Piso, Pclvd;
    float St2, Rk2, Dp2;
    int isoflag=M.isoflag=5;

    float depth;

    par=fopen("mt_inv.in","r");
    out=fopen("mt_inv_redi.out","a");

    if(fscanf(par,"%d %f %d %d\n",&nsta,&depth,&wflag,&plotflag)==0){}// fprintf(stderr,"fscanf read 0\n");

    *nsta_cp=nsta;

    npts=(int *)malloc(sizeof(int)*10);
    dt  =(float *)malloc(sizeof(float)*10);

    ss=(struct DATA *)malloc(sizeof(struct DATA)*(2*nsta));
    gg=(struct GREEN *)malloc(sizeof(struct GREEN)*(2*nsta));


    mindist=100000.0;
    WCNT=0;


    for(i=0 ; i < nsta ; i++)
    {
       if(fscanf(par,"%s %f %f %d %d\n",infile,&dist,&(ss[i].azi),&Z,&Np)==0 ) {
//      fprintf(stderr,"fscanf read 0 at nsta: %d\n",i);
       }



       WCNT += Np;
       strcpy(ss[i].name,infile);
       ss[i].azi *= PI/180.0;
       fd=fopen(infile,"r");


       if(fgets(line,sizeof(line),fd)==0){
      // fprintf(stderr,"fgets  0 at nsta: %d\n",i); 
       }
       sscanf(line,"%d",&N);



       if(fgets(line,sizeof(line),fd)==0){
// fprintf(stderr,"fgets  0 at nsta: %d\n",i); 
       }
       if(fgets(line,sizeof(line),fd)==0){ 
//       fprintf(stderr,"fgets  0 at nsta: %d\n",i);
       }
       if(fgets(line,sizeof(line),fd)==0){ 
//  fprintf(stderr,"fgets  0 at nsta: %d\n",i);
       }
       sscanf(line,"%d %f",&vsize,&junk);
       fclose(fd);



       tmp=(float *)malloc(3*vsize*sizeof(float));

       readhelm(infile,&ntr,npts,dt,tmp);      /*Open and Read Seismograms*/
       nn=npts[0];

       if(mindist > dist) mindist = dist;
       ss[i].dist=dist;
       ss[i].np=nn;
       ss[i].dt=dt[0];
       ss[i].nn=Np;
       ss[i].zz=Z;


/*Allocate data structure arrays*/
       ss[i].t=(float *)malloc(sizeof(float)*vsize*2);
       ss[i].r=(float *)malloc(sizeof(float)*vsize*2);
       ss[i].z=(float *)malloc(sizeof(float)*vsize*2);

       for(j=0 ; j < nn ; j++)
       {
          ss[i].t[j]=tmp[j];
          ss[i].r[j]=tmp[j + nn];
          ss[i].z[j]=tmp[j + 2*nn];
       }
       free(tmp);
    }



   /*Allocate Memory for Station Weights*/
    WCNT *= 3;
    W=(float *)malloc(sizeof(float)*WCNT);
         for(j=0; j < WCNT ; j++)
             W[j]=1.0;




    for(i=0 ; i < nsta ; i++)
    {
       if(fscanf(par,"%s %d %d\n",infile,&Z,&Np)==0){
// fprintf(stderr,"fscanf  0\n");
}
       fd=fopen(infile,"r");
       if(fgets(line,sizeof(line),fd)==0) {
//fprintf(stderr,"fgets  0\n");
}
       sscanf(line,"%d",&N);
       if(fgets(line,sizeof(line),fd)==0) {
//fprintf(stderr,"fgets  0\n");
}
       if(fgets(line,sizeof(line),fd)==0) {
//fprintf(stderr,"fgets  0\n");
}
       if(fgets(line,sizeof(line),fd)==0) {
//fprintf(stderr,"fgets  0\n");
}
       sscanf(line,"%d %f",&vsize,&junk);
       fclose(fd);


       tmp=(float *)malloc(8*vsize*sizeof(float));



       readhelm(infile,&ntr,npts,dt,tmp);    /*Open and Read Green's Func*/
       nn=npts[0];

       gg[i].np=nn;
       gg[i].dt=dt[0];
       gg[i].nn=Np;
       gg[i].zz=Z;

   /*Allocate Greens Function structure arrays*/
       gg[i].u1=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u2=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u3=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u4=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u5=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u6=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u7=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u8=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u9=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u10=(float *)malloc(sizeof(float)*vsize*2);

       for(j=0 ; j < nn ; j++)
       {
          gg[i].u1[j]=tmp[j];
          gg[i].u2[j]=tmp[j + nn];
          gg[i].u3[j]=tmp[j + 2*nn];
          gg[i].u4[j]=tmp[j + 3*nn];
          gg[i].u5[j]=tmp[j + 4*nn];
          gg[i].u6[j]=tmp[j + 5*nn] * (-1.0);/*Note the vertical GF's           are*/ 
          gg[i].u7[j]=tmp[j + 6*nn] * (-1.0);/*flipped in earqt1.f and TW's*/
          gg[i].u8[j]=tmp[j + 7*nn] * (-1.0);/* Blackbox.f DVH conv.           z + down*/
          if(isoflag==6)
          {
             gg[i].u9[j]=tmp[j + 8*nn];           /*Radial   exp*/
             gg[i].u10[j]=tmp[j + 9*nn];          /*Vertical exp note polarity*/
          }
          if(isoflag==5)
          {
             gg[i].u9[j]=0.0;
             gg[i].u10[j]=0.0;
          }
       }
       free(tmp);
    }

   /* Cross-Correlation to obtain zero shift*/
    for(i=0; i < nsta; i++)
    {
       N =ss[i].np;
       Np=ss[i].nn;
       Z =ss[i].zz;
       np2 = (int)(log10((float)N)/log10(2.0) + 0.5);
       np2=2<<(np2-1);
       if(Z == 0){
          ss[i].zz=correlate(ss,gg,i,np2);/*Compute cross-correlation*/
                                       /*Return zshift for largest cor.*/
       }
    }



/*Construct distance 1/R weighting*/
    if(wflag==1 && (nsta >= 1))
    {
//       fprintf(stderr,"Station Information\n");
//       fprintf(out,"Station Information\n");
       l=0;
       for(i=0; i < nsta; i++)
       {
          cormax = ss[i].dist / mindist;
//               fprintf(stderr,"Station(%d): %s  R=%.1fkm  AZI=%.1f  W=%.3f  Zcor=%d\n", i, ss[i].name,ss[i].dist,ss[i].azi*180.0/PI,cormax,ss[i].zz);
//               fprintf(out,"Station(%d): %s  R=%.1fkm  AZI=%.1f  W=%.3f  Zcor=%d\n", i, ss[i].name,ss[i].dist,ss[i].azi*180.0/PI,cormax,ss[i].zz);
          N = ss[i].nn;
          for(j=0; j < 3*N; j++)
          W[l++]=cormax;

       }
    }


    fclose(par);
    fclose(out);
    

   
    float sum_1[nsta],sum_2[nsta],sum_3[nsta];

    float norm_dat_1[nsta],norm_dat_2[nsta],norm_dat_3[nsta];
    float norm_syn_1[nsta],norm_syn_2[nsta],norm_syn_3[nsta];

    float err[nsta][3];

    float u_t_0,u_r_0,u_z_0,u_t_1,u_r_1,u_z_1;
    char *str_1;
    char *str_2;
    char *str_3;


    char *str_4;
    char *str_5;
    char *str_6;


    FILE *fd_1,*fd_2,*fd_3;
    FILE *fd_4,*fd_5,*fd_6;
    
    str_1=(char*) malloc( 100*sizeof(char));
    str_2=(char*) malloc( 100*sizeof(char));
    str_3=(char*) malloc( 100*sizeof(char));


    str_4=(char*) malloc( 100*sizeof(char));
    str_5=(char*) malloc( 100*sizeof(char));
    str_6=(char*) malloc( 100*sizeof(char));


    cnt1=cnt2=cnt3=0;
    for(i=0; i < nsta; i++)
    {


       sprintf(str_1,"file_%d_R",i);
//       fprintf(stderr,"%s\n", str_1);



       sprintf(str_2,"file_%d_T",i);
//       fprintf(stderr,"%s\n", str_2);

       sprintf(str_3,"file_%d_Z",i);
//       fprintf(stderr,"%s\n", str_3);



       sprintf(str_4,"file_obs_%d_R",i);
//       fprintf(stderr,"%s\n", str_1);

       sprintf(str_5,"file_obs_%d_T",i);
//       fprintf(stderr,"%s\n", str_2);

       sprintf(str_6,"file_obs_%d_Z",i);



  
       Np=ss[i].nn;
       Z =gg[i].zz;

 //         fprintf(stderr,"Np: %d \n",Np);

       cnt1=cnt2 = cnt3;
       cnt2 += Np;
       cnt3 += 2*Np;


       sum_1[i]=0;
       sum_2[i]=0;
       sum_3[i]=0;

       norm_dat_1[i]=0;
       norm_dat_2[i]=0;
       norm_dat_3[i]=0;

       norm_syn_1[i]=0;
       norm_syn_2[i]=0;
       norm_syn_3[i]=0;

       fd_1=fopen(str_1,"w");
       fd_2=fopen(str_2,"w");
       fd_3=fopen(str_3,"w");


       fd_4=fopen(str_4,"w");
       fd_5=fopen(str_5,"w");
       fd_6=fopen(str_6,"w");


       for(j=Z; j < Z+Np-1; j++)                 /*Index over time*/
       {
          u_t_0=u_tangential(strike, dip, slip, ss[i].azi, gg[i].u1[j],gg[i].u2[j]);
          u_r_0=u_radial(strike, dip, slip, ss[i].azi, gg[i].u3[j],gg[i].u4[j],gg[i].u5[j],gg[i].u9[j]);
          u_z_0=u_vert(strike, dip, slip, ss[i].azi, gg[i].u6[j],gg[i].u7[j],gg[i].u8[j],gg[i].u10[j]);




          u_t_1=u_tangential(strike, dip, slip, ss[i].azi, gg[i].u1[j+1],gg[i].u2[j+1]);
          u_r_1=u_radial(strike, dip, slip, ss[i].azi, gg[i].u3[j+1],gg[i].u4[j+1],gg[i].u5[j+1],gg[i].u9[j+1]);
          u_z_1=u_vert(strike, dip, slip, ss[i].azi, gg[i].u6[j+1],gg[i].u7[j+1],gg[i].u8[j+1],gg[i].u10[j+1]);


//          fprintf(stderr,"sum: %e dt: %f  u_t: %e u_r: %e u_z: %e\n",sum_1,dt[0],u_t,u_r,u_z);
          sum_1[i]=sum_1[i]+0.5*(ss[i].t[j]*u_t_0+ss[i].t[j+1]*u_t_1);
          sum_2[i]=sum_2[i]+0.5*(ss[i].r[j]*u_r_0+ss[i].r[j+1]*u_r_1);
          sum_3[i]=sum_3[i]+0.5*(ss[i].z[j]*u_z_0+ss[i].z[j+1]*u_z_1);


          norm_dat_1[i]=norm_dat_1[i]+0.5*(pow(ss[i].t[j],2)+pow(ss[i].t[j+1],2) );
          norm_dat_2[i]=norm_dat_2[i]+0.5*(pow(ss[i].r[j],2)+pow(ss[i].r[j+1],2) );
          norm_dat_3[i]=norm_dat_3[i]+0.5*(pow(ss[i].z[j],2)+pow(ss[i].z[j+1],2) );

          norm_syn_1[i]=norm_syn_1[i]+0.5*(pow(u_t_0,2)+pow(u_t_1,2));
          norm_syn_2[i]=norm_syn_2[i]+0.5*(pow(u_r_0,2)+pow(u_r_1,2));
          norm_syn_3[i]=norm_syn_3[i]+0.5*(pow(u_z_0,2)+pow(u_z_1,2));


       }




       norm_dat_1[i]=sqrt(norm_dat_1[i]);
       norm_dat_2[i]=sqrt(norm_dat_2[i]);
       norm_dat_3[i]=sqrt(norm_dat_3[i]);

       norm_syn_1[i]=sqrt(norm_syn_1[i]);
       norm_syn_2[i]=sqrt(norm_syn_2[i]);
       norm_syn_3[i]=sqrt(norm_syn_3[i]);



       for(j=Z; j < Z+Np-1; j++)                 /*Index over time*/
       {
          

          u_t_0=u_tangential(strike, dip, slip, ss[i].azi, gg[i].u1[j],gg[i].u2[j]);
          u_r_0=u_radial(strike, dip, slip, ss[i].azi, gg[i].u3[j],gg[i].u4[j],gg[i].u5[j],gg[i].u9[j]);
          u_z_0=u_vert(strike, dip, slip, ss[i].azi, gg[i].u6[j],gg[i].u7[j],gg[i].u8[j],gg[i].u10[j]);

          fprintf(fd_1,"%e\n",u_r_0/norm_syn_2[i]);
          fprintf(fd_2,"%e\n",u_t_0/norm_syn_1[i]);
          fprintf(fd_3,"%e\n",u_z_0/norm_syn_3[i]);


          fprintf(fd_4,"%e\n",ss[i].r[j]/norm_dat_2[i]);
          fprintf(fd_5,"%e\n",ss[i].t[j]/norm_dat_1[i]);
          fprintf(fd_6,"%e\n",ss[i].z[j]/norm_dat_3[i]);

       }

       fclose(fd_1);
       fclose(fd_2);
       fclose(fd_3);


       fclose(fd_4);
       fclose(fd_5);
       fclose(fd_6);


       fit_err[i][0]=1-sum_1[i]/(norm_dat_1[i]*norm_syn_1[i]);
       fit_err[i][1]=1-sum_2[i]/(norm_dat_2[i]*norm_syn_2[i]);
       fit_err[i][2]=1-sum_3[i]/(norm_dat_3[i]*norm_syn_3[i]);

    }       
    free(ss);
    free(gg);
    free(W);

    return ;
}




float u_tangential(double strike,double dip, double slip,double Az,double g1,double g2)
{

     double y,mxx,myy,mxy,mxz,myz,mzz,M0=1;

     mxx=-M0*(sin(dip)*cos(slip)*sin(2*strike)+sin(2*dip)*sin(slip)*pow(sin(strike),2) );
     myy= M0*(sin(dip)*cos(slip)*sin(2*strike)-sin(2*dip)*sin(slip)*pow(cos(strike),2) );
     mxy= M0*(sin(dip)*cos(slip)*cos(2*strike)+0.5*sin(2*dip)*sin(slip)*sin(2*strike) );
     mxz=-M0*(cos(dip)*cos(slip)*cos(strike)+cos(2*dip)*sin(slip)*sin(strike) );
     myz=-M0*(cos(dip)*cos(slip)*sin(strike)-cos(2*dip)*sin(slip)*cos(strike) );

     mxx=-mxx;
     mxy=-mxy;
     mxz=-mxz;
     myy=-myy;
     myz=-myz;
     mzz=-mzz;


     y= (mxx*0.5*g1*sin(2*Az)- myy*0.5*g1*sin(2*Az)- mxy*g1*cos(2*Az)- mxz*g2*sin(Az)+ myz*g2*cos(Az));

     return y;

}


float u_radial(double strike,double dip, double slip,double Az,double g3,double g4,double g5,double g9)
{

     double y,mxx,myy,mxy,mxz,myz,mzz,M0=1;


     mxx=-M0*(sin(dip)*cos(slip)*sin(2*strike)+sin(2*dip)*sin(slip)*pow(sin(strike),2) );
     myy=M0*(sin(dip)*cos(slip)*sin(2*strike)-sin(2*dip)*sin(slip)*pow(cos(strike),2) );
     mzz=M0*sin(2*dip)*sin(slip);
     mxy=M0*(sin(dip)*cos(slip)*cos(2*strike)+0.5*sin(2*dip)*sin(slip)*sin(2*strike) );
     mxz=-M0*(cos(dip)*cos(slip)*cos(strike)+cos(2*dip)*sin(slip)*sin(strike) );
     myz=-M0*(cos(dip)*cos(slip)*sin(strike)-cos(2*dip)*sin(slip)*cos(strike) );

     mxx=-mxx;
     mxy=-mxy;
     mxz=-mxz;
     myy=-myy;
     myz=-myz;
     mzz=-mzz;


   y = (mxx*0.166667*g5
		 - mxx*0.5*g3*cos(2*Az) 
		 + mxx*0.3333*g9
	         + myy*0.166667*g5
		 + myy*0.5*g3*cos(2*Az) 
		 + myy*0.3333*g9
 	         + mzz*0.3333*g9
            - mzz*0.3333*g5
		 - mxy*g3*sin(2*Az)
		 + mxz*g4*cos(Az)
		 + myz*g4*sin(Az));
    return y;

}


float u_vert(double strike,double dip, double slip,double Az,double g6,double g7,double g8,double g10)
{

     double y,mxx,myy,mxy,mxz,myz,mzz,M0=1;

     mxx=-M0*(sin(dip)*cos(slip)*sin(2*strike)+sin(2*dip)*sin(slip)*pow(sin(strike),2) );
     myy=M0*(sin(dip)*cos(slip)*sin(2*strike)-sin(2*dip)*sin(slip)*pow(cos(strike),2) );
     mzz=M0*sin(2*dip)*sin(slip);
     mxy=M0*(sin(dip)*cos(slip)*cos(2*strike)+0.5*sin(2*dip)*sin(slip)*sin(2*strike) );
     mxz=-M0*(cos(dip)*cos(slip)*cos(strike)+cos(2*dip)*sin(slip)*sin(strike) );
     myz=-M0*(cos(dip)*cos(slip)*sin(strike)-cos(2*dip)*sin(slip)*cos(strike) );

     mxx=-mxx;
     mxy=-mxy;
     mxz=-mxz;
     myy=-myy;
     myz=-myz;
     mzz=-mzz;


     y=(mxx*0.166667*g8
		 - mxx*0.5*g6*cos(2*Az) 
		 + mxx*0.3333*g10
       + myy*0.166667*g8
		 + myy*0.5*g6*cos(2*Az) 
		 + myy*0.3333*g10
       + mzz*0.3333*g10
       - mzz*0.3333*g8
		 - mxy*g6*sin(2*Az)
		 + mxz*g7*cos(Az)
		 + myz*g7*sin(Az));


    return y;

}


float **fmatrix(long nrl, long nrh, long ncl, long nch)
/* allocate a float matrix with subscript range m[nrl..nrh][ncl..nch] */
{
	long i, nrow=nrh-nrl+1,ncol=nch-ncl+1;
	float **m;
   int NR_END=1;
	/* allocate pointers to rows */
	m=(float **) malloc((size_t)((nrow+NR_END)*sizeof(float*)));
	if (!m) printf("allocation failure 1 in matrix()");
	m += NR_END;
	m -= nrl;

	/* allocate rows and set pointers to them */
	m[nrl]=(float *) malloc((size_t)((nrow*ncol+NR_END)*sizeof(float)));
	if (!m[nrl]) printf("allocation failure 2 in matrix()");
	m[nrl] += NR_END;
	m[nrl] -= ncl;

	for(i=nrl+1;i<=nrh;i++) m[i]=m[i-1]+ncol;

	/* return pointer to array of pointers to rows */
	return m;
}






float * linearSystem_A(float **A_cp,float *B_cp,int nc)
{
   float **A,*B,*X,S;
   int I,J,K,N;

    A=fmatrix(1,nc, 1, nc);
    B=(float *)malloc(sizeof(float)*(nc+1));
    X=(float *)malloc(sizeof(float)*(nc));


      for( I=1;I<=nc;I++){ 
         for(  J = 1;J<=nc;J++){
         A[I][J] = A_cp[I-1][J-1];
         }
         B[I]=B_cp[I-1];
      }


  N = nc;


// Transform A into triangular matrix
  for (K=1; K<N; K++) {
    for (I=K+1; I<=N; I++) {
      B[I] -= A[I][K] / A[K][K] * B[K];
      for (J=K+1; J<=N; J++)
        A[I][J] -= A[I][K] / A[K][K] * A[K][J];
    }
  }

// Solve triangular system
  X[N-1] = B[N] / A[N][N];
  for (I=N-1; I>0; I--) {
    S = 0.0;
    for (K=I+1; K<=N; K++)  S += A[I][K] * X[K-1];
    X[I-1] = (B[I] - S) / A[I][I];
  }


   return X;
}



float * linearSystem_B(float **row,float *B_cp,int nc)
{

   float **A,*B,*X,S;
   int I,J,K,N;

    A=fmatrix(1,nc, 1, nc);
    B=(float *)malloc(sizeof(float)*(nc+1));
    X=(float *)malloc(sizeof(float)*(nc+1));


      for( I=1;I<=nc;I++){ 
         for(  J = 1;J<=nc;J++){
         A[I][J] = row[I][J];
         }
         B[I]=B_cp[I];
      }


  N = nc;

#if 0
  A[1][1] = 2.0; A[1][2] =  1.0; A[1][3] = -2.0;
  A[2][1] = 3.0; A[2][2] = -1.0; A[2][3] =  1.0;
  A[3][1] = 7.0; A[3][2] =  5.0; A[3][3] = -3.0;

  B[1] = 1.0;
  B[2] = 0.0;
  B[3] = 0.0;

  fprintf(stderr,"\n Linear system AX = B\n\n");
  fprintf(stderr," Matrix A:\n");
  for (I=1; I<=N; I++) {
    for (J=1; J<=N; J++)   fprintf(stderr," %6.2f", A[I][J]);
      fprintf(stderr,"\n");
  }

  fprintf(stderr,"\n Right Side:\n");
  for (I=1; I<=N; I++)   fprintf(stderr,"   B(%d) = %6.2f\n", I, B[I]);

#endif

// Transform A into triangular matrix
  for (K=1; K<N; K++) {
    for (I=K+1; I<=N; I++) {
      B[I] -= A[I][K] / A[K][K] * B[K];
      for (J=K+1; J<=N; J++)
        A[I][J] -= A[I][K] / A[K][K] * A[K][J];
    }
  }

// Solve triangular system
  X[N] = B[N] / A[N][N];
  for (I=N-1; I>0; I--) {
    S = 0.0;
    for (K=I+1; K<=N; K++)  S += A[I][K] * X[K];
    X[I] = (B[I] - S) / A[I][I];
  }

// Print results
//  fprintf(stderr,"\n Solution of AX=B:\n");
//  for (I=1; I<=N; I++)    fprintf(stderr,"   X(%d) = %8.4f\n", I, X[I]);
//  fprintf(stderr,"\n");


   return X;
}


void print_M(float **B, int N)
{
   int I,J;
      for( I=1;I<=N;I++){ 
         for(  J = 1;J<=N;J++){
         fprintf(stderr,"%f ",B[I][J]);
         }
         fprintf(stderr,"\n");
      }

         fprintf(stderr,"\n");
}




void save_data(float dip,float  slip,float strike,char *file_save)
{
    int i,j,l,N,Np,Z,k,ntr,nsta,vsize,nn,*npts,wflag=0;
    int cnt1, cnt2, cnt3, np2,QUAL,plotflag,WCNT;
    float *W, *tmpp,*tmp,*dt, cormax, mindist, dist,E,VR,junk;
    double **AIV,**AJ, **B;
    struct MOMENT M;
    struct DATA *ss;
    struct GREEN *gg;
    char infile[50],line[50];
 /**Variables needed for implementation of R Urhammers MT decomposition**/
 /**Algorythms**/
    char d_axis[3];
    int d_mtrep;
    double d_mf[6],d_mt[3][3],d_d[3],d_v[3][3],d_miso[3][3],d_mdc[3][3],
    d_mclvd[3][3],d_m0,d_mw,d_plunge[3],d_azimuth[3],d_strike[3],
    d_slip[3],d_dip[3],d_pcdc,d_pcclvd,d_pciso;
    float gfscale=1.0e+20; /*Dyne cm*/
 /**************/
    float Mo, Mw, Strike, Rake, Dip, Pdc, Piso, Pclvd;
    float St2, Rk2, Dp2;
    int isoflag=M.isoflag=5;

    float depth;

    par=fopen("mt_inv.in","r");
    out=fopen("mt_inv_redi.out","a");

    if(fscanf(par,"%d %f %d %d\n",&nsta,&depth,&wflag,&plotflag)==0){}// fprintf(stderr,"fscanf read 0\n");


//    fprintf(stderr,"Here Ok %d %d %d %d\n",nsta,depth,wflag,plotflag);
//    return ;



//    fprintf(out,"Depth=%f\n",depth);
//    fprintf(stderr,"Depth=%f\n",depth);




    npts=(int *)malloc(sizeof(int)*10);
    dt  =(float *)malloc(sizeof(float)*10);




    ss=(struct DATA *)malloc(sizeof(struct DATA)*(2*nsta));
    gg=(struct GREEN *)malloc(sizeof(struct GREEN)*(2*nsta));




    mindist=100000.0;
    WCNT=0;


    for(i=0 ; i < nsta ; i++)
    {
      if(fscanf(par,"%s %f %f %d %d\n",infile,&dist,&(ss[i].azi),&Z,&Np)==0 ) {
//      fprintf(stderr,"fscanf read 0 at nsta: %d\n",i);
      }



       WCNT += Np;
       strcpy(ss[i].name,infile);
       ss[i].azi *= PI/180.0;
       fd=fopen(infile,"r");


       if(fgets(line,sizeof(line),fd)==0){
      // fprintf(stderr,"fgets  0 at nsta: %d\n",i); 
       }
       sscanf(line,"%d",&N);



       if(fgets(line,sizeof(line),fd)==0){
// fprintf(stderr,"fgets  0 at nsta: %d\n",i); 
       }
       if(fgets(line,sizeof(line),fd)==0){ 
//       fprintf(stderr,"fgets  0 at nsta: %d\n",i);
       }
       if(fgets(line,sizeof(line),fd)==0){ 
//  fprintf(stderr,"fgets  0 at nsta: %d\n",i);
       }
       sscanf(line,"%d %f",&vsize,&junk);
       fclose(fd);



       tmp=(float *)malloc(3*vsize*sizeof(float));

       readhelm(infile,&ntr,npts,dt,tmp);      /*Open and Read Seismograms*/
       nn=npts[0];

       if(mindist > dist) mindist = dist;
       ss[i].dist=dist;
       ss[i].np=nn;
       ss[i].dt=dt[0];
       ss[i].nn=Np;
       ss[i].zz=Z;


/*Allocate data structure arrays*/
       ss[i].t=(float *)malloc(sizeof(float)*vsize*2);
       ss[i].r=(float *)malloc(sizeof(float)*vsize*2);
       ss[i].z=(float *)malloc(sizeof(float)*vsize*2);

       for(j=0 ; j < nn ; j++)
       {
          ss[i].t[j]=tmp[j];
          ss[i].r[j]=tmp[j + nn];
          ss[i].z[j]=tmp[j + 2*nn];
       }
       free(tmp);
    }



   /*Allocate Memory for Station Weights*/
    WCNT *= 3;
    W=(float *)malloc(sizeof(float)*WCNT);
         for(j=0; j < WCNT ; j++)
             W[j]=1.0;




    for(i=0 ; i < nsta ; i++)
    {
       if(fscanf(par,"%s %d %d\n",infile,&Z,&Np)==0){
// fprintf(stderr,"fscanf  0\n");
}
       fd=fopen(infile,"r");
       if(fgets(line,sizeof(line),fd)==0) {
//fprintf(stderr,"fgets  0\n");
}
       sscanf(line,"%d",&N);
       if(fgets(line,sizeof(line),fd)==0) {
//fprintf(stderr,"fgets  0\n");
}
       if(fgets(line,sizeof(line),fd)==0) {
//fprintf(stderr,"fgets  0\n");
}
       if(fgets(line,sizeof(line),fd)==0) {
//fprintf(stderr,"fgets  0\n");
}
       sscanf(line,"%d %f",&vsize,&junk);
       fclose(fd);


       tmp=(float *)malloc(8*vsize*sizeof(float));



       readhelm(infile,&ntr,npts,dt,tmp);    /*Open and Read Green's Func*/
       nn=npts[0];

       gg[i].np=nn;
       gg[i].dt=dt[0];
       gg[i].nn=Np;
       gg[i].zz=Z;

   /*Allocate Greens Function structure arrays*/
       gg[i].u1=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u2=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u3=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u4=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u5=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u6=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u7=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u8=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u9=(float *)malloc(sizeof(float)*vsize*2);
       gg[i].u10=(float *)malloc(sizeof(float)*vsize*2);

       for(j=0 ; j < nn ; j++)
       {
          gg[i].u1[j]=tmp[j];
          gg[i].u2[j]=tmp[j + nn];
          gg[i].u3[j]=tmp[j + 2*nn];
          gg[i].u4[j]=tmp[j + 3*nn];
          gg[i].u5[j]=tmp[j + 4*nn];
          gg[i].u6[j]=tmp[j + 5*nn] * (-1.0);/*Note the vertical GF's           are*/ 
          gg[i].u7[j]=tmp[j + 6*nn] * (-1.0);/*flipped in earqt1.f and TW's*/
          gg[i].u8[j]=tmp[j + 7*nn] * (-1.0);/* Blackbox.f DVH conv.           z + down*/
          if(isoflag==6)
          {
             gg[i].u9[j]=tmp[j + 8*nn];           /*Radial   exp*/
             gg[i].u10[j]=tmp[j + 9*nn];          /*Vertical exp note polarity*/
          }
          if(isoflag==5)
          {
             gg[i].u9[j]=0.0;
             gg[i].u10[j]=0.0;
          }
       }
       free(tmp);
    }

   /* Cross-Correlation to obtain zero shift*/
    for(i=0; i < nsta; i++)
    {
       N =ss[i].np;
       Np=ss[i].nn;
       Z =ss[i].zz;
       np2 = (int)(log10((float)N)/log10(2.0) + 0.5);
       np2=2<<(np2-1);
       if(Z == 0){
          ss[i].zz=correlate(ss,gg,i,np2);/*Compute cross-correlation*/
                                       /*Return zshift for largest cor.*/
       }
    }



/*Construct distance 1/R weighting*/
    if(wflag==1 && (nsta >= 1))
    {
//       fprintf(stderr,"Station Information\n");
//       fprintf(out,"Station Information\n");
       l=0;
       for(i=0; i < nsta; i++)
       {
          cormax = ss[i].dist / mindist;
//               fprintf(stderr,"Station(%d): %s  R=%.1fkm  AZI=%.1f  W=%.3f  Zcor=%d\n", i, ss[i].name,ss[i].dist,ss[i].azi*180.0/PI,cormax,ss[i].zz);
//               fprintf(out,"Station(%d): %s  R=%.1fkm  AZI=%.1f  W=%.3f  Zcor=%d\n", i, ss[i].name,ss[i].dist,ss[i].azi*180.0/PI,cormax,ss[i].zz);
          N = ss[i].nn;
          for(j=0; j < 3*N; j++)
          W[l++]=cormax;

       }
    }


    fclose(par);
    fclose(out);
    

   
    float norm_dat_1[nsta],norm_dat_2[nsta],norm_dat_3[nsta];
    float norm_syn_1[nsta],norm_syn_2[nsta],norm_syn_3[nsta];
    float u_t_0,u_r_0,u_z_0,u_t_1,u_r_1,u_z_1;

    char *new_name;
    new_name=newstr(100);




    for(i=0; i < nsta; i++)
    {
       Np=ss[i].nn;
       Z =gg[i].zz;

 //         fprintf(stderr,"Np: %d \n",Np);


       sprintf(new_name,"%s_sta_%d",file_save,i);
       fd=fopen(new_name,"w");



       norm_dat_1[i]=0;
       norm_dat_2[i]=0;
       norm_dat_3[i]=0;

       norm_syn_1[i]=0;
       norm_syn_2[i]=0;
       norm_syn_3[i]=0;


       for(j=Z; j < Z+Np-1; j++)                 /*Index over time*/
       {
          u_t_0=u_tangential(strike, dip, slip, ss[i].azi, gg[i].u1[j],gg[i].u2[j]);
          u_r_0=u_radial(strike, dip, slip, ss[i].azi, gg[i].u3[j],gg[i].u4[j],gg[i].u5[j],gg[i].u9[j]);
          u_z_0=u_vert(strike, dip, slip, ss[i].azi, gg[i].u6[j],gg[i].u7[j],gg[i].u8[j],gg[i].u10[j]);

          u_t_1=u_tangential(strike, dip, slip, ss[i].azi, gg[i].u1[j+1],gg[i].u2[j+1]);
          u_r_1=u_radial(strike, dip, slip, ss[i].azi, gg[i].u3[j+1],gg[i].u4[j+1],gg[i].u5[j+1],gg[i].u9[j+1]);
          u_z_1=u_vert(strike, dip, slip, ss[i].azi, gg[i].u6[j+1],gg[i].u7[j+1],gg[i].u8[j+1],gg[i].u10[j+1]);


          norm_dat_1[i]=norm_dat_1[i]+0.5*(pow(ss[i].t[j],2)+pow(ss[i].t[j+1],2) );
          norm_dat_2[i]=norm_dat_2[i]+0.5*(pow(ss[i].r[j],2)+pow(ss[i].r[j+1],2) );
          norm_dat_3[i]=norm_dat_3[i]+0.5*(pow(ss[i].z[j],2)+pow(ss[i].z[j+1],2) );

          norm_syn_1[i]=norm_syn_1[i]+0.5*(pow(u_t_0,2)+pow(u_t_1,2));
          norm_syn_2[i]=norm_syn_2[i]+0.5*(pow(u_r_0,2)+pow(u_r_1,2));
          norm_syn_3[i]=norm_syn_3[i]+0.5*(pow(u_z_0,2)+pow(u_z_1,2));
        
       }

       norm_dat_1[i]=sqrt(norm_dat_1[i]);
       norm_dat_2[i]=sqrt(norm_dat_2[i]);
       norm_dat_3[i]=sqrt(norm_dat_3[i]);

       norm_syn_1[i]=sqrt(norm_syn_1[i]);
       norm_syn_2[i]=sqrt(norm_syn_2[i]);
       norm_syn_3[i]=sqrt(norm_syn_3[i]);


       for(j=Z; j < Z+Np-1; j++)                 /*Index over time*/
       {
          u_t_0=u_tangential(strike, dip, slip, ss[i].azi, gg[i].u1[j],gg[i].u2[j]);
          u_r_0=u_radial(strike, dip, slip, ss[i].azi, gg[i].u3[j],gg[i].u4[j],gg[i].u5[j],gg[i].u9[j]);
          u_z_0=u_vert(strike, dip, slip, ss[i].azi, gg[i].u6[j],gg[i].u7[j],gg[i].u8[j],gg[i].u10[j]);


          fprintf(fd,"%f %f %f %f %f %f\n", ss[i].t[j]/norm_dat_1[i],ss[i].r[j]/norm_dat_2[i],ss[i].z[j]/norm_dat_3[i],u_t_0/norm_syn_1[i],u_r_0/norm_syn_2[i],u_z_0/norm_syn_3[i] );
          

       }




       fclose(fd);

    }       
    free(ss);
    free(gg);
    free(W);

    return ;
}

void aux_plane(float dip,float slip,float strike,float *aux)
{
  float ph1,del1,lb1,ph2,del2,lb2,sinlb2,coslb2,sinph1_ph2,cosph1_ph2,ph1_ph2,phI,delI,lbI;
  float  pi;
  int n,lbsgn;
  
  

  pi = 4.0*atan(1.0);

  phI=strike;
  delI=dip;
  lbI=slip;

  ph1=phI;
  del1=delI;
  lb1=lbI;




//     !Converting the strike, dip and rake in radians
/*      ph1=ph1*pi/180.0;  // !strike
        del1=del1*pi/180.0;  //      !dip    
        lb1=lb1*pi/180.0;      //    !rake   
*/
        
//        !Adaptation to include the negative values of rake
        lbsgn=1;
        if (lb1 < 0) {
                lbsgn=-1;
        }
        
        
//        ! Calculation of Strike, sip and rake of the auxiliary fault plane
        del2=acos(sin(lb1)*sin(del1));   //!dip of auxialiary fault plane
        printf("%f %f %f\n",del2,sin(lb1),sin(del1));
        sinlb2=cos(del1)/sin(del2);
        coslb2=-(sin(del1)*cos(lb1)/sin(del2));
        lb2=acos(coslb2); //        !rake of auxilairy fault plane
        sinph1_ph2=cos(lb1)/sin(del2);
        cosph1_ph2=-1/(tan(del1)*tan(del2));
        ph1_ph2=acos(cosph1_ph2);


//        fprintf(stderr,"%f %f %f %f %f %f %f\n",del2,sinlb2,coslb2,lb2,sinph1_ph2,cosph1_ph2,ph1_ph2);

//        !Checking for the quadrant of the strike angle
        if (sinph1_ph2 >= 0 && cosph1_ph2 >=0)
        {  ph1_ph2=ph1_ph2; }
        else
        {   
           if (sinph1_ph2 > 0 && cosph1_ph2 < 0)         
           {   ph1_ph2=ph1_ph2;   }
           else
           {
               if (sinph1_ph2 < 0 && cosph1_ph2 < 0)
               {   ph1_ph2=-ph1_ph2;   }
               else
               { 
                  if (sinph1_ph2 < 0 && cosph1_ph2 > 0) 
                  {   ph1_ph2=-ph1_ph2;  }
               }
           }
        } 
        
        ph2=ph1-ph1_ph2;   //        !strike of auxialiary fault plane
        
      //  ! For dip > 90 degrees and less than 180 degrees
        if (del2 > pi/2 && del2 < pi) 
        {
           ph2= pi + ph2;
           del2= pi - del2;
           lb2= 2*pi - lb2;
        }
        
        if (lbsgn < 0) {
                lb2 = -(2*pi - lb2);
        }
        
        //!Adaptation to give the strike value in the range of 0 to 360 degrees
        if (ph2 > 2*pi){ 
                ph2 = ph2 - 2*pi;
        }
        aux[0]= del2;
        aux[1]= ph2;
        aux[2]= lb2;
        fd=fopen("plt.dat","w");       
        fprintf(fd,"25 25 0 % f %f %f %f %f %f 5 30 30 prueba 1\n",dip*180.0/pi,slip*180.0/pi,strike*180.0/pi,aux[0]*180.0/pi,aux[1]*180.0/pi,aux[2]*180.0/pi);
        fclose(fd);

}

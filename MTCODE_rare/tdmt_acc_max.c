/* Moment Tensor Inversion */
/* Uses previously determined Green's functions in D. Helmbergers format*/
#include<stdlib.h>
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
double max_aceleration_m( char *infile,double R,double Az,double mxx,double mxy,double mxz,double myy,double myz,double mzz);
double max_aceleration_obs( float *ur,float *ut,float dt, int nn);


void main(int argc, char *av[] )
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
    char file_result[300];
    FILE *my_fd;
    char green_file[100][100];


    float mxx,mxy,mxz,myy,myz,mzz;
    
    W=(float*)malloc(100*sizeof(float));

    Mw=atof(av[1]);
    mxx=atof(av[2]);
    mxy=atof(av[3]);
    mxz=atof(av[4]);
    myy=atof(av[5]);
    myz=atof(av[6]);
    mzz=atof(av[7]);


//    my_fd=fopen("tensor.out","r");
//    if(fscanf(my_fd,"%f %f %f %f %f %f\n",&mxx,&mxy,&mxz,&myy,&myz,&mzz)==0) fprintf(stderr,"fscanf read 0\n");

    fprintf(stderr,"%f\n %f\n %f\n %f\n %f\n %f\n",mxx,mxy,mxz,myy,myz,mzz);



  

    par=fopen("mt_inv.in","r");
    out=fopen("mt_inv_redi.out","a");




    if(fscanf(par,"%d %f %d %d\n",&nsta,&depth,&wflag,&plotflag)==0) fprintf(stderr,"fscanf read 0\n");



//    fprintf(stderr,"Here Ok %d %d %d %d\n",nsta,depth,wflag,plotflag);
//    return ;



//    fprintf(out,"Depth=%f\n",depth);
    fprintf(stderr,"Depth=%f\n",depth);


    npts=(int *)malloc(sizeof(int)*10);
    dt  =(float *)malloc(sizeof(float)*10);




    ss=(struct DATA *)malloc(sizeof(struct DATA)*(2*nsta));
    gg=(struct GREEN *)malloc(sizeof(struct GREEN)*(2*nsta));




    mindist=100000.0;
    WCNT=0;


    for(i=0 ; i < nsta ; i++)
    {
      if(fscanf(par,"%s %f %f %d %d\n",infile,&dist,&(ss[i].azi),&Z,&Np)==0 ) 
      fprintf(stderr,"fscanf read 0 at nsta: %d\n",i);


       WCNT += Np;
       strcpy(ss[i].name,infile);
       ss[i].azi *= PI/180.0;



       fd=fopen(infile,"r");


       if(fgets(line,sizeof(line),fd)==0) fprintf(stderr,"fgets  0 at nsta: %d\n",i);
       sscanf(line,"%d",&N);




       if(fgets(line,sizeof(line),fd)==0) fprintf(stderr,"fgets  0 at nsta: %d\n",i);
       if(fgets(line,sizeof(line),fd)==0) fprintf(stderr,"fgets  0 at nsta: %d\n",i);
       if(fgets(line,sizeof(line),fd)==0) fprintf(stderr,"fgets  0 at nsta: %d\n",i);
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
        //  fprintf(stderr,"radial: %e \n",tmp[j+nn]);
          ss[i].z[j]=tmp[j + 2*nn];

       }

     //  return ;

       free(tmp);




    }




    for(i=0 ; i < nsta ; i++)
    {
       if(fscanf(par,"%s %d %d\n",infile,&Z,&Np)==0) fprintf(stderr,"fscanf  0\n");

       fprintf(stderr,"here Ok: %s %d %d\n",infile,Z,Np);

       fd=fopen(infile,"r");


       if(fgets(line,sizeof(line),fd)==0) fprintf(stderr,"fgets  0\n");
       sscanf(line,"%d",&N);
       if(fgets(line,sizeof(line),fd)==0) fprintf(stderr,"fgets  0\n");
       if(fgets(line,sizeof(line),fd)==0) fprintf(stderr,"fgets  0\n");
       if(fgets(line,sizeof(line),fd)==0) fprintf(stderr,"fgets  0\n");
       sscanf(line,"%d %f",&vsize,&junk);
       fclose(fd);




       tmp=(float *)malloc(10*vsize*sizeof(float));


       strcpy(green_file[i],infile);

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
       if(Z == 0)
          ss[i].zz=correlate(ss,gg,i,np2);/*Compute cross-correlation*/
                                       /*Return zshift for largest cor.*/
    }





/*Construct distance 1/R weighting*/
    if(wflag==1 && (nsta >= 1))
    {
       fprintf(stderr,"Station Information\n");
//       fprintf(out,"Station Information\n");
       l=0;
       for(i=0; i < nsta; i++)
       {
          cormax = ss[i].dist / mindist;
//               fprintf(stderr,"Station(%d): %s  R=%.1fkm  AZI=%.1f  W=%.3f  Zcor=%d\n", i, ss[i].name,ss[i].dist,ss[i].azi*180.0/PI,cormax,ss[i].zz);
               fprintf(out,"Station(%d): %s  R=%.1fkm  AZI=%.1f  W=%.3f  Zcor=%d\n", i, ss[i].name,ss[i].dist,ss[i].azi*180.0/PI,cormax,ss[i].zz);


          N = ss[i].nn;
          for(j=0; j < 3*N; j++){
//          W[l++]=cormax;
          }

       }
    }
       



   /* INVERSION ROUTINE */

    for(i=0 ; i < 5 ; i++)                /*Normalize AtA and AIV matix*/
     for(l=0 ; l < 5 ; l++)
//       AIV[i][l]=0.0;

    for(i=0 ; i < 5 ; i++)
//      B[i][0]=0.0;

    cnt1=cnt2=cnt3=0;



    cnt1=cnt2=cnt3=0;
    tmp=(float *)malloc(10*N*vsize*sizeof(float));
    for(j=0; j < nsta; j++)
    {
       l=0;
       Z =ss[j].zz;
       Np=ss[j].nn;
       cnt1=cnt2 = cnt3;
       cnt2 += Np;
       cnt3 += 2*Np;
       for(i=Z ; i < Np+Z ; i++)
       {
          tmp[cnt1]        = ss[j].t[i];
          tmp[cnt2]        = ss[j].r[i];
          tmp[cnt3]        = ss[j].z[i];
          cnt1++;
          cnt2++;
          	cnt3++;
        }
    }




    M.mxx=(float)B[0][0];
    M.myy=(float)B[1][0];
    M.mxy=(float)B[2][0];
    M.mxz=(float)B[3][0];
    M.myz=(float)B[4][0];
    M.mzz=-1.0*(M.mxx + M.myy);



    M.mxx=mxx;
    M.myy=myy;
    M.mxy=mxy;
    M.mxz=mxz;
    M.myz=myz;
    M.mzz=mzz;

    

    my_fd=fopen("file_acc_max_no_filt.out","w");
     
//    double     A_SRL,B_SRL,A_RW,B_RW,SRL,RW;
    double Moi,A_SRL,B_SRL,A_RW,B_RW,SRL,RW;

    A_SRL=-3.22;
    B_SRL=0.69;

    A_RW=-1.01;
    B_RW=0.32;


    SRL=pow(10,(A_SRL+B_SRL*Mw));
    RW =pow(10,(A_RW+B_RW*Mw));

    fprintf(my_fd,"Mw = %f\n",Mw);  
    fprintf(my_fd,"SRL = %f\n",SRL);
    fprintf(my_fd,"RW = %f\n",RW);
    

    fprintf(my_fd,"mxx = %e\n",M.mxx);
    fprintf(my_fd,"mxy = %e\n",M.mxy);
    fprintf(my_fd,"mxz = %e\n",M.mxz);
    fprintf(my_fd,"myy = %e\n",M.myy);
    fprintf(my_fd,"myz = %e\n",M.myz);
    fprintf(my_fd,"mzz = %e\n",M.mzz);



    fprintf(stderr,"mxx = %e\n",M.mxx);
    fprintf(stderr,"mxy = %e\n",M.mxy);
    fprintf(stderr,"mxz = %e\n",M.mxz);
    fprintf(stderr,"myy = %e\n",M.myy);
    fprintf(stderr,"myz = %e\n",M.myz);
    fprintf(stderr,"mzz = %e\n",M.mzz);






    double acce_max_green;
    double acce_max_obs;
    double r,m,pga;
    double pi;

    pi=4.0*atan(1.0);

    for (int k=0;k<nsta;k++){


       fprintf(my_fd,"sta_name= \' %s \' \n",ss[k].name);                
       fprintf(my_fd,"R= %f\n",ss[k].dist);
       fprintf(my_fd,"depth= %f\n",depth);

       fprintf(my_fd,"Azi= %f\n",ss[k].azi*180/pi);
       fprintf(my_fd,"green_file= \' %s \' \n",green_file[k]);                
       acce_max_green=max_aceleration_m( green_file[k],ss[k].dist,ss[k].azi,M.mxx,M.mxy,M.mxz,M.myy,M.myz,M.mzz);
       fprintf(my_fd,"acce_max_green= %e\n",acce_max_green);    


       acce_max_obs=max_aceleration_obs( ss[k].r,ss[k].t,ss[k].dt, ss[k].nn);
       fprintf(my_fd,"acce_max_obs= %e\n",acce_max_obs);    


       r=sqrt(pow(ss[k].dist,2)+pow(depth,2) );
       m=Mw;

       pga=pow(10.0, 0.23*m-log( sqrt (pow(r,2.0) +64.0 )  ) - 0.0027*r +2.1 );
        
       fprintf(my_fd,"acce_max_Joyner_boore= %e\n",pga); 

    }




//    L=SRL;
//    W=RW;


    fclose(my_fd);







}




double max_aceleration_m( char *infile,double R,double Az,double mxx,double mxy,double mxz,double myy,double myz,double mzz)
{
   int i,j,l,N,Np,Z,k,ntr,vsize,nn;
   int npts[10];
   float tmp[10000];
   float  dt[10];
   float junk;

   char line[50];

   int  N_BIG;
   char gf_plot[500][50],command[50];
   float *u1,*u2,*u3,*u4,*u5,*u6,*u7,*u8,*u9,*u10;
   float u[10000][10];
   FILE *fp;
   static FILE  *fd;
   char str[500];

   double vr1,vt1,vr2,vt2;
 
   double *ut,*ur,aH[10000];                    
   
   double pi,mscale;
   double max_ac;

   ut=(double*)malloc(10000*sizeof(double));
   ur=(double*)malloc(10000*sizeof(double));
   
//   mscale=pow(10,20);
//     mscale=pow(10,-4);


/*   mxx=mxx*mscale;
   mxy=mxy*mscale;
   mxz=mxz*mscale;
   myy=myy*mscale;
   myz=myz*mscale;
   mzz=mzz*mscale;
*/

//   npts=(int *)malloc(sizeof(int)*10);
//   dt  =(float *)malloc(sizeof(float)*10);


//   N_BIG=10000;
//   tmp=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );


   fprintf(stderr,"in file: %s\n",infile);




   readhelm(infile,&ntr,npts,dt,tmp);    /*Open and Read Green's Func*/
   nn=npts[0];




//   ut=(double*)malloc((size_t) ( nn*sizeof(double) ) );
//   ur=(double*)malloc((size_t) ( nn*sizeof(double) ) );
//   aH=(double*)malloc((size_t) ( (nn-1)*sizeof(double) ) );


//   u=fmatrix(0, N_BIG,0, ntr);



   for(j=0 ; j < nn ; j++)
   {
        u[j][1]=tmp[j];
        u[j][2]=tmp[j + nn];
        u[j][3]=tmp[j + 2*nn];
        u[j][4]=tmp[j + 3*nn];
        u[j][5]=tmp[j + 4*nn];
        u[j][6]=tmp[j + 5*nn] * (-1.0);/*Note the vertical GF's are*/
        u[j][7]=tmp[j + 6*nn] * (-1.0);/*flipped in earqt1.f and TW's*/
        u[j][8]=tmp[j + 7*nn] * (-1.0);/* Blackbox.f DVH conv. z + down*/
//        u[j][9]=tmp[j + 8*nn];           /*Radial   exp*/
//        u[j][10]=tmp[j + 9*nn];          /*Vertical exp note polarity*/
        
    }
    
    for( j=0;j< nn;j++){

//    fprintf(stderr,"%e %e %e %e %e\n",u[j][1],u[j][2],u[j][3],u[j][4],u[j][5]);
        ut[j] = (mxx*0.5*u[j][1]*sin(2*Az)- myy*0.5*u[j][1]*sin(2*Az)
                 - mxy*u[j][1]*cos(2*Az)- mxz*u[j][2]*sin(Az)+ myz*u[j][2]*cos(Az));
        
        ur[j] =(mxx*0.5*u[j][5] - mxx*0.5*u[j][3]*cos(2*Az)
//                 + mxx*0.3333*u[j][9]
                 + myy*0.5*u[j][5] + myy*0.5*u[j][3]
                 *cos(2*Az) 
// + myy*0.3333*u[j][9]+  mzz*0.3333*u[j][9]- mxy*u[j][9]*sin(2*Az)
                 + mxz*u[j][4]*cos(Az)
                 + myz*u[j][4]*sin(Az));
        
    }
   
    double t,tau_r,tau_c;
    double *y;
    double *Fy;

    double *utp;
    double *urp;
    double L;



    FILE *my_fd;
    char name[100];

    tau_r=20.0;
    tau_c=300.0;


    y= (double*) malloc( nn*sizeof(double) );
    Fy= (double*) malloc( nn*sizeof(double) );
    utp= (double*) malloc( nn*sizeof(double) );
    urp= (double*) malloc( nn*sizeof(double) );


//    sprintf(name,"box_car_%s",infile);
//    my_fd=fopen(name,"w");

    for( j=0;j< nn;j++){

		 t=j*dt[0];

		 if(t>=0 && t<tau_r)
		 {
			  y[j]=1.0/(tau_r*(tau_r+tau_c) ) *t;
		 }

		 if(   t >= tau_r  &&   t <  (tau_r +tau_c)  )
		 {
			  y[j]=1.0/ (tau_r+tau_c) ;
		 }

		 if(t>=tau_r+tau_c && t< 2*tau_r +tau_c )
		 {
		     y[j]=-1.0/(tau_r*(tau_r+tau_c) ) *(t - (tau_c+2*tau_r) ) ;
		 }

		 if(t>=2*tau_r+tau_c)
		 {
           y[j]=0.0;

       }      

    }

    correl_source(nn,dt[0],R, y , ut , utp);
    correl_source(nn,dt[0],R, y , ur , urp);

    for( j=0;j< nn;j++){
//    	  fprintf(stderr,"%f %e\n",1/(nn*dt[0])*j,utp[j]);
//    	  fprintf(stderr,"%f %e\n",1/(nn*dt[0])*j,utp[j]);
    }
   

   max_ac=-10000000;
   for( j=1;j< nn-2;j++){

      vr1=( urp[j+1]-urp[j]   )/dt[0];
      vr2=( urp[j+2]-urp[j+1] )/dt[0];

      vt1=( utp[j+1]-utp[j]   )/dt[0];
      vt2=( utp[j+2]-utp[j+1] )/dt[0];


      aH[j]=1.0/dt[0]*sqrt(pow(vr2-vr1,2)+pow(vt2-vt1,2) );
//      fprintf(stderr,"aH[%d] = %e  ur = %e   ut = %e  \n", j,aH[j],ur[j],ut[j]);
//      fprintf(stderr,"%e %e %e %e %e %e %e %e %e \n", u[j][1],u[j][2],u[j][3],u[j][4],u[j][5],u[j][6],u[j][7],u[j][8],u[j][9]);
      if(aH[j]>max_ac){
      max_ac=aH[j];
      }

   } 

   free(tmp);
   free(ut);
   free(ur);
   free(y);
   free(Fy);

   free(utp);
   free(urp);



   return max_ac;

}



double max_aceleration_obs( float *ur,float *ut,float dt, int nn)
{

   double vr1,vt1,vr2,vt2;
   double max_ac,aH;

   max_ac=-10000000;
   for(int j=0;j< nn-1;j++){

      vr1=( ur[j+1]-ur[j]   )/dt;
      vr2=( ur[j+2]-ur[j+1] )/dt;

      vt1=( ut[j+1]-ut[j]   )/dt;
      vt2=( ut[j+2]-ut[j+1] )/dt;


      aH=1.0/dt*sqrt(pow(vr2-vr1,2)+pow(vt2-vt1,2) );
      if(aH>max_ac){
      max_ac=aH;
//      fprintf(stderr,"max acc: %e \n",max_ac);
      }

   }
   return max_ac;

}

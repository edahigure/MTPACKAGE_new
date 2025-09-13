//Module COMPLEX
#include"correlate.h"
#include"readhelm_2.h"

extern "C" { 

int correlate(struct DATA *ss,struct GREEN *gg,int i,int np2)
{
    int j, l, Zcor[20], zvalue;
    double cormax[20], maximum=0.0;
    vectorc data1(2*np2), data2(2*np2), ans(2*np2);


    for(j=0; j < 20; j++)  /*Initialize cormax for each component*/
	 {
	    Zcor[j]  =0;
       cormax[j]=0.0;
	 }

    for(j=0; j < np2; j++) /*Load Tangential Data*/
    {
      if(j >= (ss[i].np))
        data1[j+1]=0.0;
      else
        data1[j+1]=ss[i].t[j];

    }

    for(j=0; j < np2; j++) /*Load TSS*/
    {
      if(j >= (gg[i].np))
        data2[j+1]=0.0;
      else
        data2[j+1]=gg[i].u1[j];      
      
    }

    correl(np2,data1,data2,ans);

//         fprintf(stderr,"Here in correlate \n");       
//         for(int j=1;j<10;j++)
//         {
//				fprintf(stderr,"%e \n",abs(ans[j]));
//         }
//         getchar();


    for(j=0; j < np2/2; j++){
         if(cormax[0] < abs(ans[j+1]))
         {
         cormax[0] = abs(ans[j+1]);
//				fprintf(stderr,"%e %d\n",abs(ans[j+1]),j+1);
//            getchar();
         Zcor[0] = j;
         }
    }

    if(maximum < cormax[0])
    {
       zvalue=Zcor[0];
       maximum=cormax[0];
    }

//  fprintf(stderr,"1:%d  %f\n",zvalue,maximum);

    for(j=0; j < np2; j++) /*Load TDS*/
    {
      if(j >= (gg[i].np))
        data2[j+1]=0.0;
      else
        data2[j+1]=gg[i].u2[j];
    }

    correl(np2,data1,data2,ans);

    for(j=0; j < np2/2; j++){
         if(cormax[1] < abs(ans[j+1]))
         {
         cormax[1] = abs(ans[j+1]);
         Zcor[1] = j;
         }
    }

    if(maximum < cormax[1])
	   {
	     zvalue=Zcor[1];
	     maximum=cormax[1];
	   }

//    fprintf(stderr,"2:%d  %f\n",zvalue,maximum);


    for(j=0; j < np2; j++) /*Load Radial Data*/
    {
      if(j >= (ss[i].np))
        data1[j+1]=0.0;
      else
        data1[j+1]=ss[i].r[j];
    }

    for(j=0; j < np2; j++) /*Load RSS*/
    {
      if(j >= (gg[i].np))
        data2[j+1]=0.0;
      else
        data2[j+1]=gg[i].u3[j];
    }

    correl(np2,data1,data2,ans);

    for(j=0; j < np2/2; j++){
       if(cormax[2] < abs(ans[j+1]))
       {
       cormax[2] = abs(ans[j+1]);
       Zcor[2] = j;
       }
    }

    if(maximum < cormax[2]){
    zvalue=Zcor[2];
    maximum=cormax[2];
    }

//    printf("%d  %f\n",zvalue,maximum);
  //  fprintf(stderr,"3:%d  %f\n",zvalue,maximum);

    for(j=0; j < np2; j++) /*Load RDS*/
    {
       if(j >= (gg[i].np))
         data2[j+1]=0.0;
       else
         data2[j+1]=gg[i].u4[j];
    }

    correl(np2,data1,data2,ans);

    for(j=0; j < np2/2; j++){
         if(cormax[3] < abs(ans[j+1]))
         {
         cormax[3] = abs(ans[j+1]);
         Zcor[3] = j;
         }
    }

    if(maximum < cormax[3])
    {
       zvalue=Zcor[3];
       maximum=cormax[3];
    }

//    printf("%d  %f\n",zvalue,maximum);
//    fprintf(stderr,"4:%d  %f\n",zvalue,maximum);

    for(j=0; j < np2; j++) /*Load RDD*/
    {
      if(j >= (gg[i].np))
        data2[j+1]=0.0;
      else
        data2[j+1]=gg[i].u5[j];
    }

    correl(np2,data1,data2,ans);

    for(j=0; j < np2/2; j++){
       if(cormax[4] < abs(ans[j+1]))
       {
          cormax[4] = abs(ans[j+1]);
          Zcor[4] = j;
       }
    }
    if(maximum < cormax[4]){
    zvalue=Zcor[4];
    maximum=cormax[4];
    }

//    printf("%d  %f\n",zvalue,maximum);
//    fprintf(stderr,"5:%d  %f\n",zvalue,maximum);

    for(j=0; j < np2; j++) /*Load Vertical Data*/
    {
      if(j >= (ss[i].np))
        data1[j+1]=0.0;
      else
        data1[j+1]=ss[i].z[j];
    }

    for(j=0; j < np2; j++) /*Load ZSS*/
    {
      if(j >= (gg[i].np))
        data2[j+1]=0.0;
      else
        data2[j+1]=gg[i].u6[j];
    }

    correl(np2,data1,data2,ans);

    for(j=0; j < np2/2; j++){
       if(cormax[5] < abs(ans[j+1]))
       {
       cormax[5] = abs(ans[j+1]);
       Zcor[5] = j;
       }
    }
    if(maximum < cormax[5])
    {
      zvalue=Zcor[5];
      maximum=cormax[5];
    }

//    printf("%d  %f\n",zvalue,maximum);
//    fprintf(stderr,"6:%d  %f\n",zvalue,maximum);

    for(j=0; j < np2; j++) /*Load ZDS*/
    {
      if(j >= (gg[i].np))
        data2[j+1]=0.0;
      else
        data2[j+1]=gg[i].u7[j];
    }

    correl(np2,data1,data2,ans);

    for(j=0; j < np2/2; j++){
      if(cormax[6] < abs(ans[j+1]))
	     {
	     cormax[6] = abs(ans[j+1]);
	     Zcor[6] = j;
	     }
    }
    if(maximum < cormax[6])
    {
    zvalue=Zcor[6];
    maximum=cormax[6];
    }

//    printf("%d  %f\n",zvalue,maximum);
//    fprintf(stderr,"7:%d  %f\n",zvalue,maximum);

    for(j=0; j < np2; j++) /*Load ZDD*/
    {
      if(j >= (gg[i].np))
        data2[j+1]=0.0;
      else
        data2[j+1]=gg[i].u8[j];
    }

    correl(np2,data1,data2,ans);

    for(j=0; j < np2/2; j++)
    {
       if(cormax[7] < abs(ans[j+1])){
	         cormax[7] = abs(ans[j+1]);
	         Zcor[7] = j;
	      }
    }
    if(maximum < cormax[7]){
	     zvalue=Zcor[7];
	     maximum=cormax[7];
	   }

//    printf("%d  %f\n",zvalue,maximum);
//    fprintf(stderr,"8:%d  %f\n",zvalue,maximum);

    return(zvalue);

}/*END CORRELATE*/

}//extern C

//      Double precision for the trigonometric recurrences.

void my_fft(vectorc DAT,int nn,int isign)
{
   int n,mmax,m,j,istep,i;
   int ii,jj;
   complex wtemp,w,wp,theta;
   complex tempr,tempi,temp,ci(0,1);
   n=LSHIFT(nn,1);  
   
   j=1;
   i=1;
   
   while(i<n){ 
//This is the bit-reversal section of the !routine.
      if (j > i)
      {
            jj=floor(j/2.0) + 1;
            ii=floor(i/2.0) + 1;
            temp=DAT[jj];
            DAT[jj]=DAT[ii];
            DAT[ii]=temp; 
       }
       m=nn;        
       while (m >= 2 && j > m){
          j=j-m;
          m=RSHIFT(m,1);
       }
       
       j=j+m;
		     i=i+2;
    }

//Here begins the Danielson-Lanczos section of the routine.
      mmax=2;
      while (n > mmax) {
      
//Outer loop executed log2 nn times.
         istep=LSHIFT(mmax,1);   
		       theta=isign*(2*pi/mmax);
//Initialize the trigonometric recurrence.
		       w=1;
         m=1;
         while(m < mmax){
         i=m;
         while(i <= n){
		          j=i+mmax;
            jj=floor(j/2.0)+1;
            ii=floor(i/2.0)+1;         
		          temp=w*DAT[jj];
		          DAT[jj] = DAT[ii] - temp;
		          DAT[ii] = DAT[ii] + temp;
		          i=i+istep;
         }
         w=w*exp(theta*ci);
         m=m+2;
		     }
		     mmax=istep;
	//Here are the two nested inner loops.
	//This is the Danielson-Lanczos formula:
	//Trigonometric recurrence.
      }
} 


double LSHIFT(int m,int k)
{
     int y;
     y=m*pow(2,k);
     return y;
}

double RSHIFT(int m, int k)       
{
     int y;
     y=m/ ( pow(2,k) );            
     return y;
}


/*Computes the correlation of two complex data sets data1[1..2 n] and data2[1..2 n] (including any
user-supplied zero padding). n MUST be an integer power of two. The answer is returned as
the first n points in ans[1..2*n] stored in wrap-around order, i.e., correlations at increasingly
negative lags are in ans[n] on down to ans[n/2+1] , while correlations at increasingly positive
lags are in ans[1] (zero lag) on up to ans[n/2] . Note that ans must be supplied in the calling
program with length at least 2*n , since it is also used as working space. Sign convention of
this routine: if data1 lags data2 , i.e., is shifted to the right of it, then ans will show a peak
at positive lags.*/

#ifdef __cplusplus
extern "C" {
#endif


void correl(int n,vectorc data1_, vectorc data2_, vectorc data3)
{
     complex ci(0,1);
     complex cu(1,0);
     vectorc data1(2*n),data2(2*n);
     data1=data1_;
     data2=data2_;

     my_fft(data1,2*n,1);
     my_fft(data2,2*n,-1);

     for(int k=1;k<=2*n;k++)
     {
         data3[k]=double(1.0/(2.0*n))*data1[k]*data2[k];
     }
     my_fft(data3,2*n,-1);

}






void correl_source(int n,double dt,double R,double *data1_, double *data2_, double * data3_)
{
     complex ci(0,1);
     complex cu(1,0);
     vectorc data1(2*n),data2(2*n),data3(2*n);
     double df;
     double beta;
     double fac;
 


     beta=7.5;
     df=1/((float)n*dt);


     fprintf(stderr,"Here Ok correl_source\n");


     for(int k=0;k<n;k++)
     {
        data1[k]=data1_[k];
        data2[k]=data2_[k];
     }

     my_fft(data1,2*n,1);
     my_fft(data2,2*n,1);


     for(int k=1;k<=2*n;k++)
     {

//         fac=exp(-pi*pow(df*(k-1),0.4)*1.0/beta*1.0/135.0*R);
//         printf("fac: %e\n",fac);
         fac=1;
         data3[k]=double(1.0/(2.0*n))*data1[k]*data2[k]* fac  ;
//         printf("re: %e  %e\n", data3[k].re(),data3[k].im());        
     }
     my_fft(data3,2*n,-1);

     for(int k=0;k<n;k++)
     {
        data3_[k]=real(data3[k]);
     }

}


#ifdef __cplusplus
}
#endif

double _pi_() {
    return 4.0*atan(1.0);
   }   
      
complex::complex(double a,double b)
{
  r=a;
  i=b;
}

complex::complex(double a)
{
  r=a;
  i=0;
}

complex::complex(void)
{
  r=0;
  i=0;
}

complex::~complex()
{
}

complex operator+( const complex  a,const complex  b) 
{ 
   complex c;  
   c.r=a.r+b.r;
   c.i=a.i+b.i; 
   return c; 
} 

complex operator+( const complex  a,const double  b) 
{ 
   complex c;  
   c.r=a.r+b;
   c.i=a.i; 
   return c; 
} 

complex operator+( const double  a,const complex  b) 
{ 
   complex c;  
   c.r=a+b.r;
   c.i=+b.i; 
   return c; 
} 

complex operator-( const complex  a,const complex  b) 
{ 
   complex c;
   c.r=a.r-b.r; 
   c.i=a.i-b.i; 
   return c; 
}

complex operator-( const complex  a,const double  b) 
{ 
   complex c;
   c.r=a.r-b; 
   c.i=a.i; 
   return c; 
}
complex operator-( const double  a,const complex  b) 
{ 
   complex c;
   c.r=a-b.r; 
   c.i=-b.i; 
   return c; 
}

  
complex complex::operator-(void) 
{    
   complex z;
   z.setRe(-r); 
   z.setIm(-i); 
   return z;
}


complex operator*( const complex  a,const complex  b) 
{ 

   complex c; 
     c.r=a.r*b.r-a.i*b.i; 
     c.i=a.i*b.r+a.r*b.i; 
   return c; 
  
} 

complex operator*( const complex  a,const double  b) 
{ 

   complex c; 
     c.r=a.r*b; 
     c.i=a.i*b; 
   return c; 
  
} 

complex operator*( const double  a,const complex  b) 
{ 

   complex c; 
     c.r=a*b.r; 
     c.i=a*b.i; 
   return c; 
  
} 

complex operator*( const complex  a,const int  b) 
{ 

   complex c; 
     c.r=a.r*(double)b; 
     c.i=a.i*(double)b; 
   return c; 
  
} 

complex operator*( const int  a,const complex  b) 
{ 

   complex c; 
     c.r=(double)a*b.r; 
     c.i=(double)a*b.i; 
   return c; 
  
} 


complex operator/(const complex a, const complex b) 
{ 
   complex c; 
   double r,den; 
   if (fabs(b.r) >= fabs(b.i)) 
   { 
      r=b.i/b.r; 
      den=b.r+r*b.i; 
      c.r=(a.r+r*a.i)/den; 
      c.i=(a.i-r*a.r)/den; 
   } 
   else 
   { 
      r=b.r/b.i; 
      den=b.i+r*b.r; 
      c.r=(a.r*r+a.i)/den; 
      c.i=(a.i*r-a.r)/den; 
   } 
   return c; 
}

complex operator/(const complex a, const double b) 
{ 
   complex c; 
   c.setRe(a.r/b);
   c.setIm(a.i/b);
   return c; 
}

complex operator/( double a, const complex b) 
{   
   complex c;
   double r;
   r=real(b * conj(b));
   c=a/r*conj(b);   	
   return c;          
}

complex operator/(const complex a, const int b) 
{ 
   complex c; 
   c.setRe(a.r/(double)b);
   c.setIm(a.i/(double)b);
   return c; 
}

complex operator/( int a, const complex b) 
{   
   complex c;
   double r;
   r=real(b * conj(b));
   c=((double)a/r)*conj(b);   	
   return c;          
}


void  complex::operator=(const complex b) 
{ 
   r=b.r; 
   i=b.i; 
}

void  complex::operator=(const double b) 
{ 
   r=b; 
   i=0.0; 
} 

void  complex::operator=(const float b) 
{ 
   r=double(b); 
   i=0.0; 
} 

void  complex::operator=(const int b) 
{ 
   r=double(b); 
   i=0.0; 
} 

 
void complex::setRe(double a) 
{   r=a;} 

void complex::setIm(double a) 
{ i=a; } 


double complex::re(void) 
{ 
  return r;
} 

double  complex::im(void) 
{   return i;
} 

double real(complex z) 
{ 
  return z.r;
} 

double  imag(complex z) 
{   return z.i;
} 


complex sqrt( complex z) 
{ 
	return powc(z,.5); 
} 

double abs(complex z) 
{ 
   double x,y; 
   x=fabs(z.r); 
   y=fabs(z.i);
   return sqrt(pow(x,2)+ pow(y,2));
} 

double complex::arg() 
{ 
   return atan2(i,r); 
} 


complex complex::conj() 
{ 
   complex zc(re(),-im());
   return zc;    
} 

complex conj(complex z) 
{ 
   complex zc(z.re(),-z.im());
   return zc;    
} 

complex cos(complex z)
{
  double x,y;
  complex zt;
  x=z.re();
  y=z.im();

  zt.setRe(cos(x)*cosh(y));
  zt.setIm(-sin(x)*sinh(y));
  return zt;
}

complex acos(complex z)
{
  complex I(0,1);
//  return (-1)*I*log(z+pow(pow(z,2)-1,0.5) );
//  esta definición es la que está en el libro 
//  applied complex variable John W. Dettman Dover.
//  QOctave la calcula con un signo de diferencia en el caso 
// que la parte real e imaginaria  difieren en signos
//¿ se puede justificar esto ?
  if(z.re()*z.im()>0)
  return -I*log(z+powc(powc(z,2)-1,0.5) );
  else
  return I*log(z+powc(powc(z,2)-1,0.5) );

}

complex sin(complex z)
{
  double x,y;
  complex zt;
  
  x=z.re();
  y=z.im();

  zt.setRe(sin(x)*cosh(y));
  zt.setIm(cos(x)*sinh(y));
  return zt;
}

complex exp(complex z)
{ 
 return exp(z.re())*(cos(z.im())+I*sin(z.im()));       
}

complex tan(complex z)
{
 return sin(z)/cos(z);
}

complex log(complex z)
{ 
 complex I(0,1);
 double nz=abs(z);
 return log(nz)+I*z.arg();
}

complex powc(complex z1,complex z2)
{  
	double r1,r2,Theta1,Theta2;
	r1=sqrt(pow(z1.re(),2)+pow(z1.im(),2));
	r2=sqrt(pow(z2.re(),2)+pow(z2.im(),2));
	Theta1=atan2(z1.im(),z1.re());	
	Theta2=atan2(z2.im(),z2.re());		
	return (cos(Theta1*r2*cos(Theta2))+I*sin(Theta1*r2*cos(Theta2)))*pow(r1,r2*cos(Theta2))*(exp(-Theta1*r2*sin(Theta2)))*(cos(sin(Theta2)*r2*log(r1))+I*sin(sin(Theta2)*r2*log(r1)));
}


complex powc(complex z,double n)
{
  double q,r;
  complex zt;
  r=abs(z);
  q=atan2(z.im(),z.re());
  zt.setRe( pow(r,n)*cos(n*q) );
  zt.setIm( pow(r,n)*sin(n*q) );  
  return zt;

}


complex operator^( const complex  z, int n) 
{    
  double q,r;
  complex zt;
  r=abs(z);
  q=atan2(z.i,z.r);
  zt.setRe(  pow(r,(double)n)*cos((double)n*q)   );
  zt.setIm(  pow(r,(double)n)*sin((double)n*q)   );  
  return zt;  
}

complex operator^( const complex  z, double n) 
{    
  double q,r;
  complex zt;
  r=abs(z);
  q=atan2(z.i,z.r);
  zt.setRe(  pow(r,n)*cos(n*q)   );
  zt.setIm(  pow(r,n)*sin(n*q)   );  
  return zt;  
} 
 


complex operator^( complex  z1, complex  z2) 
{   
   double r1,r2,Theta1,Theta2;
	r1=sqrt(pow(z1.re(),2)+pow(z1.im(),2));
	r2=sqrt(pow(z2.re(),2)+pow(z2.im(),2));
	Theta1=atan2(z1.im(),z1.re());	
	Theta2=atan2(z2.im(),z2.re());		
	return (cos(Theta1*r2*cos(Theta2))+I*sin(Theta1*r2*cos(Theta2)))*pow(r1,r2*cos(Theta2))*(exp(-Theta1*r2*sin(Theta2)))*(cos(sin(Theta2)*r2*log(r1))+I*sin(sin(Theta2)*r2*log(r1)));
}


complex powc(complex z,int n)
{
  double q,r;
  complex zt;
  r=abs(z);
  q=atan2(z.im(),z.re());
  zt.setRe(pow(r,(double)n)*cos((double)n*q)   );
  zt.setIm(  pow(r,(double)n)*sin((double)n*q)   );  
  return zt;
}


void complex::print(void)
{  
   if(im()>0)
	printf("%.10f + %.10f I  \n", re(),im() );	
	else
	printf("%.10f - %.10f I \n", re(),fabs(im()));	

}

void complex::print(const char *str)
{     
   if(im()>0)
	printf("%s = %.10f + %.10f I  \n",str, re(),im() );	
	else
	printf("%s = %.10f - %.10f I \n",str, re(),fabs(im()));	

}


void complex ::print_small(int exp)
{  
   if(im()>0)
	printf("%.10f + %.10f I *10^-%d \n", re()*pow(10.0,exp),im()*pow(10.0,exp),exp);	
	else
	printf("%.10f - %.10f I *10^-%d \n", re()*pow(10.0,exp),fabs(im())*pow(10.0,exp),exp);	

}

void complex ::print_big(int exp)
{  
   if(im()>0)
	printf("%.10f + %.10f I *10^%d \n", re()*pow(10.0,-exp),im()*pow(10.0,-exp),exp);	
	else
	printf("%.10f - %.10f I *10^%d \n", re()*pow(10.0,-exp),fabs(im())*pow(10.0,-exp),exp);	

}


// end of file Complex.cpp


/*=========================================================================*/

int load_i(FILE *in, int *numb)
{
 char dum, dummy[128];
 int ok=-1;

 for(;;)
  {ok=fscanf(in,"%s", dummy);
   if(dummy[0]=='#' && strlen(dummy)>1 && dummy[strlen(dummy)-1]=='#') {}
   else if(dummy[0]=='#') {do{ok=fscanf(in,"%c", &dum);} while(dum!='#');}
   else                   {*numb=atoi(dummy); break;} }
 return  ok;
}

int load_d(FILE *in, double *numb)
{
 char dum, dummy[128];
 bool ok=false;

 for(;;)
  {ok=fscanf(in,"%s", dummy);
   if(dummy[0]=='#' && strlen(dummy)>1 && dummy[strlen(dummy)-1]=='#') {}
   else if(dummy[0]=='#') {do{ok=fscanf(in,"%c", &dum);} while(dum!='#');}
   else                   {*numb=atof(dummy); break;} }
 return  ok;   
}

int load_s(FILE *in, char *string)
{
 char dum, dummy[128];
 bool ok=false;

 for(;;)
  {ok=fscanf(in,"%s", dummy);
   if(dummy[0]=='#' && strlen(dummy)>1 && dummy[strlen(dummy)-1]=='#') {}
   else if(dummy[0]=='#') {do{ok=fscanf(in,"%c", &dum);} while(dum!='#');}
   else                   {strcpy(string, dummy); break;} }
 return  ok;   
}
/*-------------------------------------------------------------------------*/




float *allocateVectorf( long nh) 
/* allocate a float vector with subscript range v[nl..nh] */ 
{ 
  float *v; 
  v=(float *)malloc((size_t) ((nh+NR_END)*sizeof(float))); 
  if (!v) nrerror("allocation failure in vector()"); return v-1+NR_END; 
} 


int *allocateVectori( long nh) 
/* allocate an int vector with subscript range v[nl..nh] */ 
{ 
	int *v; 
	v=(int *)malloc((size_t) ((nh+NR_END)*sizeof(int))); 
	if (!v) nrerror("allocation failure in ivector()"); 
	return v-1+NR_END; 
} 


double *allocateVectord( long nh) /* allocate a double vector with subscript range v[nl..nh] */ 
{ 
   double *v; 
   v=(double *)malloc((size_t) ((nh+NR_END)*sizeof(double))); 
   if (!v) 
   nrerror("allocation failure in dvector()");
   return v-1+NR_END; 
} 


complex *allocatevectorc(long nh) 
/* allocate a float vector with subscript range v[nl..nh] */ 
{ 
  complex *v; 
  v=(complex *)malloc((size_t) ((nh+NR_END)*sizeof(complex))); 
  if (!v) 
  nrerror("allocation failure in vector()"); 
  return v-1+NR_END; 
} 



void nrerror(const char error_text[]) 
{ 
  fprintf( stderr,"Memory run-time error...\n"); 
  fprintf(stderr,"%s\n",error_text);  
  fprintf(stderr,"...now exiting to system...\n"); 
  exit(1); 
} 



vectord::vectord(double a,double b,double dz)
{
	dim=floor((b-a)/dz)+1;
	int n=dim;
	xi=allocateVectord(n);
	for(int i=1;i<=n;i++)
	{
	   xi[i]=a+(i-1)*dz;       
	}   
}


vectord::vectord(double b[],int n)
{
	dim=n;
	xi=allocateVectord(n);
	for(int i=1;i<=n;i++){
	   xi[i]=b[i-1];       
	}
   
}

vectord::vectord(int n)
{
   dim=n;
	xi=allocateVectord(n);
	for(int i=1;i<=n;i++){
	   xi[i]=0;       
	}
}

vectord::~vectord()
{
//    free(xi);
}

void vectord::table(double a,double b,double dz)
{
	dim=floor((b-a)/dz)+1;
	
	int n=dim;
	xi=allocateVectord(n);
	for(int i=1;i<=n;i++)
	{
	   xi[i]=a+(i-1)*dz;       
	}   
}

void vectord::zeros(int n)
{
   dim=n;
	xi=allocateVectord(n);
	for(int i=1;i<=n;i++){
	   xi[i]=0;       
	}
}

double & vectord :: operator[](int i)  
{ 
	if(i<=dim)
    return xi[i];
    else
    return xi[dim];    
}

void vectord::operator=(const vectord &a)  
{ 
   vectord cp_a=a;
   int n=cp_a.length();
	xi=allocateVectord(n);
	for(int i=1;i<=n;i++){
	   xi[i]=cp_a[i];       
	}
	dim=n;
}


int vectord::length(void)  
{ 	
    return dim;        	 
}

void vectord::print(void)
{
	printf("vectord=\n");
	for(int i=1;i<=dim;i++)
	{	   	   
	   fprintf(stdout,"%lf\n",xi[i]);		
	}
}


void vectord::print(const char *var)
{
	fprintf(stdout,"vectord %s=\n[", var) ;
	for(int i=1;i<=dim;i++)
	{
	   fprintf(stdout,"%lf \n",xi[i]);		
	}
	fprintf(stdout, "\n]");	
}

vectord operator*(double scalar, const vectord & a )
{   
    vectord c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++){
	   c[i]=scalar*a.xi[i];       
	}
	return c;           			
}

vectord operator*( const vectord & a, double scalar )
{   
    vectord c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++){
	   c[i]=scalar*a.xi[i];       
	}
	return c;           			
}

double operator*( const vectord & a , const vectord & b)
{   
    	
	if(a.dim!=b.dim)
	{
		nrerror("different dims!");
		return 0;
	}
	else
	{
	    double sum=0;
	    int n=a.dim;
		for(int i=1;i<=n;i++){
		   sum=sum+a.xi[i]*b.xi[i];       
		}
		return sum;
	}
}
void vectord::set_dim(int n)
{
   dim=n;
}

double  dot( const vectord & a , const vectord & b)
{	
	if(a.dim!=b.dim)
	{
		nrerror("different dims!");
		return 0;
	}
	else
	{
	    double sum=0;
	    int n=a.dim;
		for(int i=1;i<=n;i++){
		   sum=sum+a.xi[i]*b.xi[i];       
		}
		return sum;
	}
	
}


vectord operator+( const vectord & a,const vectord & b) 
{ 
		vectord c(a.dim);   
	 
   	if(a.dim!=b.dim)
	{
		fprintf(stdout,"different dims!");
		return c;
	}
	else
	{
	   int n=a.dim;
		for(int i=1;i<=n;i++)
		{
		   		  
		   c.xi[i]=(a.xi[i]+b.xi[i]);       
		}
		return c;
	}  
   
} 


vectord operator-( const vectord & a,const vectord & b) 
{ 
		vectord c(a.dim);   
	 
   	if(a.dim!=b.dim)
	{
		fprintf(stdout,"different dims!");
		return c;
	}
	else
	{
	   int n=a.dim;
		for(int i=1;i<=n;i++)
		{
		   		  
		   c.xi[i]=(a.xi[i]-b.xi[i]);       
		}
		return c;
	}  
   
} 

vectord vectord::operator-( void) 
{ 	   
      vectord c(dim);
	   int n=dim;
		for(int i=1;i<=n;i++)
		{		   		  
		   c[i]=-xi[i];       
		}
		return c;   
} 


vectord log(vectord &a,double base)
{
	vectord c(a.dim);
   int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c[i]=log(a.xi[i])/log(base);       
	}
	return c;	
}





vectord log(const vectord &a_)
{
   vectord a=a_;
	vectord c(a.length());
   int n=a.length();
	for(int i=1;i<=n;i++)
	{
      c[i]=log(a[i]);       
	}
	return c;	
}


vectord pow_vd(const vectord &a,int e)
{
	vectord c(a.dim);

   int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c.xi[i]=pow(a.xi[i],e);       
	}
	return c;	
}

vectord sqrt(const vectord &x) 
{    
	vectord c(x.dim);
	int n=x.dim;
	for(int i=1;i<=n;i++)
	{
      c.xi[i]=sqrt(x.xi[i]);       
	}
	return c;
} 



vectord cos(vectord &a)
{
	vectord c(a.dim);
   int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c.xi[i]=cos(a.xi[i]);       
	}
	return c;	
}

vectord sin(vectord &a)
{
	vectord c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c.xi[i]=sin(a.xi[i]);       
	}
	return c;	
}


vectord tan(vectord &a)
{
	vectord c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c.xi[i]=tan(a.xi[i]);       
	}
	return c;	
}

double norm(vectord x) 
{ 
 	return sqrt(x*x);	
} 

double vectord::max() 
{    
	double max=xi[1];
	int n=length();
	for(int i=2;i<=n;i++)
	{
      if(xi[i]>max)
      	max=xi[i];       
	}
	return max;
		
} 

double vectord::min() 
{    
	double min=xi[1];
	int n=length();
	for(int i=2;i<=n;i++)
	{

      if(xi[i]<min)
      	min=xi[i];       
	}
	return min;
} 



double max(vectord &x) 
{    
	double max=x[1];
	int n=x.length();
	for(int i=2;i<=n;i++)
	{
      if(x.xi[i]>max)
      	max=x[i];       
	}
	return max;
		
} 

double min(vectord &x) 
{    
	double min=x[1];
	int n=x.length();
	for(int i=2;i<=n;i++)
	{
      if(x[i]<min)
      	min=x[i];       
	}
	return min;
} 




vectord  vectord::append(vectord &a) 
{   
	vectord c(dim+a.dim); 
	
	for(int i=1;i<=dim;i++)
	{   c[i]=xi[i]; }
				
	for(int i=1;i<=a.dim;i++)
	{
		c[dim+i]=a[i];
    }
    		
	return c;
} 

vectord  vectord::append(double a) 
{   
	vectord c(dim+1); 
	
	for(int i=1;i<=dim;i++)
	{   c[i]=xi[i]; }
				
	c[dim+1]=a;
    		
	return c;
} 


void swap(double *element1Ptr,double *element2Ptr)
{
	double temp;
	temp=*element1Ptr;
	*element1Ptr= *element2Ptr;
	*element2Ptr=temp;
}	

// end of file vectord.cpp


float *vectord::allocateVectorf( long nh) 
/* allocate a float vector with subscript range v[nl..nh] */ 
{ 
  float *v; 
  v=(float *)malloc((size_t) ((nh+NR_END)*sizeof(float))); 
  if (!v) nrerror("allocation failure in vector()"); return v-1+NR_END; 
} 


double *vectord::allocateVectord( long nh) 
{ 
   double *v; 
   v=(double *)malloc((size_t) ((nh+NR_END)*sizeof(double))); 
   if (!v) 
   nrerror("allocation failure in dvector()");
   return v-1+NR_END; 
} 


void normalize(float v[3]) {    
   float d = sqrt(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]); 
   if (d == 0.0) {
      printf("%s","zero length vector");    
      return;
   }
   v[0] /= d; v[1] /= d; v[2] /= d; 
}

void normcrossprod(float v1[3], float v2[3], float out[3]) 
{ 
   out[0] = v1[1]*v2[2] - v1[2]*v2[1]; 
   out[1] = v1[2]*v2[0] - v1[0]*v2[2]; 
   out[2] = v1[0]*v2[1] - v1[1]*v2[0]; 
   normalize(out); 
}


vectorc::vectorc(complex a,complex b,double dz)
{
	dim=floor((b.re()-a.re())/dz)+1;
	int n=dim;
	xi=allocateVectorc(n);
	for(int i=1;i<=n;i++)
		{
	     xi[i].setRe(a.re()+(i-1)*dz);
	     xi[i].setIm(0);            
	}   
}


vectorc::vectorc(complex b[],int n)
{
	dim=n;
	xi=allocateVectorc(n);
	for(int i=1;i<=n;i++){
	   xi[i]=b[i-1];       
	}
   
}

vectorc::vectorc(int n)
{
   dim=n;
	xi=allocateVectorc(n+1);
	for(int i=1;i<=n;i++){
	   xi[i]=0;       
	}
}


vectorc::~vectorc()
{
  //  free(xi);    		
}

complex & vectorc::operator[](int i)  
{ 
	if(i<=dim)
   return xi[i];
   else
   {  
      printf("index number exceed the vector dimension: \n last element returned instead\n"); 
      return xi[dim];
   }
}

void vectorc::operator=(vectorc a)  
{    
   int n=a.length();
   
	xi=allocateVectorc(n);
	for(int i=1;i<=n;i++){
	   xi[i]=a[i];       
	}
	dim=n;
}

vectorc operator*(double scalar, const vectorc & a )
{   
   vectorc c(a.dim);
   int n=a.dim;
	for(int i=1;i<=n;i++)
	{
	   c[i]=scalar*a.xi[i];       
	}
	return c;           			
}

vectorc operator*(const vectorc & a ,double scalar)
{   
   vectorc c(a.dim);
   int n=a.dim;
	for(int i=1;i<=n;i++)
	{
	   c[i]=scalar*a.xi[i];       
	}
	return c;           			
}


vectorc operator*(complex scalar, const vectorc & a )
{   
   vectorc c(a.dim);
   int n=a.dim;
	for(int i=1;i<=n;i++)
	{
	   c[i]=scalar*a.xi[i];       
	}
	return c;           			
}

vectorc operator*(const vectorc & a,complex scalar)
{   
   vectorc c(a.dim);
   int n=a.dim;
	for(int i=1;i<=n;i++)
	{
	   c[i]=scalar*a.xi[i];       
	}
	return c;           			
}


complex operator*( const vectorc & a , const vectorc & b)
{   
    	
	if(a.dim!=b.dim)
	{
		nrerror("different dims!");
		return 0;
	}
	else
	{
	    complex sum=0;
	    int n=a.dim;
		for(int i=1;i<=n;i++){
		   sum=sum+a.xi[i]*b.xi[i];       
		}
		return sum;
	}
}


vectorc operator+( const vectorc & a,const vectorc & b) 
{ 
		vectorc c(a.dim);   
	 
   	if(a.dim!=b.dim)
	{
		fprintf(stdout,"different dims!");
		return c;
	}
	else
	{
	   int n=a.dim;
		for(int i=1;i<=n;i++)
		{
		   		  
		   c.xi[i]=(a.xi[i]+b.xi[i]);       
		}
		return c;
	}  
   
} 


vectorc operator-( const vectorc & a,const vectorc & b) 
{ 
		vectorc c(a.dim);   
	 
   	if(a.dim!=b.dim)
	{
		fprintf(stdout,"different dims!");
		return c;
	}
	else
	{
	   int n=a.dim;
		for(int i=1;i<=n;i++)
		{
		   		  
		   c.xi[i]=(a.xi[i]-b.xi[i]);       
		}
		return c;
	}  
   
} 


vectorc vectorc::operator-(void) 
{ 	   
      vectorc c(dim);
	   int n=dim;
		for(int i=1;i<=n;i++)
		{		   		  
		   c[i]=-xi[i];       
		}
		return c;   
} 


void vectorc::zeros(int n)
{
   dim=n;
	xi=allocateVectorc(n);
	for(int i=1;i<=n;i++){
	   xi[i]=0;       
	}
}


int vectorc::length(void)  
{ 	
    return dim;        	 
}

void vectorc::print(void)
{

	  for(int i=1;i<=dim;i++)
	  {
	
      if(xi[i].im()>=0){
	     printf("xi[%d]=%lf + %lf i\n", i,xi[i].re(),xi[i].im());		
      }
      else{
	     printf("xi[%d]=%lf - %lf i\n", i,xi[i].re(), fabs( xi[i].im() ));		
      }       
	   
	  }
    printf("\n");

	
}


void vectorc::print(const char *var)
{
	fprintf(stdout, "%s=[", var) ;
	for(int i=1;i<=dim;i++)
	{
	   if(i%1==0)
	   printf( "\n");

	   fprintf(stdout, "xi[%d]= %lf + %lf i ", i,xi[i].re(),xi[i].im());
	}
	fprintf(stdout, "]\n\n");	
}


complex dot( const vectorc & a , const vectorc & b)
{   
    	
	if(a.dim!=b.dim)
	{
		nrerror("different dims!");
		return 0;
	}
	else
	{
	    complex sum=0;
	    int n=a.dim;
		for(int i=1;i<=n;i++){
		   sum=sum+a.xi[i]*b.xi[i];       
		}
		return sum;
	}
}


vectorc cos(vectorc &a)
{
	vectorc c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c.xi[i]=cos(a.xi[i]);       
	}
	return c;	
}

vectorc log(vectorc &a)
{
	vectorc c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c.xi[i]=log(a.xi[i]);       
	}
	return c;	
}



vectorc sin(vectorc &a)
{
	vectorc c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c.xi[i]=sin(a.xi[i]);       
	}
	return c;	
}

vectorc tan(vectorc &a)
{
	vectorc c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c.xi[i]=tan(a.xi[i]);       
	}
	return c;	
}


vectorc sqrt(vectorc &x) 
{    
	int n=x.length();
	vectorc c(x.length());

	for(int i=1;i<=n;i++)
	{
      c[i]=sqrt(x[i]);       
	}
	return c;
} 

vectord abs(vectorc &x) 
{          
	int n=x.dim;
	vectord c(n);
	for(int i=1;i<=n;i++)
	{	  
      c[i]=abs(x[i]);
	}
	return c;
} 

vectord abs(vectord x) 
{       
	int n=x.length();
	vectord c(n);
	
	for(int i=1;i<=n;i++)
	{	  
      c[i]=fabs(x[i]);
	}
	return c;
} 

void vectorc::append(double a) 
{   
	vectorc c(dim+1); 
	complex A(a,0);
	
	for(int i=1;i<=dim;i++)
	{   c[i]=xi[i]; }				
	c[dim+1]=A; 
	*this=c;		
}

void  vectorc::append(complex A) 
{   

	vectorc c(dim+1); 
 	
	for(int i=1;i<=dim;i++)
	{   c[i]=xi[i]; }
				
	c[dim+1]=A;
   *this=c; 		    		
	
} 




void  vectorc::append(vectorc &a) 
{   
	vectorc c(dim+a.dim); 
	
	for(int i=1;i<=dim;i++)
	{   c[i]=xi[i]; }
				
	for(int i=1;i<=a.dim;i++)
	{
		c[dim+i]=a[i];
    }
   *this=c; 		    		

} 


void vectorc::create(int n)
{
   dim=n;
	xi=allocateVectorc(n);
	for(int i=1;i<=n;i++){
	   xi[i]=0;       
	}
}

void vectorc::nrerror(const char error_text[]) 
{ 
  fprintf(stderr,"Memory run-time error...\n"); 
  fprintf(stderr,"%s\n",error_text);  
  fprintf(stderr,"...now exiting to system...\n"); 
  exit(1); 
} 



complex *vectorc::allocateVectorc(long nh) 
{ 
  complex *v; 
  v=(complex *)malloc((size_t) ((nh+NR_END)*sizeof(complex))); 
  if (!v) 
  nrerror("allocation failure in vector()"); 
  return v-1+NR_END; 
} 






vectori::vectori(int a,int b)
{	
   int buf;
 	if(b<a) 
 	{ buf=a;
 	  a=b;
 	  
 	  b=buf;}
 	
	dim=b-a+1;
	int n=dim;
	xi=allocateVectori(n);
	for(int i=1;i<=n;i++)
	{
	   xi[i]=(i-1)+a;       
	}   
}


vectori::vectori(int b[],int n)
{
	dim=n;
	xi=allocateVectori(n);
	for(int i=0;i<n;i++){
	   xi[i+1]=b[i];       
	}   
}

vectori::vectori(int n)
{
   dim=n;
	xi=allocateVectori(n);
	for(int i=1;i<=n;i++){
	   xi[i]=0;       
	}
}

void vectori::zeros(int n)
{
   dim=n;
	xi=allocateVectori(n);
	for(int i=1;i<=n;i++){
	   xi[i]=0;       
	}
}


vectori::~vectori()
{
  //   free(xi);   		
}

int & vectori :: operator[](int i)  
{ 
 	 if(i<=dim)
    return xi[i];
    else
    {printf("Error: index out of range");  
     return xi[0];
    }
}

void vectori::operator=(const vectori &a)  
{ 
   vectori cp_a=a;
   int n=cp_a.length();
	xi=allocateVectori(n);
	for(int i=1;i<=n;i++)
	{
	   xi[i]=cp_a[i];       
	}
	dim=n;
}




int vectori::length(void)  
{ 	
    return dim;        	 
}

void vectori::print(void)
{
    printf("vectori=\n[");	
	for(int i=1;i<=dim;i++)
	{
		   if(i%10==0)
	   {
	   	  printf("\n");
   	   }
	   printf( "%d ",xi[i]);		
	}
	printf("]\n");
	
}


void vectori::print(const char *var)
{
	fprintf(stdout, "vectori %s=\n[", var) ;
	for(int i=1;i<=dim;i++)
	{
	   if(i%10==0)
	   {
	   	  fprintf(stdout, "\n");
   	   }
	   fprintf(stdout,"%d ",xi[i]);		
	}
	fprintf(stdout, "]\n");	
}

vectori operator*(int scalar, const vectori & a )
{   
    vectori c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++){
	   c[i]=scalar*a.xi[i];       
	}
	return c;           			
}

vectori operator*( const vectori & a ,int scalar)
{   
    vectori c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++){
	   c[i]=scalar*a.xi[i];       
	}
	return c;           			
}


int operator*( const vectori & a , const vectori & b)
{   
    	
	if(a.dim!=b.dim)
	{
		fprintf(stdout,"different dims!");
		return 0;
	}
	else
	{
	    int sum=0;
	    int n=a.dim;
		for(int i=1;i<=n;i++){
		   sum=sum+a.xi[i]*b.xi[i];       
		}
		return sum;
	}
}


int dot( const vectori & a , const vectori & b)
{       	
	if(a.dim!=b.dim)
	{
		fprintf(stdout,"different dims!");
		return 0;
	}
	else
	{
	    int sum=0;
	    int n=a.dim;
		for(int i=1;i<=n;i++){
		   sum=sum+a.xi[i]*b.xi[i];       
		}
		return sum;
	}
}


vectori operator+( const vectori & a,const vectori & b) 
{ 
		vectori c(a.dim);   
	 
   	if(a.dim!=b.dim)
	{
		fprintf(stdout,"different dims!");
		return c;
	}
	else
	{
	   int n=a.dim;
		for(int i=1;i<=n;i++)
		{
		   		  
		   c.xi[i]=(a.xi[i]+b.xi[i]);       
		}
		return c;
	}  
   
} 


vectori operator-( const vectori & a,const vectori & b) 
{ 
		vectori c(a.dim);   
	 
   	if(a.dim!=b.dim)
	{
		fprintf(stdout,"different dims!");
		return c;
	}
	else
	{
	   int n=a.dim;
		for(int i=1;i<=n;i++)
		{
		   		  
		   c.xi[i]=(a.xi[i]-b.xi[i]);       
		}
		return c;
	}  
   
} 



vectord log(vectori &a,double base)
{
	vectord c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c[i]=log((double)a.xi[i])/log(base);       
	}
	return c;	
}


vectord log(vectori &a)
{
	vectord c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c[i]=log((double)a.xi[i]);       
	}
	return c;	
}



vectori sort(vectori a)
{ 
	vectori array(a.length());
	array=a;
   int n=a.length();
	for(int pass=1;pass<=n;pass++)
	{
	   for(int j=1;j<=n-1;j++)
	   if(array[j]>array[j+1])
	   swap(&array[j],&array[j+1]);     
	}
	return array;	
}

vectord sort(vectord a)
{ 
	vectord array(a.length());
	array=a;	
   int n=a.length();
	for(int pass=1;pass<=n;pass++)
	{
	   for(int j=1;j<=n-1;j++)
	   if(array[j]>array[j+1])
	   swap(&array[j],&array[j+1]);     
	}
	return array;	
}

void swap(int *element1Ptr,int *element2Ptr)
{
	int temp;
	temp=*element1Ptr;
	*element1Ptr= *element2Ptr;
	*element2Ptr=temp;
}
		
vectord cos(vectori &a)
{
	vectord c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c[i]=cos(a.xi[i]);       
	}
	return c;	
}

vectord sin(vectori &a)
{
	vectord c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c[i]=sin(a.xi[i]);       
	}
	return c;	
}


vectord tan(vectori &a)
{
	vectord c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++)
	{
      c[i]=tan(a.xi[i]);       
	}
	return c;	
}

double norm(vectori &x) 
{ 
 	return sqrt(x*x);	
} 

int vectori::max() 
{    
	int max=xi[1];
	int n=dim;
	for(int i=2;i<=n;i++)
	{
      if(xi[i]>max)
      	max=xi[i];       
	}
	return max;	
} 


int vectori::min() 
{    
	int max=xi[1];
	int n=dim;
	for(int i=2;i<=n;i++)
	{
      if(xi[i]<max)
      	max=xi[i];       
	}
	return max;
} 

vectord sqrt(vectori &x) 
{    
	vectord c(x.dim);
	int n=x.dim;
	for(int i=1;i<=n;i++)
	{
      c[i]=sqrt(x.xi[i]);       
	}
	return c;
} 


vectori pow_vi( const vectori & a ,int scalar)
{   
    vectori c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++){
	   c[i]=pow(a.xi[i],scalar);       
	}
	return c;           			
}

vectord pow_vi( const vectori & a ,double scalar)
{   
    vectord c(a.dim);
    int n=a.dim;
	for(int i=1;i<=n;i++){
	   c[i]=pow(a.xi[i],scalar);       
	}
	return c;           			
}

void vectori::append(vectori a) 
{   
	vectori c(dim+a.dim); 
	
	for(int i=1;i<=dim;i++)
	{   c[i]=xi[i]; }
				
	for(int i=1;i<=a.dim;i++)
	{
		c[dim+i]=a[i];
    }    		  
	*this=c;
} 

void vectori::append(int a) 
{   
	vectori c(dim+1); 	
	for(int i=1;i<=dim;i++)
	{   c[i]=xi[i]; }				
	c[dim+1]=a; 
	*this=c;		
}

vectori intersect(vectori a,vectori b) 
{   
   vectori c(0);
   if(a.length()==0)
   printf("error: vector of zero dimension\n");
   for(int i=1;i<=a.length();i++)
   {
   	for(int j=1;j<=b.length();j++)
   	{
	   	if(a[i]==b[j]){
				c.append(a[i]);
				printf("a[i] =%d\n",a[i]);
	   	}
	   }
	}	 
	c.print();     
	return c;
}


int *vectori::allocateVectori( long nh) 
/* allocate an int vector with subscript range v[nl..nh] */ 
{ 
	int *v; 
	v=(int *)malloc((size_t) ((nh+NR_END)*sizeof(int))); 
	if (!v) nrerror("allocation failure in ivector()"); 
	return v-1+NR_END; 
} 




matrixi::matrixi(int n, int m)
{
    nr=n;
    nc=m;         
         
    row=(vectori*)malloc((size_t) ((n+NR_END)*sizeof(vectori))); 
    if (!row) 
    nrerror("allocation failure in matrixi()");     
     
    for(int i=1;i<=m;i++)
    {
    	 row[i]=vectori(m);
    	 for(int j=1;j<=n;j++)
       {    	         	
      	    row[i][j]=0;
     	 }
   }   	         
}

matrixi::~matrixi()
{
   free(row);
}


void matrixi::zeros(int n, int m)
{
    nr=n;
    nc=m;         
     
    row=(vectori*)malloc((size_t) ((n+NR_END)*sizeof(vectori))); 
    if (!row) 
    nrerror("allocation failure in matrixi()");     
     
    for(int i=1;i<=m;i++)
    {
    	 row[i]=vectori(m);
    	 for(int j=1;j<=n;j++)
         {    	         	
      	    row[i][j]=0;
     	 }
   	}   	         
}



vectori matrixi :: operator[](int i)  
{ 
	if(i<=nr)
    return row[i];
    else
    {
		 printf("dimension exceded\n");
		 return row[1];
    }        
}

void matrixi :: operator=(matrixi a)  
{ 
	 nr=a.nr;
    nc=a.nc;

   for(int i=1;i<=nr;i++)
   {
   	   for(int j=1;j<=nc;j++)
   		row[i][j]=a[i][j];
  	}
}

matrixi operator*(const matrixi & a,const matrixi & b )
{
	
	int n1=a.nr,m1=a.nc;
	int n2=b.nr,m2=b.nc;
	
	if(m1!=n2)
	{		
	    nrerror("error matrixi: cannot multiply matrices a*b, col(a)!=row(b)\n");         
	}
			
	matrixi c(n1,m2);
	int sum=0;
	
    for(int i=1;i<=n1;i++)
    {
    	sum=0;
         for(int j=1;j<=m2;j++)
         {
         	sum=0;
         	for(int k=1;k<=m1;k++)
         	{   sum=sum+a.row[i][k]*b.row[k][j];  }
         	c[i][j]=sum;                  		         	
         }
    }
    return c; 

}

matrixi operator*(const int a,const matrixi & b )
{				
	
	matrixi c(b.nr,b.nc);	
    for(int i=1;i<=b.nr;i++)
    {
         for(int j=1;j<=b.nc;j++)
         {
         	c[i][j]=a*b.row[i][j];                  		         	
         }
    }
    return c; 
}

matrixi operator*(const matrixi & b, const int a)
{				
	
	matrixi c(b.nr,b.nc);	
    for(int i=1;i<=b.nr;i++)
    {
         for(int j=1;j<=b.nc;j++)
         {
         	c[i][j]=a*b.row[i][j];                  		         	
         }
    }
    return c; 
}





matrixi operator+(const matrixi & a,const matrixi & b )
{
	
	int n1=a.nr,m1=a.nc;
	int n2=b.nr,m2=b.nc;
	
	if(m1!=m2 && n1!=n2)
	{		
	    nrerror("error matrixi: cannot multiply matrices a*b, col(a)!=row(b)\n");         
	}
			
	matrixi c(n1,m1);
	
    for(int i=1;i<=n1;i++)
    {
         for(int j=1;j<=m2;j++)
         {
         	c[i][j]=a.row[i][j]+b.row[i][j];             		         	
         }
    }
    return c; 
}


matrixi operator-(const matrixi & a,const matrixi & b )
{
	
	int n1=a.nr,m1=a.nc;
	int n2=b.nr,m2=b.nc;
	
	if(m1!=m2 && n1!=n2)
	{		
	    nrerror("error matrixi: cannot multiply matrices a*b, col(a)!=row(b)\n");         
	}
			
	matrixi c(n1,m1);
	
    for(int i=1;i<=n1;i++)
    {
         for(int j=1;j<=m2;j++)
         {
         	c[i][j]=a.row[i][j]-b.row[i][j];             		         	
         }
    }
    return c; 
}

void matrixi::print(void)
{
   for(int i=1;i<=nr;i++)
   {
   	  	printf("row[%d]\n",i);
   	    for(int j=1;j<=nc;j++)
   		printf("%d   ",row[i][j]);
   		printf("\n");
  	}
  	printf("\n");
}

void matrixi::print(const char* msg)
{
   printf("%s\n",msg);
	
   for(int i=1;i<=nr;i++)
   {
   	  	printf("row[%d]\n",i);
   	    for(int j=1;j<=nc;j++)
   		printf("%d   ",row[i][j]);
   		printf("\n");
  	}
    printf("\n");
}


int matrixi:: getnrow(void)
{ 
	return nr;
}
int matrixi::getncol(void)
{
	return nc;
}



matrixd::matrixd(int n, int m)
{
    nr=n;
    nc=m;         
         
    row=(vectord*)malloc((size_t) ((n+NR_END)*sizeof(vectord))); 
    if (!row) 
    nrerror("allocation failure in matrixd()");     
     
    for(int i=1;i<=m;i++)
    {
    	 row[i]=vectord(m);
    	 for(int j=1;j<=n;j++)
       {    	         	
      	    row[i][j]=0;
     	 }
   }   	         
}

matrixd::~matrixd()
{
   free(row);
}


void matrixd::zeros(int n, int m)
{
    nr=n;
    nc=m;         
     
    row=(vectord*)malloc((size_t) ((n+NR_END)*sizeof(vectord))); 
    if (!row) 
    nrerror("allocation failure in matrixd()");     
     
    for(int i=1;i<=m;i++)
    {
    	 row[i]=vectord(m);
    	 for(int j=1;j<=n;j++)
         {    	         	
      	    row[i][j]=0;
     	 }
   	}   	         
}



vectord matrixd :: operator[](int i)  
{ 
	if(i<=nr)
    return row[i];
    else
    {
		 printf("dimension exceded\n");
		 return row[1];
    }        
}

void matrixd :: operator=(matrixd a)  
{ 
	 nr=a.nr;
    nc=a.nc;

   for(int i=1;i<=nr;i++)
   {
   	   for(int j=1;j<=nc;j++)
   		row[i][j]=a[i][j];
  	}
}

matrixd operator*(const matrixd & a,const matrixd & b )
{
	
	int n1=a.nr,m1=a.nc;
	int n2=b.nr,m2=b.nc;
	
	if(m1!=n2)
	{		
	    nrerror("error matrixd: cannot multiply matrices a*b, col(a)!=row(b)\n");         
	}
			
	matrixd c(n1,m2);
	double sum=0;
	
    for(int i=1;i<=n1;i++)
    {
    	sum=0;
         for(int j=1;j<=m2;j++)
         {
         	sum=0;
         	for(int k=1;k<=m1;k++)
         	{   sum=sum+a.row[i][k]*b.row[k][j];  }
         	c[i][j]=sum;                  		         	
         }
    }
    return c; 

}

matrixd operator*(const double a,const matrixd & b )
{				
	
	matrixd c(b.nr,b.nc);	
    for(int i=1;i<=b.nr;i++)
    {
         for(int j=1;j<=b.nc;j++)
         {
         	c[i][j]=a*b.row[i][j];                  		         	
         }
    }
    return c; 
}

matrixd operator*(const matrixd & b, const double a)
{				
	
	matrixd c(b.nr,b.nc);	
    for(int i=1;i<=b.nr;i++)
    {
         for(int j=1;j<=b.nc;j++)
         {
         	c[i][j]=a*b.row[i][j];                  		         	
         }
    }
    return c; 
}





matrixd operator+(const matrixd & a,const matrixd & b )
{
	
	int n1=a.nr,m1=a.nc;
	int n2=b.nr,m2=b.nc;
	
	if(m1!=m2 && n1!=n2)
	{		
	    nrerror("error matrixd: cannot multiply matrices a*b, col(a)!=row(b)\n");         
	}
			
	matrixd c(n1,m1);
	
    for(int i=1;i<=n1;i++)
    {
         for(int j=1;j<=m2;j++)
         {
         	c[i][j]=a.row[i][j]+b.row[i][j];             		         	
         }
    }
    return c; 
}


matrixd operator-(const matrixd & a,const matrixd & b )
{
	
	int n1=a.nr,m1=a.nc;
	int n2=b.nr,m2=b.nc;
	
	if(m1!=m2 && n1!=n2)
	{		
	    nrerror("error matrixd: cannot multiply matrices a*b, col(a)!=row(b)\n");         
	}
			
	matrixd c(n1,m1);
	
    for(int i=1;i<=n1;i++)
    {
         for(int j=1;j<=m2;j++)
         {
         	c[i][j]=a.row[i][j]-b.row[i][j];             		         	
         }
    }
    return c; 
}

void matrixd::print(void)
{
   for(int i=1;i<=nr;i++)
   {
   	  	printf("row[%d]\n",i);
   	    for(int j=1;j<=nc;j++)
   		printf("%lf   ",row[i][j]);
   		printf("\n");
  	}
  	printf("\n");
}

void matrixd::print(const char* msg)
{
   printf("%s\n",msg);
	
   for(int i=1;i<=nr;i++)
   {
   	  	printf("row[%d]\n",i);
   	    for(int j=1;j<=nc;j++)
   		printf("%lf   ",row[i][j]);
   		printf("\n");
  	}
    printf("\n");
}


int matrixd:: getnrow(void)
{ 
	return nr;
}
int matrixd::getncol(void)
{
	return nc;
}
    

vectord matrixd::linearSystem(vectord B)
{
	vectord x(nc);
	matrixd *a=new matrixd(nr,nc);
	
	vectord b(nr);		
			
	double temp;
		
	if(b.length()!=nc){
	    printf("error in linearSystem Ax=b: number of columns is not equal to length(b)\n");
	    return 0;
    }    			
    if(nr!=nc){
	    printf("error in linearSystem Ax=b: dim A must be nxn \n");
	    return 0;
    }			        	
   //make a new copy of the original matrix this and vector B    
    for(int i=1;i<=nr;i++)
	{		
	    for(int j=1;j<=nc;j++)
		{
	        a->row[i][j]=row[i][j];            			
		}
		b[i]=B[i];
	}
				    
	for(int i=1;i<=nc-1;i++)
	{		
		for(int J=i+1;J<=nc;J++)
		{
	        temp = a->row[J][i]/a->row[i][i];		
			a->row[J]=a->row[J]-a->row[ J ][i]/a->row[i][i]*a->row[i];	 		
			b[J]  =	b[J] -temp*b[i];            			
		}
	}	
	if( a->row[nc][nc]==0 )
	{
			printf("error in linearSystem: No unique solution\n");
			return 0;
	}	
	x[nc]=b[ nc ]/a->row[nc][nc];
	double sum;
	for(int i=nc-1;i>=1;i--)
    {
        sum=0;                	        
        for(int j=i+1;j<=nc;j++)
        {
        	sum=sum+a->row[i][j]*x[j];
        }
        x[i]=(b[i]-sum)/a->row[i][i];
    }    
	return x;			
}

complex csqrt(complex z1,int id)
{

	complex i(0,1),a,b,zr,zi;
	a=z1.re();
	
	b=z1.im();
	if(id==1)
	{
		zr = sqrt(  0.5*a+0.5*sqrt(powc(a,2)+powc(b,2))    );
		zi =  sqrt(  -0.5*a+0.5*sqrt(powc(a,2)+powc(b,2))   );				  
	}

	if(id==2)
	{
		zr =  sqrt(   0.5*a+0.5*sqrt(powc(a,2)+powc(b,2))   );
		zi = -sqrt(  -0.5*a+0.5*sqrt(powc(a,2)+powc(b,2))   );	
	}

	if(id==3)
	{
	   zr = -powc( 0.5*a+0.5*powc(a*a+b*b,0.5) , 0.5  );
	   zi =  powc(-0.5*a+0.5*powc(a*a+b*b,0.5) , 0.5  );	
	 }

	if(id==4)
	{
		zr =- sqrt(    0.5*a+0.5*sqrt(powc(a,2)+powc(b,2))  );
		zi =- sqrt(   -0.5*a+0.5*sqrt(powc(a,2)+powc(b,2))  );
	}
	return zr+zi*i;	
}





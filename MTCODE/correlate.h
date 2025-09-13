#ifndef MY_UTIL_H
#define MY_UTIL_H

#include <stdlib.h>
#include <math.h>
//#include <malloc.h>
#include <stdio.h>
#include <sys/file.h>
#include <string.h>
#include "tdmt_invb.h"



#ifndef PI
#define PI        _pi_()            /* pi = 3.14...                     */
#endif


#ifndef pi
#define pi        _pi_()            /* pi = 3.14...                     */
#endif


#ifndef NR_END
#define NR_END 1 
#endif 

#ifndef FREE_ARG
#define FREE_ARG char*
#endif



double _PI_(void); 
double _pi_(void); 

int load_file_example(void);
void save_file_example(void);



class  complex
{
   public:
   complex(double,double);
   complex(double);
   complex();
   ~complex();
   
   void setRe(double);
   void setIm(double);
   
   double re(void);
   double im(void);
     
   friend double real(const complex);
   friend double imag(const complex);

   friend  complex operator+(const complex ,const complex  );
   friend  complex operator+(const complex ,const double  );
   friend  complex operator+(const double  a,const complex  b);
    
   friend  complex operator-(const complex ,const complex  );
   friend  complex operator-( const complex  a,const double  b);
   friend  complex operator-( const double   a,const complex  b);
           complex operator-(void);

    
   friend  complex operator*(const complex ,const complex  );
   friend  complex operator*(const complex ,const double  ) ;   
   friend  complex operator*(const double ,const complex  ) ;   

   friend  complex operator*(const complex ,const int  ) ;   
   friend  complex operator*(const int ,const complex  ) ;   
   
   friend  complex operator/(const complex ,const complex  );
   friend  complex operator/(const complex ,const double );
   friend  complex operator/(const double ,const complex  );
   friend  complex operator/(const complex ,const int );
   friend  complex operator/(const int ,const complex  );
   
   
   friend  complex operator^( const complex z, int n); 
   friend  complex operator^( const complex z, double n); 

   friend  complex operator^(  complex  z1, complex  z2); 

   
    
   friend  complex conj(complex z);
           complex conj();
           
   friend  complex sqrt( complex z); 
   friend  double  abs ( complex z);

   
   friend  complex sin(complex z);  
   friend  complex cos(complex z);    
   friend  complex tan(complex z);
   friend  complex exp(complex z);
  	friend  complex  acos ( complex z);

      
   friend  complex powc(complex z1,complex z2);
   friend  complex powc(complex z,double a);
   friend  complex powc(complex z,int a);
   
   friend  complex log(complex z);
   double arg(); 
   
   void  operator=(const complex b);
   void  operator=(const double b); 
   void  operator=(const float b); 
   void  operator=(const int b); 
   
   void  print();
   void  print(const char *str);
   void  print_small(int exp);
   void  print_big(int exp);

 private:
   double r;
   double i;
};

typedef class complex complex;
const complex I(0,1);

int load_d(FILE *in, double *numb);
int load_s(FILE *in, char *string);
int load_i(FILE *in, int *numb);
 
void nrerror(const char error_text[]); 
float   *allocateVectorf(long n);
double  *allocateVectord(long n); 
int     *allocateVectori(long n);
complex *allocatevectorc(long n); 


void swap(double *element1Ptr,double *element2Ptr);
void nrerror(const char error_text[]); 
void normalize(float v[3]) ;
void normcrossprod(float v1[3], float v2[3], float out[3]) ;


typedef class vectord vectord;


class  vectord
{
   public:
   vectord(double a,double b,double dx);
   vectord(double*,int);      
   vectord(int);      
   vectord(){};      
   ~vectord();
   
     
   double max();  
   double min();
   friend double max(vectord&);  
   friend double min(vectord&);  

   friend  vectord sort(vectord a);   
   friend  vectord cos (vectord &z); 
   friend  vectord sin (vectord &z);
   friend  vectord tan (vectord &z);   
   friend  vectord sqrt(const vectord &z);

   friend  vectord log(vectord &a,double base);
   friend  vectord log(const vectord &);
   friend  vectord abs(vectord x);
   friend  vectord pow_vd(const vectord &a,int n);
   friend  double norm( vectord z);
                  
   friend  vectord operator-(const vectord &,const vectord & );   
   friend  vectord operator+(const vectord &,const vectord & );    
   
   friend  vectord operator*(double,const vectord & );
   friend  vectord operator*(const vectord &, double);
   friend  double  operator*(const vectord &,const vectord & );
   friend  double  dot(const vectord &,const vectord & );
    
      
   vectord operator-( void); 
   double  & operator[](int) ;
  	void  operator=(const vectord &) ;
   int   length(void);   
   vectord  append(vectord &); 
   vectord  append(double a);
   
   void  print();
   void  print(const char*);
  	void  table(double a,double b,double dz);
  	void  zeros(int n);
  	void  set_dim(int);
	   
   private:


  	float   *allocateVectorf(long n);
  	double  *allocateVectord(long n);  
   double *xi;
   int dim;
   
};


typedef class vectorc vectorc;

class  vectorc
{
   public:
   vectorc(complex a,complex b,double dz);
   vectorc(complex*,int);      
   vectorc(int);      
  	vectorc(){};      
   ~vectorc();
   
   friend  double norm( vectorc &z);
   friend  vectorc log(vectorc &a);
   friend  vectorc cos (vectorc &z); 
   friend  vectorc sin (vectorc &z);
   friend  vectorc tan (vectorc &z);   
   friend  vectorc sqrt(vectorc &z);
   friend  vectord abs(vectorc &z);
       
   friend  vectorc operator-(const vectorc &,const vectorc & );   
   friend  vectorc operator+(const vectorc &,const vectorc & );    
   friend  vectorc operator*(complex,const vectorc & );
  	friend  vectorc operator*(const vectorc & a,complex scalar);   
   friend  complex operator*(const vectorc &,const vectorc & );
   friend  vectorc operator*(double scalar, const vectorc & a );
  	friend  vectorc operator*(const vectorc & a,double scalar);       
   friend  complex dot(const vectorc &,const vectorc & );
       
   complex  & operator[](int) ;
   void operator=( vectorc a) ; 
   vectorc operator-(void);   

   int   length(void);
   void  setdim(void);
   void  append(vectorc &); 
  	void  append(complex A); 
  	void  append(double a); 
   
   void  create(int n);
   void  zeros(int n);   
   void  print();
   void  print(const char*);
   
 private:
  	void nrerror(const char error_text[]);  
  	complex *allocateVectorc(long n); 
 
   complex *xi;
   int dim;
   
};




typedef class vectori vectori; 
void    swap(int *element1Ptr,int *element2Ptr);


class  vectori
{
   public:
   vectori(int a,int b);
   vectori(int*,int);   
   vectori(int);      
   vectori(){};
   ~vectori();
   
   friend  double norm( vectori z);
     
   int max( );  
   int min( );  
   void zeros(int n);   
   friend  vectori sort(vectori a);
   
   friend  vectord cos (vectori &z); 
   friend  vectord sin (vectori &z);
   friend  vectord tan (vectori &z);   
   friend  vectord sqrt(vectori &z);
   
   friend  vectord log(vectori &a,double base);
   friend  vectord log(vectori &a);

   friend  vectori intersect(vectori a,vectori b);      
   friend  vectori operator-(const vectori &,const vectori & );   
   friend  vectori operator+(const vectori &,const vectori & );       
   friend  vectori operator*(int,const vectori & );
   friend  vectori operator*(const vectori &, int);
   
   friend  int     operator*(const vectori &,const vectori & );
   
   friend  int     dot( const vectori & a , const vectori & b);
       
   friend  vectori pow_vi(const vectori &, const int ); 
   friend  vectord pow_vi(const vectori &, const double ); 

               
   int  & operator[](int) ;
   void operator=(const  vectori &);

   int   length(void);
   void  setdim(void);
   void  append(vectori); 
   void  append(int a);
   
   void  print();
   void  print(const char*);
   
 private:
   int *allocateVectori(long n); 
   int *xi;
   int  dim;
   
};



class matrixi
{
    public:
    matrixi(int n, int m);
    matrixi(int n);  
    matrixi(){};     
    ~matrixi();    

    
    friend  matrixi  operator-(const matrixi &,const matrixi & );       
    friend  matrixi  operator*(const matrixi &, const matrixi & );
    friend  matrixi  operator*(int,const matrixi & );
	friend  matrixi  operator*(const matrixi & ,int);
    friend  matrixi  operator+(const matrixi &, const matrixi & );
    
    void   operator=(matrixi a);              
    vectori  operator[](int i);
    
    int getnrow(void);
    int getncol(void);
    
    vectori  getrow(void);
    vectori  getcol(void);
    
    void print(void);
    void print(const char*);
    void zeros(int n, int m);

            
    private:	    
    vectori *row;    
  	 int nr;		
	 int nc; 
};



typedef class matrixi matrixi;



class matrixd
{
    public:
    matrixd(int n, int m);
    matrixd(int n);  
    matrixd(){};     
    ~matrixd();    

    
    friend  matrixd  operator-(const matrixd &,const matrixd & );       
    friend  matrixd  operator*(const matrixd &, const matrixd & );
    friend  matrixd  operator*(double,const matrixd & );
  	 friend  matrixd  operator*(const matrixd & ,double);
    friend  matrixd  operator+(const matrixd &, const matrixd & );
    

    void   operator=(matrixd a);  
        
    
    vectord  operator[](int i);
    
    int getnrow(void);
    int getncol(void);
    
    vectord  getrow(void);
    vectord  getcol(void);
    
    void print(void);
    void print(const char*);
    vectord linearSystem(vectord );
    
    void zeros(int n, int m);

            
    private:	    
    vectord *row;    
  	 int nr;		
	 int nc; 
};



typedef class matrixd matrixd;





double LSHIFT(int m,int k);
double RSHIFT(int m,int k);
      
//      Double precision for the trigonometric recurrences.

void my_fft(vectorc DAT,int nn,int isign);

#ifdef __cplusplus
extern "C" {
#endif

void correl(int n,vectorc data1, vectorc data2, vectorc data3);

#ifdef __cplusplus
}
#endif


extern "C" int correlate(struct DATA *ss,struct GREEN *gg,int i,int np2);

extern "C" void readhelm(char *in,int *N,int *NT,float *DT,float *vec1);


#endif

#include"interpolate_helm.h"


void main( int argc, char *av[] )
{

    char gf_name[500];
    char out_name[500];
    double z_src,R;
    int R1,R2;

        
    
    strcpy(gf_name,av[1]);


    z_src=atof(av[2]);
    R1   =atoi(av[3]);
    R2   =atoi(av[4]);



    R   =atof(av[5]);


    strcpy(out_name,av[6]);

    
    
    interpolate_gf(gf_name,z_src,R1,R2,R,out_name);


//	 for( int j=0;j<10;j++)
//    printf("%s\n",str_name_splited[j]);


}


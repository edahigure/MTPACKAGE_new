#include"interpolate_helm.h"
#include<string.h>



void main( int argc, char *av[] )
{

    char dir[500];
    double z_src,R;
    char outfile[500];

    strcpy(outfile,av[1]);
    strcpy(dir,av[2]);
    R=atof(av[3]);
    z_src=atof(av[4]);


    printf("%s %s %f  %f\n",outfile,dir,R,z_src);
    

//    z_src=33.33;
//    R=261.45;


    interpolate_gf_disp(outfile,dir,R,z_src);


//	 for( int j=0;j<10;j++)
//    printf("%s\n",str_name_splited[j]);


}


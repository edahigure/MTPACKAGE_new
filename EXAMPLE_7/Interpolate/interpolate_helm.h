#include"readhelm.h"
#include<stdlib.h>
#include<math.h>


#include <stdio.h>
#include <ctype.h>

#define FORM1a "%8d\n"
#define FORM1b "%8d      %s\n"
#define FORM2  "%s\n"
#define FORM3  "    %11.6e    %11.6e      0  0  0.00\n"
#define FORM4a "%8d  %8.5f %11.4e\n"
#define TRUE 1
#define FALSE 0

int chkform_B(char *f_form,char *c_form,int *f_width);

int interpolate_gf(char outfile[300],char dir[500],double R,double z_src);
int interpolate_gf_disp(char outfile[300],char dir[500],double R,double z_src);


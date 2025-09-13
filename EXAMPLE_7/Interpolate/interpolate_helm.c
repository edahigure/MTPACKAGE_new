/* Uses previously determined Green's functions in D. Helmbergers format*/

//gcc interpolate_helm.c readhelm.c -o interpolate_helm


#include"interpolate_helm.h"

int interpolate_gf(char outfile[300],char dir[500],double R,double z_src)
{
    double x,y;

    float  *tmp_1,*tmp_2,*tmp_3,*tmp_4,*tmp_5,*dt,junk;
    int *npts;
    int N_BIG,N,vsize,ntr,nt;
    FILE  *fd;

    char line[300];

    char infile_1[300];
    char infile_2[300];
    char infile_3[300];
    char infile_4[300];


    float *pv;

    float offset=0.0, t0=0.0, mul=1.0;

    char c_form[512];
    char form[32]= "(6e14.7)";
    int perline, cnt, left, f_width,nread;

    sprintf(infile_1,"%s/cs%03dd%03d",dir,(int)floor(R),(int)floor(z_src));
    sprintf(infile_2,"%s/cs%03dd%03d",dir,(int)floor(R)+1,(int)floor(z_src));
    sprintf(infile_3,"%s/cs%03dd%03d",dir,(int)floor(R)+1,(int)floor(z_src)+1);
    sprintf(infile_4,"%s/cs%03dd%03d",dir,(int)floor(R),(int)floor(z_src)+1);

    printf("%s\n",infile_1);
    printf("%s\n",infile_2);
    printf("%s\n",infile_3);
    printf("%s\n",infile_4);

    x=R-floor(R);
    y=z_src-floor(z_src);
//    printf("x:%f  y:%f\n",x,y);

    N_BIG=10000;

    npts=(int *)malloc(sizeof(int)*10);
    dt  =(float *)malloc(sizeof(float)*10);

    tmp_1=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );
    tmp_2=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );
    tmp_3=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );
    tmp_4=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );
    tmp_5=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );

    readhelm(infile_1,&ntr,npts,dt,tmp_1);    /*Open and Read Green's Func*/
    readhelm(infile_2,&ntr,npts,dt,tmp_2);    /*Open and Read Green's Func*/
    readhelm(infile_3,&ntr,npts,dt,tmp_3);    /*Open and Read Green's Func*/
    readhelm(infile_4,&ntr,npts,dt,tmp_4);    /*Open and Read Green's Func*/

    nt=npts[0];

    for(int k=0;k<nt*ntr;k++)
    {
        tmp_5[k]=(1.0-x)*( (1.0-y)*tmp_1[k] +y*tmp_4[k])+x*((1.0-y)*tmp_2[k]+y*tmp_3[k]);
//         tmp_5[k]=tmp_1[k];
//        printf("k[%d]:%e  %e  %e  %e  %e\n",k,tmp_1[k],tmp_2[k],tmp_3[k],tmp_4[k],tmp_5[k]);
    }
    printf("ntr:%d dt:%f npts:%d\n",ntr,dt[0],npts[0]);

//    strcpy(outfile,"cs_interpolate");

    if( (fd=fopen( outfile, "w" ))==NULL){
        printf( "%s NOT FOUND\n", infile_1 ) ;
        return -1;
    }

    perline = chkform_B(form,c_form,&f_width);
    printf("perline:%d\n",perline);

    fprintf(fd,FORM1a,ntr);
    fprintf(fd,FORM2,form);
//    fprintf(fd,FORM3,offset,t0);
    fprintf(fd,FORM3,(double)R,(double)z_src);
    fprintf(fd,FORM4a,nt,dt[0],mul);

    int cont=0;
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
           fprintf(fd,FORM3,(double)R,(double)z_src);
           fprintf(fd,FORM4a,nt,dt[0],mul);
        }
    }
    fclose(fd); 
}



int interpolate_gf_disp(char outfile[300],char dir[500],double R,double z_src)
{
    double x,y;

    float  *tmp_1,*tmp_2,*tmp_3,*tmp_4,*tmp_5,*dt,junk;
    int *npts;
    int N_BIG,N,vsize,ntr,nt;
    FILE  *fd;

    char line[300];

    char infile_1[300];
    char infile_2[300];
    char infile_3[300];
    char infile_4[300];


    float *pv;

    float offset=0.0, t0=0.0, mul=1.0;

    char c_form[512];
    char form[32]= "(6e14.7)";
    int perline, cnt, left, f_width,nread;

    sprintf(infile_1,"%s/cs%03dd%03d.disp",dir,(int)floor(R),(int)floor(z_src));
    sprintf(infile_2,"%s/cs%03dd%03d.disp",dir,(int)floor(R)+1,(int)floor(z_src));
    sprintf(infile_3,"%s/cs%03dd%03d.disp",dir,(int)floor(R)+1,(int)floor(z_src)+1);
    sprintf(infile_4,"%s/cs%03dd%03d.disp",dir,(int)floor(R),(int)floor(z_src)+1);

    printf("%s\n",infile_1);
    printf("%s\n",infile_2);
    printf("%s\n",infile_3);
    printf("%s\n",infile_4);

    x=R-floor(R);
    y=z_src-floor(z_src);
//    printf("x:%f  y:%f\n",x,y);

    N_BIG=10000;

    npts=(int *)malloc(sizeof(int)*10);
    dt  =(float *)malloc(sizeof(float)*10);

    tmp_1=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );
    tmp_2=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );
    tmp_3=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );
    tmp_4=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );
    tmp_5=(float *)malloc((size_t) ( 8*N_BIG*sizeof(float) ) );

    readhelm(infile_1,&ntr,npts,dt,tmp_1);    /*Open and Read Green's Func*/
    readhelm(infile_2,&ntr,npts,dt,tmp_2);    /*Open and Read Green's Func*/
    readhelm(infile_3,&ntr,npts,dt,tmp_3);    /*Open and Read Green's Func*/
    readhelm(infile_4,&ntr,npts,dt,tmp_4);    /*Open and Read Green's Func*/

    nt=npts[0];

    for(int k=0;k<nt*ntr;k++)
    {
        tmp_5[k]=(1.0-x)*( (1.0-y)*tmp_1[k] +y*tmp_4[k])+x*((1.0-y)*tmp_2[k]+y*tmp_3[k]);
//         tmp_5[k]=tmp_1[k];
//        printf("k[%d]:%e  %e  %e  %e  %e\n",k,tmp_1[k],tmp_2[k],tmp_3[k],tmp_4[k],tmp_5[k]);
    }
    printf("ntr:%d dt:%f npts:%d\n",ntr,dt[0],npts[0]);

//    strcpy(outfile,"cs_interpolate");

    if( (fd=fopen( outfile, "w" ))==NULL){
        printf( "%s NOT FOUND\n", infile_1 ) ;
        return -1;
    }

    perline = chkform_B(form,c_form,&f_width);
    printf("perline:%d\n",perline);

    fprintf(fd,FORM1a,ntr);
    fprintf(fd,FORM2,form);
//    fprintf(fd,FORM3,offset,t0);
    fprintf(fd,FORM3,(double)R,(double)z_src);
    fprintf(fd,FORM4a,nt,dt[0],mul);

    int cont=0;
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
           fprintf(fd,FORM3,(double)R,(double)z_src);
           fprintf(fd,FORM4a,nt,dt[0],mul);
        }
    }
    fclose(fd); 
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



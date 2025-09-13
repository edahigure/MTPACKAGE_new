
int split_name_helm(int *R,int *z_src,char *str_name_cp)
{
    
    char * pch;
    char str_name[300];
    char str_time[10][300];
    
    strcpy(str_name,str_name_cp);
    printf("%s\n",str_name);


    pch = strtok (str_name,"cs d .");

    strcpy(str_time[0],pch);
    printf("%d: %s\n",0,pch);
    for(int k=1;k<2;k++)
    {
        pch = strtok (NULL, "cs d .");        
        strcpy(str_time[k],pch);

        printf("%d: %s\n",k,pch);


    }

    *R=atoi(str_time[0]);     
    *z_src=atoi(str_time[1]);
    return 1;
    
}



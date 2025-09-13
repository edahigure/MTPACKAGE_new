#include	<stdio.h>
#include	<stdlib.h>
#include	"../h/igl.h"
#include	"stdplt.h"
#include "err.h"



#define ARGS	a1,a2,a3,a4,a5,a6

void err(type,fmt,ARGS)
int type,ARGS;
char *fmt;
{
	switch(type)
	   {
		case WARN:	/* warning, not fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,ARGS);
			break;
		case CONT:	/* continuation, not fatal */
			fprintf(stderr,"\t");
			fprintf(stderr,fmt,ARGS);
			break;
		case FATAL:	/*  fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,ARGS);
			fprintf(stderr,"stdplt: FATAL error\n");
			exit(-1);
			break;
	   }
	fprintf(stderr,"\n");
}

int err_0(int type,char *fmt)
{
	switch(type)
	   {
		case WARN:	/* warning, not fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,"%s",fmt);
			break;
		case CONT:	/* continuation, not fatal */
			fprintf(stderr,"\t");
			fprintf(stderr,"%s",fmt);
			break;
		case FATAL:	/*  fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,"%s",fmt);
			fprintf(stderr,"stdplt: FATAL error\n");
			exit(-1);
			break;
	   }
	fprintf(stderr,"\n");
   }


int err_1(int type,char *fmt,int a1)
{
	switch(type)
	   {
		case WARN:	/* warning, not fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1);
			break;
		case CONT:	/* continuation, not fatal */
			fprintf(stderr,"\t");
			fprintf(stderr,fmt,a1);
			break;
		case FATAL:	/*  fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1);
			fprintf(stderr,"stdplt: FATAL error\n");
			exit(-1);
			break;
	   }
	fprintf(stderr,"\n");
}


int err_2(int type,char *fmt,int a1,int a2)
{
	switch(type)
	   {
		case WARN:	/* warning, not fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1,a2);
			break;
		case CONT:	/* continuation, not fatal */
			fprintf(stderr,"\t");
			fprintf(stderr,fmt,a1,a2);
			break;
		case FATAL:	/*  fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1,a2);
			fprintf(stderr,"stdplt: FATAL error\n");
			exit(-1);
			break;
	   }
	fprintf(stderr,"\n");
}


int err_3(int type,char *fmt,int a1,int a2,int a3)
{
	switch(type)
	   {
		case WARN:	/* warning, not fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1,a2,a3);
			break;
		case CONT:	/* continuation, not fatal */
			fprintf(stderr,"\t");
			fprintf(stderr,fmt,a1,a2,a3);
			break;
		case FATAL:	/*  fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1,a2,a3);
			fprintf(stderr,"stdplt: FATAL error\n");
			exit(-1);
			break;
	   }
	fprintf(stderr,"\n");
}


int err_4(int type,char *fmt,int a1,int a2,int a3,int a4)
{
	switch(type)
	   {
		case WARN:	/* warning, not fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1,a2,a3,a4);
			break;
		case CONT:	/* continuation, not fatal */
			fprintf(stderr,"\t");
			fprintf(stderr,fmt,a1,a2,a3,a4);
			break;
		case FATAL:	/*  fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1,a2,a3,a4);
			fprintf(stderr,"stdplt: FATAL error\n");
			exit(-1);
			break;
	   }
	fprintf(stderr,"\n");
}


int err_5(int type,char *fmt,int a1,int a2,int a3,int a4,int a5)
{
	switch(type)
	   {
		case WARN:	/* warning, not fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1,a2,a3,a4,a5);
			break;
		case CONT:	/* continuation, not fatal */
			fprintf(stderr,"\t");
			fprintf(stderr,fmt,a1,a2,a3,a4,a5);
			break;
		case FATAL:	/*  fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1,a2,a3,a4,a5);
			fprintf(stderr,"stdplt: FATAL error\n");
			exit(-1);
			break;
	   }
	fprintf(stderr,"\n");
}

int err_6(int type,char *fmt,int a1,int a2,int a3,int a4,int a5,int a6)
{
	switch(type)
	   {
		case WARN:	/* warning, not fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1,a2,a3,a4,a5,a6);
			break;
		case CONT:	/* continuation, not fatal */
			fprintf(stderr,"\t");
			fprintf(stderr,fmt,a1,a2,a3,a4,a5,a6);
			break;
		case FATAL:	/*  fatal */
			fprintf(stderr,"stdplt: ");
			fprintf(stderr,fmt,a1,a2,a3,a4,a5,a6);
			fprintf(stderr,"stdplt: FATAL error\n");
			exit(-1);
			break;
	   }
	fprintf(stderr,"\n");
}



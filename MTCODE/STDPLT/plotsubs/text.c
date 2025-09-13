#include	<stdio.h>
#include	"../h/igl.h"

#include	"stdplt.h"
#include"output.h"

extern struct frameinfo *frames, *cfr;
extern struct globalinfo glplot;
extern float PIXINCH, INCHPIX;


char xfr_line[1024];

#define ARGS	a1,a2,a3,a4,a5,a6
void text(xinch,yinch,fmt,ARGS)
float xinch,yinch;
char *fmt;
int ARGS;
   {
	int ix,iy;
//   fprintf(stderr,"PIXINCH :%f  INCHPIX:%f\n",PIXINCH,INCHPIX);
	ix = (int) (xinch*PIXINCH);
	iy = (int) (yinch*PIXINCH);
	sprintf(xfr_line,fmt,ARGS);
	output14(IGL_TEXT,ix,iy,xfr_line);
   }

void utext(xuser,yuser,fmt,ARGS)
float xuser,yuser;
char *fmt;
int ARGS;
   {
	int ix,iy;
	float xinch,yinch;
	xinch = XSCL(xuser);
	yinch = YSCL(yuser);
	ix = (int) (xinch*PIXINCH);
	iy = (int) (yinch*PIXINCH);
	sprintf(xfr_line,fmt,ARGS);
	output14(IGL_TEXT,ix,iy,xfr_line);
   }


void plotlabel(fmt,ARGS)
char *fmt;
int ARGS;
   {
	sprintf(xfr_line,fmt,ARGS);
	output3(IGL_PLOTLABEL,xfr_line);
   }

void settextangle(angle)
float angle;
   {
	int iang;
	while(angle >  180.0) angle -= 360.0;
	while(angle < -180.0) angle += 360.0;
	iang= (int)(ANGLENORM * angle/360.0);
	output8(IGL_SETTEXTANGLE,iang);
   }

void settextsize(size)
float size;
   {
	int isize;
	isize= (int)(FLOATNORM * size);
	output8(IGL_SETTEXTSIZE,isize);
   }

void settextfont(ifont)
int ifont;
   {
	ifont &= 0xff;
	output4(IGL_SETTEXTFONT,ifont);
   }

void settextcenter(hpos,vpos)
int hpos, vpos;
   {
	int pos;

	pos= ((vpos & 0xf)<<4) | (hpos & 0xf);
	output4(IGL_TEXTCENTER,pos);
   }

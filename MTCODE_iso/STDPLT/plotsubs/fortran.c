#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include	"polygon.h"
#include	"text.h"
#include	"table.h"
#include	"scale.h"
#include"symbol.h"
#include"erase.h"
#include"output.h"
#include"plot.h"

int setframe(register int ifr);
int freeframe(register int ifr);
int pushframe(void);
int popframe(void);
void framecopy(register char *in,register char *out,register int n);
int dumpframe(int ifr);
int pushglobal(void);
int popglobal(void );
int dumpglobal(void);
extern int lnblnk_();


/*#include <malloc.h>*(


extern lnblnk_();

/************************************************************************/
/*
	Routines that require a DIFFERENT calling sequence.
	Due to the differences in C and FORTRAN, the following
	routines have a DIFFERENT calling sequence in FORTRAN that
	they do in C.
*/

/*::	DIFFERENT CALLING CONVENTION.	::*/
/*::	polyfilln
	polyfilln (npoly, npts, ind, vertices)
		where:
			npoly:		number of polygons.
			npts(npoly):	array containing # points per polygon.
			ind(npoly):	array containing index in vertices
					of the start of the polygon.
			vertices(2,n)	array of (x,y) vertices.
::*/

int polyfilln_ (npoly, npts, ind, vertices)
int *npoly, *npts, *ind;
float *vertices;
{
	float **pvert, **p;
	int i;
	if ( (pvert = (float**)malloc(*npoly*sizeof(float))) == NULL ) {
		fprintf (stderr, "unable to malloc in polyfilln_\n");
		exit(1);
	}
	p = pvert;
	for (i=0; i<*npoly; i++) {
		*p++ = vertices+(2*(ind[i]-1));
	}
	i = polyfilln (*npoly, npts,(struct fltpolygon **) pvert);
	free(pvert);
	return( i );
}

/*::	DIFFERENT CALLING CONVENTION.	::*/
/*::	upolyfilln
	polyfilln (npoly, npts, ind, vertices)
		where:
			npoly:		number of polygons.
			npts(npoly):	array containing # points per polygon.
			ind(npoly):	array containing index in vertices
					of the start of the polygon.
			vertices(2,n)	array of (x,y) vertices.
::*/







int upolyfilln_ (npoly, npts, ind, vertices)
int *npoly, *npts, *ind;
float *vertices;
{
	float **pvert, **p;
	int i;
	if ( (pvert = (float**)malloc(*npoly*sizeof(float))) == NULL ) {
		fprintf (stderr, "unable to malloc in polyfilln_\n");
		exit(1);
	}
	p = pvert;
	for (i=0; i<*npoly; i++) {
		*p++ = vertices+(2*(ind[i]-1));
	}
	i = upolyfilln (*npoly, npts, (struct fltpolygon **)pvert);
	free(pvert);
	return( i );
}

/*::	RESTRICTED CALLING CONVENTION.		::*/
/*::	Print a simple text string ONLY.	::*/
/*::	NO formatting done.			::*/




void text_ (px,py,str,islen)
float *px,*py;
char *str;
int *islen;
{
	int i;
	char *p;
	i = lnblnk_ (str,islen);
	if ((p = (char *) malloc (i+1)) == NULL) {
		fprintf (stderr, "unable to malloc in text_\n");
		exit(1);
	}
	strncpy (p,str,i);
	*(p+i) = '\0';
	text_0(*px,*py,p);
	free(p);
}






/*::	RESTRICTED CALLING CONVENTION.		::*/
/*::	Print a simple text string ONLY.	::*/
/*::	NO formatting done.			::*/
void utext_ (px,py,str,islen)
float *px,*py;
char *str;
int *islen;
{
	int i;
	char *p;
	i = lnblnk_ (str,islen);
	if ((p = (char *) malloc (i+1)) == NULL) {
		fprintf (stderr, "unable to malloc in utext_\n");
		exit(1);
	}
	strncpy (p,str,i);
	*(p+i) = '\0';
	utext_0(*px,*py,p);
	free(p);
}

/*::	RESTRICTED CALLING CONVENTION.		::*/
/*::	Print a simple text string ONLY.	::*/
/*::	NO formatting done.			::*/





void plotlabel_ (str,islen)
char *str;
int *islen;
{
	int i;
	char *p;
	i = lnblnk_ (str,islen);
	if ((p = (char *) malloc (i+1)) == NULL) {
		fprintf (stderr, "unable to malloc in plotlabel_\n");
		exit(1);
	}
	strncpy (p,str,i);
	*(p+i) = '\0';
	plotlabel_0(p);
	free(p);
}

/************************************************************************/
/*
	Identical FORTRAN interludes to C routines.	
	FORTRAN interludes use standard FORTRAN conventions.
	Arguments should be as follows:
	C expects:	FORTRAN uses: 	Conversion in interulude:
	------------------------------------------------------------
	int		INTEGER		int *	->	int
	float		REAL		float *	->	float
	float *		REAL		no conversion required
	char *		CHARACTER	copy and null terminate
	int[]		INTEGER array	no conversion required
	float[]		REAL array	no conversion required
	return( int )	INTEGER func	no conversion required
*/	




int defbwbrush_ (pibrush,pipat,pimode)
float *pibrush,*pipat,*pimode;
{	return( defbwbrush(*pibrush,*pipat,*pimode) );	}

int defcbrush_ (pibrush,picolor)
float *pibrush,*picolor;
{	return( defcbrush(*pibrush,*picolor) );	}

int defbrush_ (pibrush,pipat,pimode,picolor)
float *pibrush,*pipat,*pimode,*picolor;
{	return( defbrush(*pibrush,*pipat,*pimode,*picolor) );	}



int setbrush_ (pibrush)
int *pibrush;
{	return( setbrush(*pibrush) );	}


int setbrushpat_ (pipat)
int *pipat;
{	return( setbrushpat(*pipat) );	}





int setbrushmode_ (pimode)
int *pimode;
{	return( setbrushmode(*pimode) );}


int setbrushcolor_ (picolor)
int *picolor;
{	return( setbrushcolor(*picolor) );}



int getbrush_ (void)
{	return( getbrush() );		}


int getbrushpat_ (void)
{	return( getbrushpat() );	}


int getfillmode_ (void)
{	return( getfillmode() );	}



int getbrushmode_ (void)
{	return( getbrushmode() );	}

int getbrushcolor_ (void)
{	return( getbrushcolor() );	}


int defcolor_ (picolor,pr,pg,pb)
int *picolor,*pr,*pg,*pb;
{	return( defcolor(*picolor,*pr,*pg,*pb) );	}



int getpencolor_ (void)
{	return( getpencolor() );	}


int getcolor_ (void)
{	return( getcolor() );		}











int setdash_ (pidash)
int *pidash;
{	return( setdash(*pidash) );	}

int getdash_ (void)
{	return( getdash() );		}

int defpattern_ (ipat,bits)
int *ipat,*bits;
{	return( defpattern(*ipat,bits) );		}

void boxfill_ (px1, py1, px2, py2)
float *px1,*py1,*px2,*py2;
{	boxfill (*px1,*py1,*px2,*py2);	}


int defdash_ (pidash,pon1,poff1,pon2,poff2)
int *pidash;
float *pon1,*poff1,*pon2,*poff2;
{	return( defdash(*pidash,*pon1,*poff1,*pon2,*poff2) );	}



void uboxfill_ (px1, py1, px2, py2)
float *px1,*py1,*px2,*py2;
{	boxfill (*px1,*py1,*px2,*py2);	}






int polyfill_ (vl,np)
struct fltpolygon *vl;
int *np;
{	return( polyfill(vl,*np) );	}




int upolyfill_ (vl,np)
struct fltpolygon *vl;
int *np;
{	return( upolyfill(vl,*np) );	}





int setframe_(ifr)
int *ifr;
{	return( setframe(*ifr) );	}

int freeframe_(ifr)
int *ifr;
{	return( freeframe(*ifr) );	}

int pushframe_(void)
{	return( pushframe() );		}

int popframe_(void)
{	return( popframe() );		}

int dumpframe_(ifr)
int *ifr;
{	return( dumpframe(*ifr) );	}








int pushglobal_(void)
{	return( pushglobal() );		}

int popglobal_(void)
{	return( popglobal() );		}




int dumpglobal_(void)
{	return( dumpglobal() );		}




void plot_ (px,py,pipen)
float *px,*py;
int *pipen;
{	plot(*px,*py,*pipen);		}

void uplot_ (px,py,pipen)
float *px,*py;
int *pipen;
{	uplot(*px,*py,*pipen);		}




void line_ (px1,py1,px2,py2)
float *px1,*py1,*px2,*py2;
{	line(*px1,*py1,*px2,*py2);	}

void uline_ (px1,py1,px2,py2)
float *px1,*py1,*px2,*py2;
{	uline (*px1,*py1,*px2,*py2);	}





void point_ (px,py)
float *px,*py;
{	point (*px,*py);		}

void upoint_ (px,py)
float *px,*py;
{	upoint (*px,*py);		}






void box_ (px1,py1,px2,py2)
float *px1,*py1,*px2,*py2;
{	box (*px1,*py1,*px2,*py2);	}

void ubox_ (px1,py1,px2,py2)
float *px1,*py1,*px2,*py2;
{	ubox (*px1,*py1,*px2,*py2);	}

void erase_(void )
{	erase();		}

void endplot_(void )
{	endplot();		}



void purge_(void )
{	purge();		}

void pause_(void )
{	pause();		}





void where_ (px,py)
float *px,*py;
{	where(px,py);			}



void uwhere_ (px,py)
float *px,*py;
{	uwhere(px,py);			}






int defbwpen_ (pipen,pifat,pidash,pimode)
float *pipen,*pifat,*pidash,*pimode;
{	return( defbwpen(*pipen,*pifat,*pidash,*pimode) );	}





int defcpen_ (pipen,pifat,pidash,picolor)
float *pipen,*pifat,*pidash,*picolor;
{	return( defcpen(*pipen,*pifat,*pidash,*picolor) );	}

int defpen_ (pipen,pifat,pidash,pimode,picfat,picdash,picolor)
float *pipen,*pifat,*pidash,*pimode,*picfat,*picdash,*picolor;
{	return( defpen(*pipen,*pifat,*pidash,*pimode,*picfat,*picdash,*picolor) ); }

int setpen_ (pipen)
int *pipen;
{	return( setpen(*pipen) );	}




int setpencolor_ (picolor)
int *picolor;
{	return( setpencolor(*picolor) );}


int setcolor_ (picolor)
int *picolor;
{	return( setcolor(*picolor) );	}






int setfat_ (pifat)
int *pifat;
{	return( setfat(*pifat) );	}







int setpenmode_ (pimode)
int *pimode;
{	return( setpenmode(*pimode) );	}

int getpen_ (void )
{	return( getpen() );		}



int getfat_ (void )
{	return( getfat() );		}



int getpenmode_ (void )
{	return( getpenmode() );		}



void setorig_ (px,py)
float *px,*py;
{	setorig(*px,*py);		}





void setscl_ (px,py)
float *px,*py;
{	setscl(*px,*py);		}

void setmin_ (px,py)
float *px,*py;
{	setmin(*px,*py);		}

void getorig_ (px,py)
float *px,*py;
{	getorig(px,py);			}

void getscl_ (px,py)
float *px,*py;
{	getscl(px,py);			}

void getmin_ (px,py)
float *px,*py;
{	getmin(px,py);			}

int symbol_ (px,py,pisym,psize,pangle)
int *pisym;
float *px,*py,*psize,*pangle;
{	return( symbol(*px,*py,*pisym,*psize,*pangle) );	}


int usymbol_ (px,py,pisym,psize,pangle)
int *pisym;
float *px,*py,*psize,*pangle;
{	return( usymbol(*px,*py,*pisym,*psize,*pangle) );	}




int getsymbol_ (symbolname,islen)
char *symbolname;
int *islen;
{
	int i;
	char *p;
	i = lnblnk_ (symbolname,islen);
	if ((p = malloc (i+1)) == NULL) {
		fprintf (stderr, "unable to malloc in getsymbol_\n");
		exit(1);
	}
	strncpy (p,symbolname,i);
	*(p+i) = '\0';
	i = getsymbol(p);
	free(p);
	return( i );
}




void settextangle_ (pangle)
float *pangle;
{	settextangle(*pangle);		}








void settextsize_ (psize)
float *psize;
{	settextsize(*psize);		}

void settextfont_ (pfont)
int *pfont;
{	settextfont(*pfont);		}

void settextcenter_ (ph,pv)
float *ph,*pv;
{	settextcenter(*ph,*pv);		}

void window_ (px1, py1, px2, py2)
float *px1,*py1,*px2,*py2;
{	window (*px1,*py1,*px2,*py2);	}



void uwindow_ (px1, py1, px2, py2)
float *px1,*py1,*px2,*py2;
{	uwindow (*px1,*py1,*px2,*py2);	}



void unwindow_(void )
{	unwindow();			}


/*
setpattern_ (pipat)
int *pipat;
{	setpattern(*pipat);		}
*/



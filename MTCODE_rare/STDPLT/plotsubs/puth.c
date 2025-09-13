#include	<stdio.h>

int puth(w,iop)
short w;
register FILE *iop;
   {
	register int i;
	register char *p;

	p= (char *) &w;
	for(i= sizeof(short); --i >= 0; )
		putc(*p++,iop);
	return( ferror(iop) );
   }

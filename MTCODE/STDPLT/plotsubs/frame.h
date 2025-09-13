#ifndef FRAMES
#define FRAMES

#include	<stdio.h>
#include	<stdlib.h>
#include	"../h/igl.h"
#include	"stdplt.h"
#include "output.h"
#include	"table.h"
#include "text.h"



struct frameinfo frames[NFRAME]	=
   {
	ACTIVE,			/* flags */
	0.0, 0.0,		/* origin */
	0.0, 0.0,		/* min */
	1.0, 1.0,		/* scale */
	0,0,GEN_XMAX,GEN_YMAX,	/* window */
	0.0,0.0,		/* current position */
	NULL			/* last frame */
   };

struct frameinfo *cfr	= &frames[0];	/* current frame */


struct globalinfo glbase	= {
	NULL,		/* struct	globalinfo *gl_pop	*/
	0,		/* int		gl_flags		*/

	0,		/* int		gl_pen			*/
	1,		/* int		gl_pencolor		*/
	FILL_OR,	/* int		gl_penmode		*/
	0,		/* int		gl_fat			*/
	0,		/* int		gl_idash		*/

	0,		/* int		gl_brush		*/
	2,		/* int		gl_brushcolor		*/
	FILL_OR,	/* int		gl_brushmode		*/
	1,		/* int		gl_brushpat		*/

	FILL_OR,	/* int		gl_rastermode		*/

	0,		/* int		gl_textfont		*/
	0,		/* int		gl_textcenter		*/
	0.1,		/* float	gl_textsize		*/
	0.0,		/* float	gl_textangle		*/
	DEFAULT_INTBYTES,/* int		gl_intbytes		*/
	DEFAULT_INTMIN,	/* int		gl_intmin		*/
	DEFAULT_INTMAX,	/* int		gl_intmax		*/
   };
struct globalinfo *glcur	= &glbase;

extern float PIXINCH, INCHPIX;


extern float PIXINCH, INCHPIX;
int setframe(register int ifr);
int freeframe(register int ifr);
int pushframe(void);
int popframe(void);
void framecopy(register char *in,register char *out,register int n);
int dumpframe(int ifr);
int pushglobal(void);
int popglobal(void );
int dumpglobal(void);

#endif

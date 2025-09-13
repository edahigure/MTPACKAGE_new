#include	"../h/igl.h"
#include"output.h"
#include"table.h"
extern struct globalinfo *glcur;


void erase(void )
{
	output1(IGL_ERASE);
}

void pause(void )
{
	output1(IGL_PAUSE);
}

void endplot(void )
{
	setintbytes(DEFAULT_INTBYTES);
	output1(IGL_ENDPLOT);
}

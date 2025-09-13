/* All output is channeled through here. If you want to change the program
 * to output somewhere else (say directly to AppleTalk), this is the routine
 * to modify.
 *
 * Entry points:
 *
 *	OpenOutput() 		Call this first.
 *	OutputF(format, args)	Formatted output
 *	CloseOutput()		Clean up
 */

#include "const.h"
#include "types.h"
#include <stdio.h>

void OpenOutput(void)
{
}

void OutputF(char *format,int i1,int  i2,int  i3,int  i4,int  i5,int  i6,int  i7,int  i8,int  i9,int  i10,int  i11,int  i12,int  i13,int  i14)
{
  printf(format, i1, i2, i3, i4, i5, i6, i7, i8, i9, i10, i11, i12, i13, i14);
}

void CloseOutput(void)
{
}

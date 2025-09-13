/*   All error messages are posted here. Warning() and Fatal() both take format
 * strings and arguments. Warning() returns after printing the message,
 * Fatal() calls Bye() so it does not return. Error message string can contain
 * but doesn't have to end with a newline.
 */

#include <stdio.h>

void  Bye();

void Warning(char *format,int i1,int i2,int i3,int i4,int i5,int i6,int i7,int i8,int i9)
{
  fprintf(stderr, format, i1, i2, i3, i4, i5, i6, i7, i8, i9);
  fprintf(stderr, "\n");
}


void Fatal(char *format,int i1,int i2,int i3, int i4,int i5,int i6,int i7,int i8,int i9)

{
  fprintf(stderr, format, i1, i2, i3, i4, i5, i6, i7, i8, i9);
  fprintf(stderr, "\n");
  Bye();
}

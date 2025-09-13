#include	"../h/igl.h"
struct fltpolygon { float  xv,  yv; };
struct intpolygon { int ixv, iyv; };
struct intpolygon polybuf[POLYBUFSIZE];


void boxfill(float x1,float y1,float x2,float y2);
void uboxfill(float x1,float y1,float x2,float y2);
int polyfill(struct fltpolygon *p,int np);
int upolyfill(struct fltpolygon *p,int np);
int polyfilln (int npoly,int nverts[],struct fltpolygon **verts);
int upolyfilln(int npoly,int nverts[],struct fltpolygon **verts);
struct intpolygon *getpolybuf(int n);
void freepolybuf(struct intpolygon *q);

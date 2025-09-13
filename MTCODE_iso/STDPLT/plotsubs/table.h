
int setfat(int ifat);
int setbrushpat(int ipat);
int getbrushpat(void);
int getfillmode(void);
int getfat(void);
int getpenmode(void);

int defpen(int ipen,int  ifat,int idash,int  imode,int icfat,int icdash,int icolor);

int defbwpen(int ipen,int ifat,int idash,int imode);
int defcpen(int ipen,int icfat,int icdash,int icolor);
int defbrush(int ibrush,int ipat,int imode,int icolor);
int defbwbrush(int ibrush,int ipat,int imode);
int defcbrush(int ibrush,int icolor);
int defpattern(int ipat,int bits[]);


int defdash(int idash,float on1,float off1,float on2,float off2);

int defcolor(int icolor,float  r,float   g,float   b);
int setpen(int ipen);

int setbrush(int  ibrush);
int getbrush(void);
int setdash(int  idash);
int getdash(void);
int setcolor(int icolor);
int setpencolor(int icolor);
int setbrushcolor(int icolor);
int getpencolor(void);
int getcolor(void);
int getbrushcolor(void);
int setpenmode(int imode);
int setbrushmode(int imode);
int getbrushmode(void);
int setrastmode(int imode);
void setintbytes(int nbytes);


int getpen(void);

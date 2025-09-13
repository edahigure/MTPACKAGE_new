STDLIB = ../

SOURCE = frame.c scale.c table.c err.c plot.c dot.c \
	text.c  polygon.c output.c erase.c symbol.c \
	puth.c fortran.c
FILES=	${SOURCE:%.c=%.o}

STDLIB = ../..

SYM = 	symbolname.h
HEADERS = ../h/igl.h stdplt.h
CFLAGS= -O 

echo ${STDLIB}

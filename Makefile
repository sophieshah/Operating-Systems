Makefile: mean.c mean.h
	cc -c mean.c
	ar cr libmath.a mean.o

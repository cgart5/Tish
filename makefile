## Chase Gartner
## makefile for Tish

tish: tish.o internal.o
	g++ tish.o internal.o -o tish

tish.o : tish.cpp internal.h internal.cpp
	g++ -c tish.cpp -o tish.o

internal.o: internal.h internal.cpp
	g++ -c internal.cpp -o internal.o




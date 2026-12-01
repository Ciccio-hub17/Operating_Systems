#
# Exercise 06 - Makefile (final version)
#
# Steps of the exercise:
#   1. compilation target only            -> all (and the .o rules)
#   2. + install: create ../bin (sibling of the working directory)
#      and move the executables into it
#   3. + clean: remove the object files
#   4. + distclean: clean + remove ../bin and its content
#   5. variables for compiler, options and file names
#
# Note: the file must be named "Makefile" (or "makefile"); a file
# with another name, e.g. Makefile.txt, requires make -f Makefile.txt
#

CC      = gcc
CFLAGS  = -Wall -Wextra -g
BINDIR  = ../bin
PROGS   = e05p01 e05p04verA e05p04verB

# default target: compile all the programs (source -> object ->
# executable, as required by exercise 05 part 02)
all: $(PROGS)

e05p01: e05p01.o
	$(CC) $(CFLAGS) -o e05p01 e05p01.o

e05p04verA: e05p04verA.o
	$(CC) $(CFLAGS) -o e05p04verA e05p04verA.o

e05p04verB: e05p04verB.o
	$(CC) $(CFLAGS) -o e05p04verB e05p04verB.o

e05p01.o: e05p01.c
	$(CC) $(CFLAGS) -c e05p01.c

e05p04verA.o: e05p04verA.c
	$(CC) $(CFLAGS) -c e05p04verA.c

e05p04verB.o: e05p04verB.c
	$(CC) $(CFLAGS) -c e05p04verB.c

# mkdir -p: no error if the directory already exists
install: all
	mkdir -p $(BINDIR)
	mv $(PROGS) $(BINDIR)

clean:
	rm -f *.o

distclean: clean
	rm -f $(PROGS)
	rm -rf $(BINDIR)

.PHONY: all install clean distclean

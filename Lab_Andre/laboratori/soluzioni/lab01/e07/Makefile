#
# Exercise 07 (optional) - Makefile for a multi-file project
#
#   make            build mycp (default target: all)
#   make test       build, then check the copies with cmp
#   make clean      remove object files and test copies
#   make distclean  clean + remove the executable
#
# Automatic variables:
#   $@  target of the rule
#   $<  first prerequisite
#   $^  all the prerequisites
#

CC      = gcc
CFLAGS  = -Wall -Wextra -g
TARGET  = mycp
OBJS    = main.o copy.o
TESTIN  = ../lab01e05in.txt

all: $(TARGET)

# link: the executable depends on all the object files
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# pattern rule: each object file depends on its source and on copy.h
# (modifying copy.h recompiles all the object files)
%.o: %.c copy.h
	$(CC) $(CFLAGS) -c $<

# copy a text file and a binary file (the executable itself) in both
# modes; cmp fails (and make stops) if a copy is different
test: $(TARGET)
	./$(TARGET)    $(TESTIN) copy1.txt
	./$(TARGET) -s $(TESTIN) copy2.txt
	./$(TARGET)    $(TARGET) copy1.bin
	./$(TARGET) -s $(TARGET) copy2.bin
	cmp $(TESTIN) copy1.txt
	cmp $(TESTIN) copy2.txt
	cmp $(TARGET) copy1.bin
	cmp $(TARGET) copy2.bin
	@echo "All tests passed"

clean:
	rm -f $(OBJS) copy1.txt copy2.txt copy1.bin copy2.bin

distclean: clean
	rm -f $(TARGET)

.PHONY: all test clean distclean

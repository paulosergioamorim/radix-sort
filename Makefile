CC := gcc
CFLAGS := -Wall

ifdef DEBUG
	CFLAGS += -ggdb -O0
endif

all: objFolder prog

objFolder:
	mkdir -p obj

prog: obj/main.o
	$(CC) $^ -o $@

obj/main.o: src/main.c
	$(CC) $< $(CFLAGS) -o $@ -c

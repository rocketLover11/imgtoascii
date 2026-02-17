CC = gcc
CFLAGS = -O2 -Wall -Wextra
PREFIX ?= /usr
BINDIR = $(PREFIX)/bin

SRC = src/main.c
OUT = imgtoascii

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) -lm

install: all
	mkdir -p $(DESTDIR)$(BINDIR)
	cp $(OUT) $(DESTDIR)$(BINDIR)

clean:
	rm -f $(OUT)
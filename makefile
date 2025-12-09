INSTALLDIR=/home/bondrewd

all: debug install

debug: main.c
	gcc -g main.c -o debug

lightship: main.c
	gcc main.c -o lightship

install: lightship
	cp ./lightship $(INSTALLDIR)/.local/bin

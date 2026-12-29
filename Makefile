all:
	mkdir -p bin
	gcc -Wall --pedantic src/*.c -o bin/gauss -lm

test: all
	bin/gauss dane/A dane/b
	bin/gauss dane/A2 dane/b2

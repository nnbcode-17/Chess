src_files := src/main.c src/chess_core.c src/move.c
obj_files := object/main.o object/chess_core.o object/move.o
target := bin/App

all: build

build: ${src_files}
	gcc src/main.c -c -o object/main.o
	gcc src/chess_core.c -c -o object/chess_core.o
	gcc src/move.c -c -o object/move.o
	gcc object/main.o object/chess_core.o object/move.o -o bin/App

run: all
	bin/App

clean:
	rm bin/*
	rm object/*

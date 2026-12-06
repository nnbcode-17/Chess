src_files := src/main.c src/chess_core.c
obj_files := object/main.o object/chess_core.o
target := bin/App

all: build

build: ${src_files}
	gcc src/main.c -c -o object/main.o
	gcc src/chess_core.c -c -o object/chess_core.o
	gcc object/main.o object/chess_core.o -o bin/App

run: all
	bin/App

clean:
	rm bin/*
	rm object/*

all: lopo.so

lopo.so: lopo.c
	gcc -shared -fpic -O2 -o lopo.so lopo.c -Ilua -lm

osx: lopo.c
	cc -bundle -undefined dynamic_lookup -o lopo.so lopo.c -Ilua_src
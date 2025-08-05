all: memgrind

memgrind: mymalloc.c memgrind.c mymalloc.o memgrind.o
	gcc -Wall -Werror -fsanitize=address mymalloc.c -c
	gcc -Wall -Werror -fsanitize=address memgrind.c -c
	gcc -Wall -Werror -fsanitize=address mymalloc.o memgrind.o -o memgrind

clean:
	rm -rf mymalloc.o memgrind.o memgrind

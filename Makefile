all: threadprimecount

threadprimecount: threadprimecount.c
	gcc -Wall threadprimecount.c -o threadprimecount -pthread -lm

clean:
	rm -f threadprimecount *.o
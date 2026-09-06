all: newprimecount primecount

newprimecount: newprimecount.c
	gcc -Wall newprimecount.c -o newprimecount -lrt

primecount: primecount.c
	gcc -Wall primecount.c -o primecount

clean:
	rm -f newprimecount primecount *.o
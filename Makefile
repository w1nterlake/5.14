all: main.o
	clang -pthread -o a.out $<

debug: main_debug.o
	clang -pthread -o b.out $<

main.o: main.cpp
	clang -c -pthread -o $@ $<

main_debug.o: main.cpp
	clang -c -g -O0 -pthread -o $@ $<

clean:
	rm *.out *.o
	clear
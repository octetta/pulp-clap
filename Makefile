.PHONY: all clean build rebuild

all: build

build:
	mise exec -- cmake -B build -S .
	mise exec -- cmake --build build

clean:
	rm -rf build
	rm -rf .cache
	rm -f tests/host_test

rebuild: clean build

test: build
	gcc tests/host.c -o tests/host_test -I tests -I build/_deps/clap-src/include -ldl -lm -lpthread
	./tests/host_test build/pulp-clap.clap

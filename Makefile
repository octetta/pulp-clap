.PHONY: all clean build rebuild

all: build

build:
	mise exec -- cmake -B build -S .
	mise exec -- cmake --build build

clean:
	rm -rf build
	rm -rf .cache

rebuild: clean build

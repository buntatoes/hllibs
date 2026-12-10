.PHONY: all build test clean

HLC ?= hlc

all: build

build:
	mkdir -p build
	$(HLC) build -c -O2 -I src -I ../hl_linalg/src -o build/hl_physics.o

test:
	$(HLC) test -I src -I ../hl_linalg/src tests/

clean:
	rm -rf build

.PHONY: all build test clean

HLC ?= hlc

all: build

build:
	mkdir -p build
	$(HLC) -c --no-gc -O2 -I src src/lib.hln -o build/hl_nogc_io.o

test:
	$(HLC) test -I src tests/

clean:
	rm -rf build

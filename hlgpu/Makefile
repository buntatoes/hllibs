.PHONY: all build test bench clean

HLC ?= hlc

all: build

build:
	mkdir -p build
	$(HLC) -c -O2 -I src src/lib.hln -o build/hlgpu.o

test:
	$(HLC) test -I src tests/hlgpu_test.hln

bench:
	mkdir -p build
	$(HLC) -O2 -I src examples/bench.hln -o build/hlgpu-bench
	./build/hlgpu-bench

clean:
	rm -rf build

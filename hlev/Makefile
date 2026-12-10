.PHONY: all build shared static win-dll test test-c clean

HLC ?= hlc
CC ?= gcc
MINGW_CC ?= x86_64-w64-mingw32-gcc

all: build shared static

build:
	mkdir -p build
	$(HLC) -c -O2 -I src src/lib.hln -o build/hlev.o

shared:
	mkdir -p build
	$(HLC) --no-gc --shared -O2 -I src src/capi.hln -o build/libhlev.so

static:
	mkdir -p build
	$(HLC) --no-gc --static-lib -O2 -I src src/capi.hln -o build/libhlev.a

win-dll:
	mkdir -p build
	$(HLC) --no-gc --shared -O2 --target x86_64-pc-windows-gnu --linker gnu -I src src/capi.hln -o build/hlev.dll

test:
	$(HLC) test -I src tests/hlev_test.hln

test-c: shared static
	$(CC) -std=c11 -Wall -Wextra -Werror -I include tests/capi_smoke.c build/libhlev.so -Wl,-rpath,'$$ORIGIN' -pthread -o build/capi_smoke_so
	./build/capi_smoke_so
	$(CC) -std=c11 -Wall -Wextra -Werror -I include tests/capi_smoke.c build/libhlev.a -lm -pthread -o build/capi_smoke_a
	./build/capi_smoke_a

clean:
	rm -rf build

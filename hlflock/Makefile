.PHONY: all build run test install clean

PREFIX ?= $(HOME)/.local
HLC ?= hlc

all: build

build:
	mkdir -p build
	$(HLC) build -O2 -I src -I ../hlgpu/src -o build/hlflock

run: build
	./build/hlflock

test:
	$(HLC) test -I src -I ../hlgpu/src tests/

install: build
	mkdir -p $(PREFIX)/bin $(PREFIX)/share/man/man3
	cp build/hlflock $(PREFIX)/bin/hlflock
	chmod +x $(PREFIX)/bin/hlflock
	if [ -f man/man3/hlflock.3 ]; then cp man/man3/hlflock.3 $(PREFIX)/share/man/man3/hlflock.3; fi

clean:
	rm -rf build

.PHONY: all build test install bench clean

PREFIX ?= $(HOME)/.local
HLC ?= hlc

all: build

build:
	mkdir -p build
	$(HLC) -O3 src/main.hln -o build/hlz

test:
	$(HLC) test tests/

install: build
	mkdir -p $(PREFIX)/bin $(PREFIX)/share/man/man3
	cp build/hlz $(PREFIX)/bin/hlz
	chmod +x $(PREFIX)/bin/hlz
	if [ -f man/man3/hl-zip.3 ]; then cp man/man3/hl-zip.3 $(PREFIX)/share/man/man3/hl-zip.3; fi

bench: build
	./bench/compare.sh

clean:
	rm -rf build

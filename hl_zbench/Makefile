.PHONY: all build test run install clean

PREFIX ?= $(HOME)/.local
HLC ?= hlc
HLC_CPU ?= auto

all: build

build:
	mkdir -p build
	cpu="$(HLC_CPU)"; if [ "$$cpu" = "auto" ]; then case "$$(uname -m)" in x86_64|amd64) cpu="x86-64-v3";; *) cpu="";; esac; fi; \
	if [ -n "$$cpu" ]; then $(HLC) build -O3 --cpu "$$cpu" -o build/hl-zbench; else $(HLC) build -O3 -o build/hl-zbench; fi

test:
	cpu="$(HLC_CPU)"; if [ "$$cpu" = "auto" ]; then case "$$(uname -m)" in x86_64|amd64) cpu="x86-64-v3";; *) cpu="";; esac; fi; \
	if [ -n "$$cpu" ]; then $(HLC) test --cpu "$$cpu" -I src tests/; else $(HLC) test -I src tests/; fi

run: build
	./build/hl-zbench --vs

install: build
	mkdir -p $(PREFIX)/bin $(PREFIX)/share/man/man3
	cp build/hl-zbench $(PREFIX)/bin/hl-zbench
	chmod +x $(PREFIX)/bin/hl-zbench
	if [ -f man/man3/hl-zbench.3 ]; then cp man/man3/hl-zbench.3 $(PREFIX)/share/man/man3/hl-zbench.3; fi

clean:
	rm -rf build

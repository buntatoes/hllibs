.PHONY: all build test run install clean

PREFIX ?= $(HOME)/.local
HLC ?= hlc
UNAME_M := $(shell uname -m)
ifeq ($(UNAME_M),x86_64)
HLC_CPU ?= x86-64-v3
endif
HLC_OPT := -O3 $(if $(HLC_CPU),--cpu $(HLC_CPU),)

all: build

build:
	mkdir -p build
	$(HLC) build $(HLC_OPT) -o build/hl-zbench

test:
	$(HLC) test $(if $(HLC_CPU),--cpu $(HLC_CPU),) -I src tests/

run: build
	./build/hl-zbench --vs

install: build
	mkdir -p $(PREFIX)/bin $(PREFIX)/share/man/man3
	cp build/hl-zbench $(PREFIX)/bin/hl-zbench
	chmod +x $(PREFIX)/bin/hl-zbench
	if [ -f man/man3/hl-zbench.3 ]; then cp man/man3/hl-zbench.3 $(PREFIX)/share/man/man3/hl-zbench.3; fi

clean:
	rm -rf build

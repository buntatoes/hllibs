.PHONY: all build cli test bench clean

HLC ?= hlc
UNAME_M := $(shell uname -m)
ifeq ($(UNAME_M),x86_64)
HLC_CPU ?= x86-64-v3
endif
HLC_OPT := -O3 $(if $(HLC_CPU),--cpu $(HLC_CPU),)

all: build

build:
	mkdir -p build
	$(HLC) build -c $(HLC_OPT) -o build/hltensor.o

cli:
	mkdir -p build
	$(HLC) $(HLC_OPT) src/main.hln -o build/hltensor

test:
	$(HLC) test $(if $(HLC_CPU),--cpu $(HLC_CPU),) tests/

bench: cli
	./build/hltensor bench

clean:
	rm -rf build

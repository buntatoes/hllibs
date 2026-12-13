.PHONY: all build cli test bench clean

HLC ?= hlc
HLC_CPU ?= auto

all: build

build:
	mkdir -p build
	cpu="$(HLC_CPU)"; if [ "$$cpu" = "auto" ]; then case "$$(uname -m)" in x86_64|amd64) cpu="x86-64-v3";; *) cpu="";; esac; fi; \
	if [ -n "$$cpu" ]; then $(HLC) build -c -O3 --cpu "$$cpu" -o build/hltensor.o; else $(HLC) build -c -O3 -o build/hltensor.o; fi

cli:
	mkdir -p build
	cpu="$(HLC_CPU)"; if [ "$$cpu" = "auto" ]; then case "$$(uname -m)" in x86_64|amd64) cpu="x86-64-v3";; *) cpu="";; esac; fi; \
	if [ -n "$$cpu" ]; then $(HLC) -O3 --cpu "$$cpu" src/main.hln -o build/hltensor; else $(HLC) -O3 src/main.hln -o build/hltensor; fi

test:
	cpu="$(HLC_CPU)"; if [ "$$cpu" = "auto" ]; then case "$$(uname -m)" in x86_64|amd64) cpu="x86-64-v3";; *) cpu="";; esac; fi; \
	if [ -n "$$cpu" ]; then $(HLC) test --cpu "$$cpu" tests/; else $(HLC) test tests/; fi

bench: cli
	./build/hltensor bench

clean:
	rm -rf build

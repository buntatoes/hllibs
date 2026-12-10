HLC ?= hlc
HLPKG ?= hlpkg

.PHONY: all sync demo test clean

all: demo

sync:
	$(HLPKG) sync

demo:
	mkdir -p build
	$(HLC) build -O2 -I src -o build/hlgui-demo

test:
	$(HLC) test -I src tests/hlgui_test.hln

clean:
	rm -rf build

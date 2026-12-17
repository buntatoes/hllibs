PACKAGES := hlev hlwin hlgpu hlgraphics hlgui hlshaders hltensor hl_zip hl_zbench hlflock \
            hl_crypto hl_cli hl_datetime hl_yaml hl_image hl_sqlite hl_ws hl_linalg \
            hl_pool hl_audio hl_ecs hl_gamepad hl_markdown hl_physics hl_wire hl_xml \
            hl_gltf hl_tui hl_web hl_redis hl_nogc_io

.PHONY: all test test-c clean

all: test

test:
	@for pkg in $(PACKAGES); do \
		if [ -f "$$pkg/Makefile" ]; then \
			$(MAKE) -C "$$pkg" test || exit 1; \
		fi; \
	done

test-c:
	$(MAKE) -C hlev test-c

clean:
	@for pkg in $(PACKAGES); do \
		if [ -f "$$pkg/Makefile" ]; then \
			$(MAKE) -C "$$pkg" clean; \
		fi; \
	done

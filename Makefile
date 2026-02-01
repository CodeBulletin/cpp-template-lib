PRESET    ?= debug

OUT_DIR		 ?= build
BUILD_DIR    := $(OUT_DIR)/$(PRESET)

CACHE_DIR ?= .cache
ARGS	  ?=
HEADER_ONLY ?= @HEADER_ONLY@
SHARED      ?= @LINKER@

EXAMPLES := $(basename $(notdir $(wildcard examples/*.cpp)))

.PHONY: build clean rebuild install examples run-example

build:
	cmake --preset $(PRESET) \
      -DLIB_HEADER_ONLY=$(HEADER_ONLY) \
      -DBUILD_SHARED_LIBS=$(SHARED)
	cmake --build $(BUILD_DIR)
	ln -sf $(BUILD_DIR)/compile_commands.json compile_commands.json

examples:
	@echo "Available examples:"
	@for e in $(EXAMPLES); do echo "  - $$e"; done

run-example: build
	clear
	@if [ -z "$(filter-out $@,$(MAKECMDGOALS))" ]; then \
		echo "Usage: make run-example <example-name> [ARGS=\"...\"]"; \
		echo "Available examples:"; \
		for e in $(EXAMPLES); do echo "  - $$e"; done; \
		exit 1; \
	fi
	@./$(BUILD_DIR)/example_$(filter-out $@,$(MAKECMDGOALS)) $(ARGS)

run-all-examples: build
	clear
	@set -e; \
	for e in $(EXAMPLES); do \
		echo "▶ Running example: $$e"; \
		./$(BUILD_DIR)/example_$$e $(ARGS); \
		echo; \
	done

install: PRESET := release
install: BUILD_DIR := $(OUT_DIR)/$(PRESET)
install: build
	cmake --install $(BUILD_DIR)

uninstall: PRESET := release
uninstall: BUILD_DIR := $(OUT_DIR)/$(PRESET)
uninstall:
	cmake --build $(BUILD_DIR) --target uninstall

clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(CACHE_DIR)
	rm -rf compile_commands.json
	rm -rf CMakeFiles
	rm -f CMakeCache.txt

rebuild: clean build

# Prevent make from treating example names as targets
%:
	@:

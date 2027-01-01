CMAKE ?= cmake
BUILD_DIR ?= build
BUILD_TYPE ?= Release
CMAKE_ARGS ?=

.PHONY: all deps configure clean

all: configure
	$(CMAKE) --build "$(BUILD_DIR)" --config "$(BUILD_TYPE)"

configure: deps
	$(CMAKE) -S . -B "$(BUILD_DIR)" -DCMAKE_BUILD_TYPE="$(BUILD_TYPE)" $(CMAKE_ARGS)

deps:
	sh scripts/install-dependencies.sh

clean:
	$(CMAKE) -E rm -rf "$(BUILD_DIR)"

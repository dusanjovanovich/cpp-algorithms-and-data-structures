# A thin wrapper around the CMake presets in CMakePresets.json.
#
#   make                       configure and build the default preset into build/default/
#   make test                  build, then run the tests with ctest
#   make sanitize              the same under AddressSanitizer and UndefinedBehaviorSanitizer
#   make check-starter-<topic> build a starter's check and run it (fails until the starter is done)
#   make clean                 remove build/
#
# make test PRESET=debug-sanitize picks another preset.

PRESET ?= default

.PHONY: all build test sanitize clean

all: build

build:
	cmake --preset $(PRESET)
	cmake --build --preset $(PRESET) --parallel

test: build
	ctest --preset $(PRESET) --parallel

sanitize:
	$(MAKE) test PRESET=debug-sanitize

check-starter-%: build
	cmake --build --preset $(PRESET) --target check-starter-$*
	ctest --test-dir build/$(PRESET) -L starters -R '^check-starter-$*$$' --output-on-failure

clean:
	rm -rf build

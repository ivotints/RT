.DEFAULT_GOAL := all

CXX := g++ -std=c++17 -O3 -march=native -flto=auto -MMD -MP -DLOG_LEVEL=1
CPP := $(shell find src -name '*.cpp' -print)
OBJ := $(patsubst src/%.cpp,build/%.o,$(CPP))
DEP := $(OBJ:.o=.d)

INCLUDES := -Iinclude -Iinclude/GLSL -Ilib/include
LIBS := -Llib -Wl,-rpath,'$$ORIGIN/lib' -lSDL3 -lSDL3_image -lm -ldl -lglfw

SDL_SRC := external/SDL
SDL_IMAGE_SRC := external/SDL_image
SDL_BUILD := build/SDL
SDL_IMAGE_BUILD := build/SDL_image
SDL_PREFIX := build/deps

all: rt

rt: $(OBJ) | libs
	$(CXX) $(OBJ) $(INCLUDES) $(LIBS) -o rt

build/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(INCLUDES) -c $< -o $@

libs:
	@mkdir -p build
	@if test -f lib/include/SDL3/SDL.h -a -f lib/include/SDL3_image/SDL_image.h \
		-a -n "$$(find lib -maxdepth 1 -name 'libSDL3.so*' -print -quit)" \
		-a -n "$$(find lib -maxdepth 1 -name 'libSDL3_image.so*' -print -quit)" \
		-a "$$(printf 'int main() { return 0; }\n' | $(CXX) -x c++ - -Llib -Wl,--no-as-needed -lSDL3 -lSDL3_image -lm -ldl -o build/.sdl-link-test >/dev/null 2>&1; echo $$?)" = 0; then \
		rm -f build/.sdl-link-test; \
	else \
		rm -f build/.sdl-link-test; \
		$(MAKE) rebuild-libs; \
	fi

rebuild-libs:
	@command -v git >/dev/null
	@command -v cmake >/dev/null
	@if test ! -f $(SDL_SRC)/CMakeLists.txt; then git clone --depth 1 https://github.com/libsdl-org/SDL.git $(SDL_SRC); fi
	@if test ! -f $(SDL_IMAGE_SRC)/CMakeLists.txt; then git clone --depth 1 https://github.com/libsdl-org/SDL_image.git $(SDL_IMAGE_SRC); fi
	git -C $(SDL_IMAGE_SRC) submodule update --init --recursive
	mkdir -p lib $(SDL_BUILD) $(SDL_IMAGE_BUILD) $(SDL_PREFIX)
	cmake -S $(SDL_SRC) -B $(SDL_BUILD) -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DSDL_TESTS=OFF -DSDL_TESTS_LIBRARY=OFF -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON -DCMAKE_POSITION_INDEPENDENT_CODE=ON
	cmake --build $(SDL_BUILD) --parallel
	cmake --install $(SDL_BUILD) --prefix $(SDL_PREFIX)
	cmake -S $(SDL_IMAGE_SRC) -B $(SDL_IMAGE_BUILD) -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DSDLIMAGE_VENDORED=ON -DSDLIMAGE_TESTS=OFF -DSDLIMAGE_DEPS_SHARED=OFF -DSDL3_DIR=$(CURDIR)/$(SDL_PREFIX)/lib/cmake/SDL3 -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON -DCMAKE_POSITION_INDEPENDENT_CODE=ON
	cmake --build $(SDL_IMAGE_BUILD) --parallel
	cmake --install $(SDL_IMAGE_BUILD) --prefix $(SDL_PREFIX)
	cp -a $(SDL_PREFIX)/lib/libSDL3.so* lib/
	cp -a $(SDL_PREFIX)/lib/libSDL3_image.so* lib/
	cp -R $(SDL_PREFIX)/include/SDL3 lib/include/
	cp -R $(SDL_PREFIX)/include/SDL3_image lib/include/

clean:
	rm -rf build

fclean: clean
	rm -f rt

fclean-libs: fclean
	rm -rf lib external/SDL external/SDL_image build

run: rt
	./rt files.rt/CornellBox_shape.rt

re: fclean all

-include $(DEP)

.PHONY: all libs rebuild-libs clean fclean fclean-libs run re

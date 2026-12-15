# ===== Colors =====
YELLOW := \033[1;33m
GREEN  := \033[1;32m
BLUE   := \033[1;34m
CYAN   := \033[1;36m
RESET  := \033[0m

# ===== Default target =====
.DEFAULT_GOAL := all

# ===== Main file =====
MAIN_FILE := rt.cpp

# ===== Kernel =====
KERNEL_DIR := kernel
KERNEL_CPP := kernel.cpp
KERNEL_SRC := $(addprefix $(KERNEL_DIR)/, $(KERNEL_CPP))

# ===== Info =====
INFO_DIR := info
INFO_CPP := info.cpp
INFO_SRC := $(addprefix $(INFO_DIR)/, $(INFO_CPP))

# ===== Key & Mouse =====
KEY_MOUSE_DIR := key_mouse
KEY_MOUSE_CPP :=	key_up.cpp \
					key_down.cpp \
					mouse.cpp
KEY_MOUSE_SRC := $(addprefix $(KEY_MOUSE_DIR)/, $(KEY_MOUSE_CPP))

# ===== Utils =====
UTILS_DIR := utils
UTILS_CPP :=	string.cpp \
				stringstream.cpp \
				coords.cpp
UTILS_SRC := $(addprefix $(UTILS_DIR)/, $(UTILS_CPP))

# ===== Flags =====
FLAGS_DIR := flags
FLAGS_CPP :=	flags.cpp
FLAGS_SRC := $(addprefix $(FLAGS_DIR)/, $(FLAGS_CPP))

# ===== Graphics =====
GRATH_DIR := graphics

## ===== Window =====
WIN_DIR := $(GRATH_DIR)/app_window
WIN_CPP :=	app_window.cpp
WIN_SRC := $(addprefix $(WIN_DIR)/, $(WIN_CPP))

## ===== Basis =====
BASIS_DIR := $(GRATH_DIR)/basis
BASIS_CPP :=	basis.cpp
BASIS_SRC := $(addprefix $(BASIS_DIR)/, $(BASIS_CPP))

## ===== Color =====
COLOR_DIR := $(GRATH_DIR)/color
COLOR_CPP :=	color.cpp
COLOR_SRC := $(addprefix $(COLOR_DIR)/, $(COLOR_CPP))

## ===== World =====
WORLD_DIR := $(GRATH_DIR)/world
WORLD_CPP :=	world.cpp
WORLD_SRC := $(addprefix $(WORLD_DIR)/, $(WORLD_CPP))

## ===== Object =====
OBJECT_DIR := $(GRATH_DIR)/object
OBJECT_CPP :=	object.cpp \
				material.cpp \
				texture.cpp \
				information.cpp
OBJECT_SRC := $(addprefix $(OBJECT_DIR)/, $(OBJECT_CPP))

## ===== Camera =====
CAMERA_DIR := $(GRATH_DIR)/camera
CAMERA_CPP :=	camera.cpp
CAMERA_SRC := $(addprefix $(CAMERA_DIR)/, $(CAMERA_CPP))

## ===== RT_Renderer =====
RT_RENDERER_DIR := $(GRATH_DIR)/rt_renderer
RT_RENDERER_CPP :=	rt_renderer.cpp \
					frame_buffer.cpp
RT_RENDERER_SRC := $(addprefix $(RT_RENDERER_DIR)/, $(RT_RENDERER_CPP))

## ===== Draw =====
DRAW_DIR := $(GRATH_DIR)/draw
DRAW_CPP :=	draw.cpp
DRAW_SRC := $(addprefix $(DRAW_DIR)/, $(DRAW_CPP))

## ===== Shape =====
SHAPE_DIR := $(GRATH_DIR)/shape
SHAPE_CPP :=	shape.cpp \
				shape_lib.cpp \
				primitive_shape.cpp \
				plane.cpp \
				mesh.cpp
SHAPE_SRC := $(addprefix $(SHAPE_DIR)/, $(SHAPE_CPP))

## ===== BVH =====
BVH_DIR := $(GRATH_DIR)/bvh
BVH_CPP :=	bvh.cpp
BVH_SRC := $(addprefix $(BVH_DIR)/, $(BVH_CPP))

## ===== Ray =====
RAY_DIR := $(GRATH_DIR)/ray
RAY_CPP :=	ray.cpp \
			RNG.cpp \
			plane_check.cpp\
			light_check.cpp\
			sampling.cpp
RAY_SRC := $(addprefix $(RAY_DIR)/, $(RAY_CPP))

## ===== Light =====
LIGHT_DIR := $(GRATH_DIR)/light
LIGHT_CPP :=	light.cpp \
				ambiance_light.cpp \
				direct_light.cpp
LIGHT_SRC := $(addprefix $(LIGHT_DIR)/, $(LIGHT_CPP))

## ===== RT file =====
RT_FILE_DIR := /rt_file
RT_FILE_CPP :=	rt_parser.cpp \
				rt_parser_get.cpp \
				rt_parser_functions.cpp
RT_FILE_SRC := $(addprefix $(RT_FILE_DIR)/, $(RT_FILE_CPP))

# ===== OBJ parser =====
OBJF_DIR := obj_file
OBJF_CPP := vertex.cpp \
		   vertex_texture.cpp \
		   vector_normal.cpp \
		   face.cpp
OBJF_SRC := $(addprefix $(OBJF_DIR)/, $(OBJF_CPP))

# ===== Source files =====
SRC_DIR := ./src
SRC :=	$(MAIN_FILE) \
		$(INFO_SRC) \
		$(KEY_MOUSE_SRC) \
		$(UTILS_SRC) \
		$(FLAGS_SRC) \
		$(MATH_SRC) \
		$(GLSL_SRC) \
		$(WIN_SRC) \
		$(BASIS_SRC) \
		$(COLOR_SRC) \
		$(WORLD_SRC) \
		$(OBJECT_SRC) \
		$(CAMERA_SRC) \
		$(RT_RENDERER_SRC) \
		$(DRAW_SRC) \
		$(SHAPE_SRC) \
		$(BVH_SRC) \
		$(RAY_SRC) \
		$(LIGHT_SRC) \
		$(RT_FILE_SRC) \
		$(KERNEL_SRC) \
		$(OBJF_SRC)
SRCS := $(addprefix $(SRC_DIR)/, $(SRC))

# ===== Split by type =====
CPP_SRCS := $(filter %.cpp, $(SRCS))

# ===== Object files =====
OBJ_DIR := ./build
CPP_OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(CPP_SRCS))
OBJS := $(CPP_OBJS)

# ===== Dependencies =====
DEPENDS := $(OBJS:.o=.d)

# ===== Local lib =====
LOCAL_LIB_DIR := ./lib

# ===== Compiled SDL libraries =====
SDL_INCLUDE := $(LOCAL_LIB_DIR)/include
SDL3_LOCAL_LIB := $(LOCAL_LIB_DIR)/libSDL3.so
SDL_IMAGE_LOCAL_LIB := $(LOCAL_LIB_DIR)/libSDL3_image.so
SDL_SOURCE_DIR := ./external/SDL
SDL_IMAGE_SOURCE_DIR := ./external/SDL_image
SDL_BUILD_DIR := ./build/SDL
SDL_IMAGE_BUILD_DIR := ./build/SDL_image
SDL_INSTALL_DIR := ./build/deps
SDL_REPOSITORY := https://github.com/libsdl-org/SDL.git
SDL_IMAGE_REPOSITORY := https://github.com/libsdl-org/SDL_image.git

# ===== Libraries =====
LIB_DIRS := $(LOCAL_LIB_DIR)
LIBS := -lSDL3 -lSDL3_image -lm -ldl -lglfw

# ===== Include paths =====
INCLUDE_DIR :=	./include \
				./include/GLSL
INCLUDE_DIRS := $(INCLUDE_DIR) $(SDL_INCLUDE)

# ===== Compilers =====
CXX := g++ -std=c++17
CXX_BIN := g++

# ===== Flags =====
LOGLEVEL := -DLOG_LEVEL=1
# SIMD := -msse4.1
# SIMD := -O2 -march=native
SIMD := -O3 -march=native -flto
CXX_DEBUGINFO := -g
CXXFLAGS := $(SIMD) -Wall -Wextra -Werror -Wshadow -MMD -MP $(LOGLEVEL)

# ===== Target =====
NAME := rt

# ===== Linker =====
LINK := $(CXX) $(CXX_DEBUGINFO) $(CXXFLAGS) $(OBJS) $(INCLUDE_DIRS:%=-I%) $(LIB_DIRS:%=-L%) -Wl,-rpath,'$$ORIGIN/lib' $(LIBS)

# Main target
all: $(NAME)

# Check bundled libraries and download/build them when any required file is missing.
libs:
	@if [ -f "$(SDL_INCLUDE)/SDL3/SDL.h" ] && [ -f "$(SDL_INCLUDE)/SDL3_image/SDL_image.h" ] \
		&& find "$(LOCAL_LIB_DIR)" -maxdepth 1 -name 'libSDL3.so*' -print -quit | grep -q . \
		&& find "$(LOCAL_LIB_DIR)" -maxdepth 1 -name 'libSDL3_image.so*' -print -quit | grep -q .; then \
		echo "$(GREEN)✅ SDL libraries are available locally$(RESET)"; \
	else \
		$(MAKE) rebuild-libs; \
	fi

rebuild-libs:
	@echo "$(BLUE)Downloading and compiling SDL libraries...$(RESET)"
	@command -v git >/dev/null || { echo "ERROR: git is required to download SDL sources"; exit 1; }
	@command -v cmake >/dev/null || { echo "ERROR: cmake is required to compile SDL sources"; exit 1; }
	@command -v $(CXX_BIN) >/dev/null || { echo "ERROR: C++ compiler is required to compile SDL sources"; exit 1; }
	@if [ ! -f "$(SDL_SOURCE_DIR)/CMakeLists.txt" ]; then \
		mkdir -p "$(dir $(SDL_SOURCE_DIR))"; \
		git clone --depth 1 $(SDL_REPOSITORY) "$(SDL_SOURCE_DIR)"; \
	fi
	@if [ ! -f "$(SDL_IMAGE_SOURCE_DIR)/CMakeLists.txt" ]; then \
		mkdir -p "$(dir $(SDL_IMAGE_SOURCE_DIR))"; \
		git clone --depth 1 $(SDL_IMAGE_REPOSITORY) "$(SDL_IMAGE_SOURCE_DIR)"; \
	fi
	@mkdir -p "$(LOCAL_LIB_DIR)" "$(LOCAL_LIB_DIR)/include" "$(SDL_BUILD_DIR)" "$(SDL_IMAGE_BUILD_DIR)" "$(SDL_INSTALL_DIR)"
	cmake -S "$(SDL_SOURCE_DIR)" -B "$(SDL_BUILD_DIR)" \
		-DCMAKE_BUILD_TYPE=Release \
		-DBUILD_SHARED_LIBS=ON \
		-DSDL_TESTS=OFF \
		-DSDL_TESTS_LIBRARY=OFF \
		-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON \
		-DCMAKE_POSITION_INDEPENDENT_CODE=ON
	cmake --build "$(SDL_BUILD_DIR)" --parallel
	cmake --install "$(SDL_BUILD_DIR)" --prefix "$(SDL_INSTALL_DIR)"
	cmake -S "$(SDL_IMAGE_SOURCE_DIR)" -B "$(SDL_IMAGE_BUILD_DIR)" \
		-DCMAKE_BUILD_TYPE=Release \
		-DBUILD_SHARED_LIBS=ON \
		-DSDLIMAGE_VENDORED=ON \
		-DSDLIMAGE_TESTS=OFF \
		-DSDLIMAGE_DEPS_SHARED=OFF \
		-DSDL3_DIR="$(SDL_INSTALL_DIR)/lib/cmake/SDL3" \
		-DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON \
		-DCMAKE_POSITION_INDEPENDENT_CODE=ON
	cmake --build "$(SDL_IMAGE_BUILD_DIR)" --parallel
	cmake --install "$(SDL_IMAGE_BUILD_DIR)" --prefix "$(SDL_INSTALL_DIR)"
	@mkdir -p "$(LOCAL_LIB_DIR)"
	@cp -a "$(SDL_INSTALL_DIR)/lib"/libSDL3.so* "$(LOCAL_LIB_DIR)/"
	@cp -a "$(SDL_INSTALL_DIR)/lib"/libSDL3_image.so* "$(LOCAL_LIB_DIR)/"
	@mkdir -p "$(SDL_INCLUDE)"
	@cp -R "$(SDL_INSTALL_DIR)/include/SDL3" "$(LOCAL_LIB_DIR)/include/"
	@cp -R "$(SDL_INSTALL_DIR)/include/SDL3_image" "$(LOCAL_LIB_DIR)/include/"

# Link program
# The binary depends on the object files and the SDL library availability check.
# If the libraries are present, the check does not rebuild or download anything.
$(NAME): $(OBJS) | libs
	@changed_objs="$(filter-out $(NAME),$?)"; \
	if [ -n "$$changed_objs" ]; then \
		echo "$(YELLOW)🔄 Relinking because these objects changed:$(RESET)"; \
		echo "$$changed_objs"; \
	else \
		echo "$(GREEN)✅ No object files changed, skipping relink$(RESET)"; \
	fi
	$(LINK) -o $@

# Compile C++
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@echo "$(CYAN)[C++] Compiling: $(RESET)$<"
	$(CXX) $(CXX_DEBUGINFO) $(CXXFLAGS) $(INCLUDE_DIRS:%=-I%) -c $< -o $@

-include $(DEPENDS)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

fclean-libs: fclean
	rm -rf $(LOCAL_LIB_DIR)
	rm -rf $(SDL_SOURCE_DIR) $(SDL_IMAGE_SOURCE_DIR)
	rm -rf $(SDL_BUILD_DIR) $(SDL_IMAGE_BUILD_DIR) $(SDL_INSTALL_DIR)

run: $(NAME)
	./$(NAME) files.rt/room.rt

re: fclean all

valg:
	valgrind --suppressions=nvidia.supp --leak-check=full --track-origins=yes ./rt ./files.rt/sp.rt
# 	valgrind --suppressions=nvidia.supp --leak-check=full --show-leak-kinds=all --track-origins=yes ./rt 

sani:
	compute-sanitizer ./rt

test:
#  	@echo Automatic Variables:
#  	@echo $<
	@echo SRC:
	@echo $(SRC)
	@echo SRCS:
	@echo $(SRCS)
# 	@echo INCLUDE_DIRS:
# 	@echo $(INCLUDE_DIRS)
# 	@echo OBJ:
# 	@echo $(OBJ)
	@echo OBJS:
	@echo $(OBJS)

.PHONY: all libs rebuild-libs clean fclean re test valg sani fclean-libs run

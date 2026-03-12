# ===== Colors =====
YELLOW := \033[1;33m
GREEN  := \033[1;32m
BLUE   := \033[1;34m
CYAN   := \033[1;36m
RESET  := \033[0m

# ===== Default target =====
.DEFAULT_GOAL := all

# For now, I’ve decided to give up on using CUDA — the graphics card is old :(
# ===== Detect CUDA =====
# ifeq ($(shell which nvcc 2>/dev/null),)
# 	HAVE_CUDA := 0
# else
# 	HAVE_CUDA := 1
# endif
HAVE_CUDA := 0

# ===== Main file =====
MAIN_FILE := rt.cpp

# ===== Kernel =====
KERNEL_DIR := kernel
KERNEL_CPP := kernel.cpp
KERNEL_CU  := kernel_GPU.cu
ifeq ($(HAVE_CUDA),1)
	KERNEL_SRC := $(addprefix $(KERNEL_DIR)/, $(KERNEL_CU))
else
	KERNEL_SRC := $(addprefix $(KERNEL_DIR)/, $(KERNEL_CPP))
endif

# ===== Info =====
INFO_DIR := info
INFO_CPP := info.cpp
INFO_CU  := info_GPU.cu
INFO_SRC := $(addprefix $(INFO_DIR)/, $(INFO_CPP))
ifeq ($(HAVE_CUDA),1)
	INFO_SRC += $(addprefix $(INFO_DIR)/, $(INFO_CU))
endif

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
UTILS_CU :=		transfor_GPU.cu
UTILS_SRC := $(addprefix $(UTILS_DIR)/, $(UTILS_CPP))
ifeq ($(HAVE_CUDA),1)
	UTILS_SRC += $(addprefix $(SHAPE_DIR)/, $(UTILS_CU))
endif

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

## ===== Menu =====
MENU_DIR := $(GRATH_DIR)/menu
MENU_CPP :=	main_menu.cpp \
			menu.cpp \
			menu_f.cpp
MENU_SRC := $(addprefix $(MENU_DIR)/, $(MENU_CPP))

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
				plane.cpp \
				sphere.cpp \
				cylinder.cpp
SHAPE_SRC := $(addprefix $(SHAPE_DIR)/, $(SHAPE_CPP))

## ===== BVH =====
BVH_DIR := $(GRATH_DIR)/bvh
BVH_CPP :=	bvh.cpp
BVH_SRC := $(addprefix $(BVH_DIR)/, $(BVH_CPP))

## ===== Ray =====
RAY_DIR := $(GRATH_DIR)/ray
RAY_CPP :=	ray.cpp \
			sampling.cpp
RAY_SRC := $(addprefix $(RAY_DIR)/, $(RAY_CPP))

## ===== Light =====
LIGHT_DIR := $(GRATH_DIR)/light
LIGHT_CPP :=	light.cpp \
				ambiance_light.cpp \
				direct_light.cpp \
				parallel_light.cpp
LIGHT_SRC := $(addprefix $(LIGHT_DIR)/, $(LIGHT_CPP))

## ===== RT file =====
RT_FILE_DIR := /rt_file
RT_FILE_CPP :=	rt_parser.cpp \
				rt_parser_utils.cpp \
				rt_parser_camera_plane.cpp \
				rt_parser_light.cpp \
				rt_parser_shape.cpp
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
		$(MENU_SRC) \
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
CU_SRCS  := $(filter %.cu, $(SRCS))

# ===== Object files =====
OBJ_DIR := ./build
CPP_OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(CPP_SRCS))
CU_OBJS  := $(patsubst $(SRC_DIR)/%.cu,  $(OBJ_DIR)/%.o, $(CU_SRCS))
OBJS := $(CPP_OBJS) $(CU_OBJS)

# ===== Dependencies =====
DEPENDS := $(OBJS:.o=.d)

# ===== Local lib =====
LOCAL_LIB_DIR := ./lib

# ===== SDL =====
SDL_NAME := libSDL3.a
SDL_DIR := ./external/SDL
SDL_BUILD := $(SDL_DIR)/build
SDL_INCLUDE := $(SDL_DIR)/include
SDL_LIB := $(SDL_BUILD)/$(SDL_NAME)
SDL_LOCAL_LIB := $(LOCAL_LIB_DIR)/$(SDL_NAME)

# ===== SDL_IMAGE =====
SDL_IMAGE_NAME := libSDL3_image.a
SDL_IMAGE_DIR := ./external/SDL_image
SDL_IMAGE_BUILD := $(SDL_IMAGE_DIR)/build
SDL_IMAGE_INCLUDE := $(SDL_IMAGE_DIR)/include
SDL_IMAGE_LIB := $(SDL_IMAGE_BUILD)/$(SDL_IMAGE_NAME)
SDL_IMAGE_LOCAL_LIB := $(LOCAL_LIB_DIR)/$(SDL_IMAGE_NAME)

# ===== SDL_TTF =====
SDL_TTF_NAME := libSDL3_ttf.a
SDL_TTF_DIR := ./external/SDL_ttf
SDL_TTF_BUILD := $(SDL_TTF_DIR)/build
SDL_TTF_INCLUDE := $(SDL_TTF_DIR)/include
SDL_TTF_LIB := $(SDL_TTF_BUILD)/$(SDL_TTF_NAME)
SDL_TTF_LOCAL_LIB := $(LOCAL_LIB_DIR)/$(SDL_TTF_NAME)

# ===== Libraries =====
LIB_DIRS := $(LOCAL_LIB_DIR)
ifeq ($(HAVE_CUDA),1)
	LIBS := -Xlinker -l:$(SDL_NAME) -Xlinker -l:$(SDL_IMAGE_NAME) -Xlinker -l:$(SDL_TTF_NAME) -Xlinker -lfreetype -Xlinker -lm -Xlinker -ldl -Xlinker -lglfw
#	-Xlinker -lharfbuzz
else
	LIBS := -l:$(SDL_NAME) -l:$(SDL_IMAGE_NAME) -l:$(SDL_TTF_NAME) -lfreetype -lm -ldl -lglfw
#	-lharfbuzz
endif

# ===== Include paths =====
INCLUDE_DIR :=	./include \
				./include/GLSL
INCLUDE_DIRS := $(INCLUDE_DIR) $(SDL_INCLUDE) $(SDL_TTF_INCLUDE) $(SDL_IMAGE_INCLUDE)

# ===== Compilers =====
CXX := g++ -std=c++17
NVCC := nvcc

# ===== Flags =====
LOGLEVEL := -DLOG_LEVEL=1
# SIMD := -msse4.1
# SIMD := -O2 -march=native
SIMD := -O0 -msse4.1
CXX_DEBUGINFO := -g
NVCC_DEBUGINFO := $(if $(CXX_DEBUGINFO), -g -G)
CXXFLAGS := $(SIMD) -Wall -Wextra -Werror -Wshadow -MMD -MP $(LOGLEVEL)
NVCCFLAGS := -O0 -MMD -MP -rdc=true $(LOGLEVEL)
ifeq ($(HAVE_CUDA),1)
	CUDACC := -DCUDACC
else
	CUDACC :=
endif

# ===== Target =====
NAME := rt

# ===== Linker =====
ifeq ($(HAVE_CUDA),1)
	LINK := $(NVCC) $(NVCC_DEBUGINFO) $(NVCCFLAGS) $(OBJS) $(INCLUDE_DIRS:%=-I%) $(LIB_DIRS:%=-L%) $(LIBS)
# 	 -lcudart
else
	LINK := $(CXX) $(CXX_DEBUGINFO) $(CXXFLAGS) $(OBJS) $(INCLUDE_DIRS:%=-I%) $(LIB_DIRS:%=-L%) $(LIBS)
endif

# Main target
# `all` no longer forces SDL libraries to be rebuilt.  The
# libraries are built implicitly when $(NAME) needs them (i.e. if they
# are missing) or via the dedicated `libs`/`rebuild-libs` rules.
all: $(NAME)

# Build SDL only if needed
$(SDL_LOCAL_LIB):
	@echo "$(BLUE)🔨 Building SDL ...$(RESET)"
	@mkdir -p $(LOCAL_LIB_DIR)
	@mkdir -p $(SDL_BUILD) && cd $(SDL_BUILD) && \
	cmake .. -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON && make
	@cp $(SDL_LIB) $(LOCAL_LIB_DIR)/
# 	@rm -rf $(SDL_BUILD)

# Build SDL_image only if needed
$(SDL_IMAGE_LOCAL_LIB):
	@echo "$(BLUE)🔨 Building SDL_image ...$(RESET)"
	@mkdir -p $(LOCAL_LIB_DIR)
	@mkdir -p $(SDL_IMAGE_BUILD) && cd $(SDL_IMAGE_BUILD) && \
	cmake .. -DSDL3_DIR=../../$(SDL_BUILD) -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON && make
	@cp $(SDL_IMAGE_LIB) $(LOCAL_LIB_DIR)/
# 	@rm -rf $(SDL_IMAGE_BUILD)

# Build SDL_ttf only if needed
$(SDL_TTF_LOCAL_LIB):
	@echo "$(BLUE)🔨 Building SDL_ttf ...$(RESET)"
	@mkdir -p $(LOCAL_LIB_DIR)
	@mkdir -p $(SDL_TTF_BUILD) && cd $(SDL_TTF_BUILD) && \
	cmake .. -DSDL3_DIR=../../$(SDL_BUILD) -DSDLTTF_HARFBUZZ=OFF -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON && make
	@cp $(SDL_TTF_LIB) $(LOCAL_LIB_DIR)/
# 	@rm -rf $(SDL_TTF_BUILD)

# Link program
# the binary depends on the object files *and* the SDL libraries.
# if the libraries are already present they won't be rebuilt.
$(NAME): $(OBJS) $(SDL_LOCAL_LIB) $(SDL_TTF_LOCAL_LIB) $(SDL_IMAGE_LOCAL_LIB)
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
	$(CXX) $(CXX_DEBUGINFO) $(CXXFLAGS) $(INCLUDE_DIRS:%=-I%) $(CUDACC) -c $< -o $@

# Compile CUDA
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cu
	@mkdir -p $(dir $@)
	@echo "$(CYAN)[CUDA] Compiling: $(RESET)$<"
	$(NVCC) $(NVCC_DEBUGINFO) $(NVCCFLAGS) $(INCLUDE_DIRS:%=-I%) -c $< -o $@

-include $(DEPENDS)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

fclean-libs: fclean
	rm -rf $(LOCAL_LIB_DIR)
	rm -rf $(SDL_BUILD)
	rm -rf $(SDL_TTF_BUILD)
	rm -rf $(SDL_IMAGE_BUILD)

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

.PHONY: all clean fclean re test valg sani fclean-libs run

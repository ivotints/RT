# ===== Colors =====
YELLOW := \033[1;33m
GREEN  := \033[1;32m
BLUE   := \033[1;34m
CYAN   := \033[1;36m
RESET  := \033[0m

# ===== Default target =====
.DEFAULT_GOAL := all

# ===== Detect CUDA =====
ifeq ($(shell which nvcc 2>/dev/null),)
	HAVE_CUDA := 0
else
	HAVE_CUDA := 1
endif

# ===== Main file =====
MAIN_FILE := rt.cpp
LAUNCHER_CU := launcher.cu

ifeq ($(HAVE_CUDA),1)
	MAIN_FILE += $(LAUNCHER_CU)
endif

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

# ===== Math =====
MATH_DIR := math
MATH_CPP := vector3.cpp \
			vector4.cpp \
			quaternion.cpp \
			matrix4.cpp
MATH_CU  := vector3_GPU.cu \
			vector4_GPU.cu \
			quaternion_GPU.cu
MATH_SRC := $(addprefix $(MATH_DIR)/, $(MATH_CPP))
ifeq ($(HAVE_CUDA),1)
	MATH_SRC += $(addprefix $(MATH_DIR)/, $(MATH_CU))
endif

# ===== Graphics =====
GRATH_DIR := graphics
## ===== Window =====
WIN_DIR := $(GRATH_DIR)/app_window
WIN_CPP :=	app_window.cpp
WIN_SRC := $(addprefix $(WIN_DIR)/, $(WIN_CPP))
## ===== Menu =====
MENU_DIR := $(GRATH_DIR)/menu
MENU_CPP :=	menu.cpp \
			menu_f.cpp
MENU_SRC := $(addprefix $(MENU_DIR)/, $(MENU_CPP))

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
		$(MATH_SRC) \
		$(WIN_SRC) \
		$(MENU_SRC) \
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

# ===== SDL2 =====
SDL2_NAME := libSDL2.a
# SDL2_NAME := libSDL2-2.0.so
SDL2_DIR := ./external/SDL2
SDL2_BUILD := $(SDL2_DIR)/build
SDL2_INCLUDE := $(SDL2_DIR)/include
SDL2_LIB := $(SDL2_BUILD)/$(SDL2_NAME)

# ===== SDL2_TTF =====
SDL2_TTF_NAME := libSDL2_ttf-2.0.so
SDL2_TTF_FULL_NAME := libSDL2_ttf-2.0.so.0.2400.0
SDL2_TTF_DIR := ./external/SDL2_ttf
SDL2_TTF_BUILD := $(SDL2_TTF_DIR)/build
SDL2_TTF_INCLUDE := $(SDL2_TTF_DIR)
SDL2_TTF_LIB := $(SDL2_TTF_BUILD)/$(SDL2_TTF_NAME)

# ===== SDL2_IMAGE =====
SDL2_IMAGE_NAME := libSDL2_image.a
SDL2_IMAGE_DIR := ./external/SDL2_image
SDL2_IMAGE_BUILD := $(SDL2_IMAGE_DIR)/build
SDL2_IMAGE_INCLUDE := $(SDL2_IMAGE_DIR)/include
SDL2_IMAGE_LIB := $(SDL2_IMAGE_BUILD)/$(SDL2_IMAGE_NAME)

# ===== Dynamic local lib =====
LOCAL_LIB_DIR := ./lib
LOCAL_LIB_SDL2_TTF := $(LOCAL_LIB_DIR)/$(SDL2_TTF_NAME).0

# ===== Libraries =====
LIB_DIRS := $(SDL2_BUILD) $(SDL2_TTF_BUILD) $(SDL2_IMAGE_BUILD)
ifeq ($(HAVE_CUDA),1)
	LIBS := -Xlinker -l:libSDL2.a -Xlinker -l:libSDL2_image.a -Xlinker -l:$(SDL2_TTF_NAME) -Xlinker -lm -Xlinker -ldl -Xlinker -lglfw
else
	LIBS := -l:libSDL2.a -l:libSDL2_image.a -l:$(SDL2_TTF_NAME) -lm -ldl -lglfw
endif

# ===== Include paths =====
INCLUDE_DIR := ./include
INCLUDE_DIRS := $(INCLUDE_DIR) $(SDL2_INCLUDE) $(SDL2_TTF_INCLUDE) $(SDL2_IMAGE_INCLUDE)

# ===== Compilers =====
CXX := g++
NVCC := nvcc

# ===== Flags =====
LOGLEVEL := -DLOG_LEVEL=0
SIMD := -msse4.1
# SIMD :=
CXX_DEBUGINFO := -g
NVCC_DEBUGINFO := $(if $(CXX_DEBUGINFO), -g -G)
CXXFLAGS := -O2 $(SIMD) -Wall -Wextra -Werror -Wshadow -MMD -MP $(LOGLEVEL)
NVCCFLAGS := -O2 -MMD -MP -rdc=true $(LOGLEVEL)

# ===== Target =====
NAME := rt

# ===== Linker =====
ifeq ($(HAVE_CUDA),1)
	LINK := $(NVCC) $(NVCC_DEBUGINFO) $(NVCCFLAGS) $(OBJS) $(INCLUDE_DIRS:%=-I%) $(LIB_DIRS:%=-L%) $(LIBS) -lcudart -Xlinker -rpath,'$$ORIGIN/lib'
else
	LINK := $(CXX) $(CXX_DEBUGINFO) $(CXXFLAGS) $(OBJS) $(INCLUDE_DIRS:%=-I%) $(LIB_DIRS:%=-L%) $(LIBS) -Wl,-rpath,'$$ORIGIN/lib'
endif

# Main target
all: $(SDL2_LIB) $(SDL2_TTF_LIB) $(LOCAL_LIB_SDL2_TTF) $(SDL2_IMAGE_LIB) $(NAME)

# Build SDL2 only if needed
$(SDL2_LIB):
	@echo "$(BLUE)🔨 Building SDL2 ...$(RESET)"
	@mkdir -p $(SDL2_BUILD) && cd $(SDL2_BUILD) && \
	cmake .. -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON && make

# Build SDL2_ttf only if needed (requared sudo apt-get install libsdl2-dev)
$(SDL2_TTF_LIB):
	@echo "$(BLUE)🔨 Building SDL2_ttf ...$(RESET)"
	@cd $(SDL2_TTF_DIR) && cmake -S . -B build && cmake --build build

$(SDL2_IMAGE_LIB):
	@echo "$(BLUE)🔨 Building SDL2_image ...$(RESET)"
	@mkdir -p $(SDL2_IMAGE_BUILD) && cd $(SDL2_IMAGE_BUILD) && \
	cmake .. -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON && make

$(LOCAL_LIB_SDL2_TTF):
	@echo "$(GREEN)🗂️ Copying SDL2_ttf to local lib directory...$(RESET)"
	mkdir $(LOCAL_LIB_DIR)
	cp $(SDL2_TTF_BUILD)/$(SDL2_TTF_FULL_NAME) $(LOCAL_LIB_DIR)/
	cd $(LOCAL_LIB_DIR) && ln -sf $(SDL2_TTF_FULL_NAME) $(SDL2_TTF_NAME).0

# Link program
$(NAME): $(OBJS)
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
	rm -rf $(LOCAL_LIB_DIR)
	rm -rf $(SDL2_BUILD)
	rm -rf $(SDL2_TTF_BUILD)
	rm -rf $(SDL2_IMAGE_BUILD)

re: fclean all

valg:
	valgrind --suppressions=nvidia.supp --leak-check=full --track-origins=yes ./rt 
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

.PHONY: all clean fclean re test valg sani

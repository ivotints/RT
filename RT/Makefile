# ===== Detect CUDA =====
ifeq ($(shell which nvcc 2>/dev/null),)
    HAVE_CUDA := 0
else
    HAVE_CUDA := 1
endif

# ===== main() function in =====
MAIN_FILE := rt.cpp

# ===== Kernel folder =====
KERNEL_FILE_DIR := kernel
KERNEL_FILE_CPP :=	kernelCPU.cpp
KERNEL_FILE_CU :=	kernelGPU.cu
ifeq ($(HAVE_CUDA),1)
    KERNEL_FILE := $(addprefix $(KERNEL_FILE_DIR)/, $(KERNEL_FILE_CU))
else
    KERNEL_FILE := $(addprefix $(KERNEL_FILE_DIR)/, $(KERNEL_FILE_CPP))
endif

# ===== Graphics folder =====
GRAPHICS_DIR := graphics

# ===== Wavefront OBJ =====
OBJ_FILE_DIR := obj_file
OBJ_FILE_CPP :=	vertex.cpp \
				vertex_texture.cpp \
				vector_normal.cpp \
				face.cpp
OBJ_FILE := $(addprefix $(OBJ_FILE_DIR)/, $(OBJ_FILE_CPP))

# ===== Source files =====
SRC_DIR := ./src
SRC := 	$(MAIN_FILE) \
		$(KERNEL_FILE) \
		$(OBJ_FILE)
SRCS :=	$(addprefix $(SRC_DIR)/, $(SRC))

# ===== Object files =====
OBJ_DIR := ./build
CPP_SRCS := $(filter %.cpp, $(SRCS))
CU_SRCS := $(filter %.cu, $(SRCS))
CPP_OBJS := $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(CPP_SRCS))
CU_OBJS := $(patsubst $(SRC_DIR)/%.cu, $(OBJ_DIR)/%.o, $(CU_SRCS))
OBJS := $(CPP_OBJS) $(CU_OBJS)

# ===== Dependens files =====
DEPENDS := $(OBJS:.o=.d)

# ===== SDL2 library =====
SDL2_DIR := ./external/SDL2
SDL2_BUILD_DIR := $(SDL2_DIR)/build
SDL2_INCLUDE := $(SDL2_DIR)/include
SDL2_NAME := libSDL2
SDL2 := $(SDL2_BUILD_DIR)/$(SDL2_NAME)

# ===== Libraries =====
LIB_DIRS :=	$(SDL2_BUILD_DIR) 
LIB_NAME := libm libdl libglfw
ifeq ($(HAVE_CUDA),1)
    LIB_NAME += libcuda libcudart
endif
LIBS :=	$(SDL2_NAME) \
		$(LIB_NAME)

# ===== Include pathes =====
INCLUDE_DIR := ./include
INCLUDE_DIRS :=	$(INCLUDE_DIR) \
				$(SDL2_INCLUDE)

APP := my_RT
NAME := rt
CXX := g++
NVCC := nvcc

CXXFLAGS := -g -O2 -Wall -Wextra -Werror -Wshadow -msse4.1 -MMD -MP
NVCCFLAGS := -g -G -O2

DIRS :=	$(OBJ_FILE_DIR)

# $(APP): build-sdl2 $(OBJS)
$(APP): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) $(INCLUDE_DIRS:%=-I%) $(LIB_DIRS:%=-L%) $(LIBS:lib%=-l%) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@echo "Compiling C++: $<"
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS:%=-I%) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cu
	@mkdir -p $(dir $@)
	@echo "Compiling CUDA: $<"
	$(NVCC) $(NVCCFLAGS) $(INCLUDE_DIRS:%=-I%) -c $< -o $@

-include $(DEPENDS)

build-sdl2:
	@echo "Building SDL2 ..."
	mkdir -p $(SDL2_BUILD_DIR) \
	&& cd $(SDL2_BUILD_DIR) \
	&& cmake .. \
	&& make

all: $(NAME)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -rf $(NAME)
	@echo "Removing SDL2 build directory..."
	rm -rf $(SDL2_BUILD_DIR)

re: fclean all

valg:
	valgrind --leak-check=full --show-leak-kinds=all ./rt ./files.rt/example.rt

run:
	./rt ./files.rt/example.rt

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

.PHONY: build-sdl2 $(APP) all clean fclean re valg run test

# main() function in
MAIN :=	rt.cpp \
		kernel.cu

GRAPHICS_DIR := graphics

OBJ_FILE_DIR = obj_file
OBJ_FILE_FN =	vertex.cpp \
				vertex_texture.cpp \
				vector_normal.cpp \
				face.cpp
OBJ_FILE = $(addprefix $(OBJ_FILE_DIR)/, $(OBJ_FILE_FN))

# All sources
SRC_DIR = ./src
SRC = 	$(MAIN) \
		$(OBJ_FILE)
SRCS =	$(addprefix $(SRC_DIR)/, $(SRC))

# All .o files
OBJ_DIR = ./build
# OBJS = $(addprefix $(OBJ_DIR)/, $(SRC:.cpp=.o))
OBJS := $(patsubst $(SRC_DIR)/%, $(OBJ_DIR)/%, $(SRCS:.cpp=.o))
OBJS := $(OBJS:.cu=.o)

DEPENDS = $(OBJS:.o=.d)

# The SDL2
SDL2_DIR = ./external/SDL2
SDL2_BUILD_DIR = $(SDL2_DIR)/build
SDL2_INCLUDE = $(SDL2_DIR)/include
SDL2_NAME = libSDL2
SDL2 = $(SDL2_BUILD_DIR)/$(SDL2_NAME)

# All libraries
LIB_DIRS =	$(SDL2_BUILD_DIR) 
LIBS =	$(SDL2_NAME)

# Include pathes
DIR_INCLUDE = ./include
INCLUDE_DIRS =	$(DIR_INCLUDE) \
				$(SDL2_INCLUDE)

NAME := rt
CXX := g++
NVCC := nvcc
# CCFLAGS = -g -Wall -Wextra -Werror -std=c++98 -Wshadow
CXXFLAGS := -g -O2 -Wall -Wextra -Werror -Wshadow -msse4.1 -MMD -MP
NVCCFLAGS := -g -G -O2

DIRS =	$(OBJ_FILE_DIR)
#		$(MATH_DIR) \
 		$(PARSER_DIR) \
		$(GRAPHICS_DIR) \
 		$(UTILS_DIR) \
		$(PP_STRUCT_DIR) \
		$(VECTOR_MATH_DIR) \
		$(MATRIX_MATH_DIR) \
		$(BASIS_DIR) \
		$(3D_DIR) \
		$(OBJ_FILE_DIR) \
		$(CAMERA_DIR) \
		$(SPHERE_DIR) \
		$(CYLINDER_DIR) \
		$(CONE_DIR) \
		$(SHAPES_DIR) \
		$(KYES_DIR) \
		$(TRIANGLE_DIR) \
		$(BOXES_DIR) \
		$(LIGHT_DIR) \
		$(PLANE_DIR) \
		$(WORLD_DIR) \
		$(RAY_DIR) \
		$(BVH_DIR)

$(NAME): build-sdl2 $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) $(INCLUDE_DIRS:%=-I%) $(LIB_DIRS:%=-L%) $(LIBS:lib%=-l%) -lcuda -lcudart -lm -ldl -lglfw -o $(NAME)

# $(OBJ_DIR):
# 	@echo "Creating dir structure ..."
# 	mkdir -p $(OBJ_DIR)
# 	for DIR in $(DIRS) ; do \
#         mkdir -p $(OBJ_DIR)/$$DIR ; \
#     done

$(OBJ_DIR)/%.o: $(SRC_DIR)/%
	@mkdir -p $(dir $@)
	@if [[ $< == *.cu ]]; then \
		echo "Compiling CUDA: $<"; \
		$(NVCC) $(NVCCFLAGS) $(INCLUDE_DIRS:%=-I%) -c $< -o $@; \
	else \
		echo "Compiling C++: $<"; \
		$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS:%=-I%) -c $< -o $@; \
	fi

# $(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
# 	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS:%=-I%) -c $< -o $@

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
#	valgrind --leak-check=full --suppressions=mlx.supp ./minirt ./files.rt/example.rt
	valgrind --leak-check=full --show-leak-kinds=all --suppressions=mlx.supp ./rt ./files.rt/example.rt

run:
	./rt ./files.rt/example.rt

# test:
# 	@echo Automatic Variables
# 	@echo $<
# 	@echo SRC:
# 	@echo $(SRC)
# 	@echo SRCS:
# 	@echo $(SRCS)
# 	@echo INCLUDE_DIRS:
# 	@echo $(INCLUDE_DIRS)
# 	@echo OBJ:
# 	@echo $(OBJ)
# 	@echo OBJS:
# 	@echo $(OBJS)

.PHONY: all clean fclean re build-sdl2

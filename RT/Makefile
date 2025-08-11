# main() function in
MAIN = rt.cpp

# Argument file parser
# PARSER_DIR = parser/
# PARSER_FN =	parser.cpp
# PARSER = $(addprefix $(PARSER_DIR), $(PARSER_FN))

# BASIS_DIR = basis/
# BASIS_FN =	basis.cpp
# BASIS = $(addprefix $(BASIS_DIR), $(BASIS_FN))

GRAPHICS_DIR = graphics

# UTILS_DIR = $(GRAPHICS_DIR)utils/
# UTILS_FN =	utils.cpp
# UTILS = $(addprefix $(UTILS_DIR), $(UTILS_FN))

# 3D_DIR = $(GRAPHICS_DIR)3D/
# 3D_FN = 3d.cpp
# 3D = $(addprefix $(3D_DIR), $(3D_FN))

# OBJ_FILE_DIR = obj_file/
# OBJ_FILE_FN =	obj_file.cpp
# OBJ_FILE = $(addprefix $(OBJ_FILE_DIR), $(OBJ_FILE_FN))

# Camera object
# CAMERA_DIR = $(GRAPHICS_DIR)camera/
# CAMERA_FN =	camera.cpp
# CAMERA = $(addprefix $(CAMERA_DIR), $(CAMERA_FN))

# Sphere object
# SPHERE_DIR = $(GRAPHICS_DIR)sphere/
# SPHERE_FN = sphere.cpp
# SPHERE = $(addprefix $(SPHERE_DIR), $(SPHERE_FN))

# Cylinder
# CYLINDER_DIR = $(GRAPHICS_DIR)cylinder/
# CYLINDER_FN =	cylinder.cpp
# CYLINDER = $(addprefix $(CYLINDER_DIR), $(CYLINDER_FN))

# Cone
# CONE_DIR = $(GRAPHICS_DIR)cone/
# CONE_FN =	cone.cpp
# CONE = $(addprefix $(CONE_DIR), $(CONE_FN))

# # Draw shapes functions
# SHAPE_DIR = $(GRAPHICS_DIR)shape/
# SHAPE_FN = cub.cpp
# SHAPE = $(addprefix $(SHAPE_DIR), $(SHAPE_FN))

# Graphics utilites
# GRAPHICS_DIR = graphics/
# GRAPHICS_FN =	ksx_change.c \
# 				ksx_draw.c \
# 				ksx_init.c \
# 				ksx_image.c \
# 				ksx_gc.c
# GRAPHICS =	$(addprefix $(GRAPHICS_DIR), $(GRAPHICS_FN))

# Keys
# KYES_DIR = keys/
# KYES_FN =	key.cpp
# 			key_kp02.c \
# 			key_arrows.c \
# 			key_adsw.c \
# 			key_ze.c \
# 			key_scroll.c \
# 			key_f.c \
# 			key_f5_f8.c \
# 			key_f9_f12.c \
# 			key_90-=.c \
# 			key_tab_esc.c
# KYES =	$(addprefix $(KYES_DIR), $(KYES_FN))

# Boxes
# BOXES_DIR = $(GRAPHICS_DIR)boxe/
# BOXES_FN =	boxes.cpp
# BOXES =	$(addprefix $(BOXES_DIR), $(BOXES_FN))

# Triangle
# TRIANGLE_DIR = $(GRAPHICS_DIR)triangle/
# TRIANGLE_FN =	triangle.cpp
# TRIANGLE =	$(addprefix $(TRIANGLE_DIR), $(TRIANGLE_FN))

# World
# WORLD_DIR = world/
# WORLD_FN =	world.cpp
# WORLD =	$(addprefix $(WORLD_DIR), $(WORLD_FN))

# Light
# LIGHT_DIR = $(GRAPHICS_DIR)light/
# LIGHT_FN =	light.cpp
# LIGHT =	$(addprefix $(LIGHT_DIR), $(LIGHT_FN))

# Plane
# PLANE_DIR = $(GRAPHICS_DIR)plane/
# PLANE_FN =	ksx_plane.c
# PLANE =	$(addprefix $(PLANE_DIR), $(PLANE_FN))

# RAY_DIR = $(GRAPHICS_DIR)ray/
# RAY_FN =	ray_cast.c \
# 			ray_tri.c \
# 			ray_pln.c \
# 			ray_color.c \
# 			ray_lgt.c \
# 			ray_texture01.c \
# 			ray_texture02.c \
# 			ray_texture03.c \
# 			ray_cast_thread.c \
# 			ray_texture_laod01.c \
# 			ray_texture_laod02.c
# RAY =	$(addprefix $(RAY_DIR), $(RAY_FN))

# # BVH
# BVH_DIR = bvh/
# BVH_FN = 	bvh_build.c \
# 			bvh_debug.c \
# 			bvh_utils.c \
# 			bvh_traverse.c \
# 			bvh_memory.c
# BVH = $(addprefix $(BVH_DIR), $(BVH_FN))

OBJECT_DIR = object
OBJECT_FN =	vertex.cpp \
			vertex_texture.cpp \
			vector_normal.cpp \
			face.cpp
OBJECT = $(addprefix $(OBJECT_DIR)/, $(OBJECT_FN))

# MATH_DIR = math
# MATH_FN =	vector.cpp
# MATH = $(addprefix $(MATH_DIR)/, $(MATH_FN))

# All sources
SRC_DIR = ./src
SRC = 	$(MAIN) \
		$(OBJECT)
# 		$(MATH)
# 		$(UTILS) \
# 		$(PP_STRUCT) \
# 		$(VECTOR_MATH) \
# 		$(MATRIX_MATH) \
# 		$(3D) \
# 		$(BASIS) \
# 		$(BOXES) \
# 		$(OBJ_FILE) \
# 		$(CAMERA) \
# 		$(SPHERE) \
# 		$(CYLINDER) \
# 		$(CONE) \
# 		$(SHAPES) \
# 		$(GRAPHICS) \
# 		$(KYES) \
# 		$(TRIANGLE) \
# 		$(LIGHT) \
# 		$(PLANE) \
# 		$(WORLD) \
# 		$(RAY) \
# 		$(BVH) \
# 		$(PARSER)
SRCS =	$(addprefix $(SRC_DIR)/, $(SRC))

# All .o files
OBJ_DIR = ./build
OBJS = $(addprefix $(OBJ_DIR)/, $(SRC:.cpp=.o))

DEPENDS = $(OBJS:.o=.d)

# # The MinilibX
# MINILIBX_DIR = ./lib/minilibx/
# MINILIBX_INCLUDE = ./lib/minilibx/
# MINILIBX_NAME = libmlx.a
# MINILIBX = $(MINILIBX_DIR)$(MINILIBX_NAME)

# The MLX42
# MLX42_BUILD_DIR = ./lib/MLX42/
# MLX42_DIR = ./lib/MLX42/build/
# MLX42_INCLUDE = ./lib/MLX42/include/MLX42/
# MLX42_NAME = libmlx42.a
# MLX42 = $(MLX42_DIR)$(MLX42_NAME)

# The SDL2
SDL2_DIR = ./external/SDL2
SDL2_BUILD_DIR = $(SDL2_DIR)/build
SDL2_INCLUDE = $(SDL2_DIR)/include
SDL2_NAME = libSDL2.a
SDL2 = $(SDL2_BUILD_DIR)/$(SDL2_NAME)

# All libraries
LIB_DIRS =	$(SDL2_BUILD_DIR)
LIBS =	$(SDL2_NAME)

# Include pathes
DIR_INCLUDE = ./include
INCLUDE_DIRS =	$(DIR_INCLUDE) \
				$(SDL2_INCLUDE)

NAME = rt
CC = c++
# CCFLAGS = -g -Wall -Wextra -Werror -std=c++98 -Wshadow
CCFLAGS = -g -Wall -Wextra -Werror -Wshadow -msse4.1 -MMD -MP

DIRS =	$(OBJECT_DIR)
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

$(NAME): build-sdl2 $(OBJ_DIR) $(OBJS)
	$(CC) $(CCFLAGS) $(OBJS) $(INCLUDE_DIRS:%=-I%) $(LIB_DIRS:%=-L%) $(LIBS:lib%.a=-l%) -lm -ldl -lglfw -o $(NAME)

$(OBJ_DIR):
	@echo "Creating dir structure ..."
	mkdir -p $(OBJ_DIR)
	for DIR in $(DIRS) ; do \
        mkdir -p $(OBJ_DIR)/$$DIR ; \
    done

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CC) $(CCFLAGS) $(INCLUDE_DIRS:%=-I%) -c $< -o $@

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

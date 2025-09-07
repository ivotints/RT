# CXX := g++
# CXXFLAGS := -Wall -O2 $(shell sdl2-config --cflags)
# LDFLAGS := $(shell sdl2-config --libs) -lSDL2_image -lSDL2_ttf

# TARGET := 00
# SRC_FILE := test$(TARGET).cpp
# SRC_PATH := ./src
# SRC := $(addprefix $(SRC_PATH)/, $(SRC_FILE))

# $(TARGET): $(SRC)
# 	$(CXX) $(CXXFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET).app

# clean:
# 	rm -f $(TARGET).app


CXX := g++
CXXFLAGS := -Wall -O2
LDFLAGS := -l:libSDL2.a
LIB_PATH := ../RT/lib
INCLUDE_DIRS := ../RT/external/SDL2/include \
				../RT/external/SDL2_ttf \
				../RT/external/SDL2_image/include

TARGET := 06
SRC_FILE := test$(TARGET).cpp
SRC_PATH := ./src
SRC := $(addprefix $(SRC_PATH)/, $(SRC_FILE))

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(INCLUDE_DIRS:%=-I%) -L$(LIB_PATH) $(SRC) $(LDFLAGS) -o $(TARGET).app

clean:
	rm -f $(TARGET)


# CXX = g++
# CXXFLAGS = -Wall -O2 `sdl2-config --cflags`
# LDFLAGS = -lSDL2 -lSDL2_ttf

# TARGET = 05
# SRC = test05.cpp

# all: $(TARGET)

# $(TARGET): $(SRC)
# 	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

# clean:
# 	rm -f $(TARGET)
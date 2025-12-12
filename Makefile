CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
DEBUG_FLAGS = -g -O0 -DDEBUG
OPENCV_LIBS = -lopencv_core -lopencv_imgproc -lopencv_imgcodecs -lopencv_highgui
OPENCV_CFLAGS = $(shell pkg-config --cflags opencv4)
OPENCV_LDFLAGS = $(shell pkg-config --libs opencv4) 

SRC_DIR = src
OBJ_DIR = build
BIN_DIR = .

NODES = $(wildcard $(SRC_DIR)/nodes/*.hpp)
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/pipeline.cpp $(SRC_DIR)/node.cpp
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
TARGET = $(BIN_DIR)/pipeline

ifdef DEBUG
	CXXFLAGS = -std=c++17 -Wall -Wextra $(DEBUG_FLAGS)
endif

.PHONY: all clean run debug

all: $(TARGET)

$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(OPENCV_LDFLAGS)
	@if [ "$(DEBUG)" = "1" ]; then echo "[Debug Build Complete] $@"; else echo "[Release Build Complete] $@"; fi

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(NODES)
	@mkdir -p $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $(OPENCV_CFLAGS) -c $< -o $@

debug: clean
	@$(MAKE) DEBUG=1

run: $(TARGET)
	./$(TARGET) $(ARGS)

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)/pipeline
	@echo "[Clean Complete]"
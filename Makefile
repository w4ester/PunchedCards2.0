CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I src
# -lncurses has to come AFTER the object files or you get
# undefined reference errors. Learned this the hard way.
LDFLAGS = -lncurses

SRC_DIR = src
OBJ_DIR = obj
BIN = punchedcards

SRCS = $(wildcard $(SRC_DIR)/*.cpp)
OBJS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SRCS))

.PHONY: all clean

all: $(BIN)

$(BIN): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) $(BIN)

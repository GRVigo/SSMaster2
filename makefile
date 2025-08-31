CXX		  := g++
CXX_FLAGS := -Wall -Wextra -std=c++17 -O3

CXX_FLAGS_GDB := -Wall -Wextra -std=c++17 -ggdb

BIN		:= .
SRC		:= src
INCLUDE	:= .
LIB		:= .

EXECUTABLE	:= ssmaster2


all: $(BIN)/$(EXECUTABLE)

run: clean all
	clear
	./$(BIN)/$(EXECUTABLE)

$(BIN)/$(EXECUTABLE): $(SRC)/*.cpp
	$(CXX) $(CXX_FLAGS) -I$(INCLUDE) -L$(LIB) $^ -o $@

clean:
	-del $(BIN)\ssmaster2.exe

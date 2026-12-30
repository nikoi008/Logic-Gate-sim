CXX      = g++
CXXFLAGS = -Iinclude -g -std=c++17 -Wall -MMD -MP
LDFLAGS  = -Llib -lraylib -lopengl32 -lgdi32 -lwinmm

SRC = $(wildcard *.cpp)
OBJ = $(SRC:.cpp=.o)
DEP = $(OBJ:.o=.d)

.PHONY: all clean

all: main.exe

main.exe: $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) -c $< -o $@ $(CXXFLAGS)

-include $(DEP)

clean:
	del /Q *.o *.d main.exe
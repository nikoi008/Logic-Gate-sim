CXX      = g++
CXXFLAGS = -Iinclude -g -std=c++17 -Wall
LDFLAGS  = -Llib -lraylib -lopengl32 -lgdi32 -lwinmm

SRC = $(wildcard *.cpp)
OBJ = $(SRC:.cpp=.o)

.PHONY: all clean

all: main.exe

main.exe: $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LDFLAGS)

%.o: %.cpp
	$(CXX) -c $< -o $@ $(CXXFLAGS)

clean:
	del /Q *.o main.exe
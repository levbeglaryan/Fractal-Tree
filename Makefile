CXX = g++
CXXFLAGS = -std=c++20
SDL_FLAGS = $(shell sdl2-config --cflags --libs)

SRC = main.cpp
OUT = main

all:
	$(CXX) $(SRC) $(CXXFLAGS) $(SDL_FLAGS) -o $(OUT)

run: all
	./$(OUT)

clean:
	rm -f $(OUT)
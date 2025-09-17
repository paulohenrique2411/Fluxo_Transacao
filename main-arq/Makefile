CXX = g++
CXXFLAGS = -std=c++11 -Wall -g -I../src -I./include -I/usr/local/include
LDFLAGS = -lsqlite3 -lpthread -lsodium -L/usr/local/lib

DIR_OBJ = ./build/obj
SOURCES = $(wildcard ./src/*.cpp)
OBJECTS = $(patsubst ./src/%.cpp,$(DIR_OBJ)/%.o,$(SOURCES))

.PHONY: all clean

all: main

main: main.o $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(DIR_OBJ)/%.o: ./src/%.cpp $(wildcard ./include/*.h)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f main *.o $(DIR_OBJ)/*.o

PWD = $(shell pwd)

CXX = g++
CXXFLAGS = -std=c++17 -Wall -g -I$(PWD)/src -I$(PWD)/include -fprofile-arcs -ftest-coverage
LDFLAGS = -lsqlite3 -lsodium -L/usr/local/lib -L./lib -lgmock -lgtest -lgtest_main -lpthread -fprofile-arcs -ftest-coverage

TEST_EXECUTABLE = runTests
TEST_SOURCES = testegoogle.cpp

COMMON_SOURCES = $(wildcard ./src/*.cpp)
OBJECTS = $(patsubst ./src/%.cpp,./build/obj/%.o,$(COMMON_SOURCES)) \
                 $(patsubst %.cpp,./build/obj/%.o,$(TEST_SOURCES))

.PHONY: all run coverage clean

all: $(TEST_EXECUTABLE)

	
$(TEST_EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

./build/obj/%.o: ./src/%.cpp
	@mkdir -p ./build/obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

./build/obj/%.o: %.cpp
	@mkdir -p ./build/obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

run:
	./$(TEST_EXECUTABLE)

coverage:
	rm -f coverage.xml
	gcovr -r $(PWD) --object-directory ./build/obj/ --cobertura-pretty -o coverage.xml --gcov-ignore-errors=no_working_dir_found
	head -n 40 coverage.xml || true
	sed -i 's/version="gcovr [0-9.]*"/version="1"/' coverage.xml

.PHONY: clean
clean:
	rm -f $(TEST_EXECUTABLE) 
	rm -rf ./build
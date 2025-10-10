PWD = $(shell pwd)

CXX = g++
CXXFLAGS = -std=c++17 -Wall -g -I$(PWD)/src -I$(PWD)/include -fprofile-arcs -ftest-coverage
LDFLAGS = -lsqlite3 -lsodium -L/usr/local/lib -L./lib -lgmock -lgtest -lgtest_main -lpthread -fprofile-arcs -ftest-coverage

TEST_EXECUTABLE = runTests
TEST_SOURCES = testegoogle.cpp

COMMON_SOURCES = $(wildcard ./src/*.cpp)
OBJECTS = $(patsubst ./src/%.cpp,./build/obj/%.o,$(COMMON_SOURCES)) \
                 $(patsubst %.cpp,./build/obj/%.o,$(TEST_SOURCES))

.PHONY: all run build coverage sonar clean

all: $(TEST_EXECUTABLE)

	
$(TEST_EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

./build/obj/%.o: ./src/%.cpp
	@mkdir -p ./build/obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

./build/obj/%.o: %.cpp
	@mkdir -p ./build/obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TEST_EXECUTABLE)

build:
	build-wrapper/build-wrapper-linux-x86-64 --out-dir bw-output make all


coverage: run
	rm -f coverage.xml
	gcovr --sonarqube -r $(PWD) -o coverage.xml
    # sed -i 's/version="gcovr [0-9.]*"/version="1"/' coverage.xml

sonar:
	sonar-scanner/bin/sonar-scanner -Dsonar.projectKey="projetos333529_fluxo_transacao" -Dsonar.organization="projetos333529" -Dsonar.host.url="https://sonarcloud.io" -Dsonar.token="31f82343c6029d79b062d57a4f459cd55827e581" -Dsonar.cfamily.compile-commands=bw-output/compile_commands.json -Dsonar.coverageReportPaths=coverage.xml

.PHONY: clean
clean:
	rm -rf ./build $(TEST_EXECUTABLE) coverage.* *.o

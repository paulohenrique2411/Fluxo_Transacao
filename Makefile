PWD = $(shell pwd)

CXX = g++
CXXFLAGS = -std=c++17 -Wall -g -I$(PWD)/src -I$(PWD)/include -fprofile-arcs -ftest-coverage
LDFLAGS = -lsqlite3 -lsodium -L/usr/local/lib -L./lib -lgmock -lgtest -lgtest_main -lpthread -fprofile-arcs -ftest-coverage

TEST_EXECUTABLE = runTests
TEST_SOURCES = testegoogle.cpp

COMMON_SOURCES = $(wildcard ./src/*.cpp)
OBJECTS = $(patsubst ./src/%.cpp,./build/obj/%.o,$(COMMON_SOURCES)) \
                 $(patsubst %.cpp,./build/obj/%.o,$(TEST_SOURCES))

.PHONY: all app run test build coverage sonar clean

all: $(TEST_EXECUTABLE)

	
$(TEST_EXECUTABLE): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

./build/obj/%.o: ./src/%.cpp
	@mkdir -p ./build/obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

./build/obj/%.o: %.cpp
	@mkdir -p ./build/obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

app: fluxo_transacao

fluxo_transacao: main-arq/main.cpp $(COMMON_SOURCES)
	$(CXX) -std=c++17 -Wall -g -I$(PWD)/include $^ -o $@ -lsqlite3 -lsodium

run: app
	./fluxo_transacao

test: all
	./$(TEST_EXECUTABLE)

build:
	build-wrapper/build-wrapper-linux-x86-64 --out-dir bw-output make all


coverage: test
	rm -f coverage.xml
	gcovr --sonarqube -r $(PWD) -o coverage.xml
    # sed -i 's/version="gcovr [0-9.]*"/version="1"/' coverage.xml

sonar:
	sonar-scanner/bin/sonar-scanner -Dsonar.projectKey="projetos333529_fluxo_transacao" -Dsonar.organization="projetos333529" -Dsonar.host.url="https://sonarcloud.io" -Dsonar.token="$$SONAR_TOKEN" -Dsonar.cfamily.compile-commands=bw-output/compile_commands.json -Dsonar.coverageReportPaths=coverage.xml

.PHONY: clean
clean:
	rm -rf ./build fluxo_transacao $(TEST_EXECUTABLE) coverage.* *.o

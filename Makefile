CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -MMD -MP
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system

TARGET = jeu
SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:src/%.cpp=build/%.o)

$(TARGET): $(OBJ)
	$(CXX) $^ -o $@ $(LDLIBS)

build/%.o: src/%.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/tests.o: tests/tests.cpp
	@mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

# les tests ont leur propre main : on retire celui du programme
build/tests: build/tests.o $(filter-out build/main.o,$(OBJ))
	$(CXX) $^ -o $@ $(LDLIBS)

test: build/tests
	./build/tests

clean:
	rm -rf build $(TARGET)

.PHONY: clean test

-include $(OBJ:.o=.d) build/tests.d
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

clean:
	rm -rf build $(TARGET)

.PHONY: clean

-include $(OBJ:.o=.d)
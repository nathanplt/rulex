CXX      ?= clang++
CXXFLAGS ?= -std=c++23 -Wall -Wextra -Wpedantic -O0 -g

SOURCES = ast.cpp evaluate.cpp test.cpp
HEADERS = ast.hpp types.hpp evaluate.hpp
TARGET  = run_tests

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

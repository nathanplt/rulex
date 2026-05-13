CXX      ?= clang++
CXXFLAGS ?= -std=c++23 -Wall -Wextra -Wpedantic -O0 -g
INCLUDES  = -Isrc

LIB_SOURCES  = src/ast.cpp src/evaluate.cpp src/fold.cpp
LIB_HEADERS  = src/ast.hpp src/types.hpp src/evaluate.hpp src/fold.hpp
TEST_SOURCES = tests/test.cpp

TEST_TARGET = run_tests

.PHONY: all test clean

all: $(TEST_TARGET)

$(TEST_TARGET): $(LIB_SOURCES) $(TEST_SOURCES) $(LIB_HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(LIB_SOURCES) $(TEST_SOURCES) -o $(TEST_TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TEST_TARGET)
	rm -rf $(TEST_TARGET).dSYM


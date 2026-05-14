CXX      ?= clang++
CXXFLAGS ?= -std=c++23 -Wall -Wextra -Wpedantic -O0 -g
INCLUDES  = -Isrc

LIB_SOURCES  = src/ast.cpp src/evaluate.cpp src/fold.cpp src/pretty_print.cpp
LIB_HEADERS  = src/ast.hpp src/types.hpp src/evaluate.hpp src/fold.hpp src/pretty_print.hpp
TEST_SOURCES = tests/test.cpp
EXAMPLE_SOURCES = examples/simple.cpp

TEST_TARGET = run_tests
EXAMPLE_TARGET = run_example

.PHONY: all test clean example

all: $(TEST_TARGET)

$(TEST_TARGET): $(LIB_SOURCES) $(TEST_SOURCES) $(LIB_HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(LIB_SOURCES) $(TEST_SOURCES) -o $(TEST_TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(EXAMPLE_TARGET): $(LIB_SOURCES) $(EXAMPLE_SOURCES) $(LIB_HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(LIB_SOURCES) $(EXAMPLE_SOURCES) -o $(EXAMPLE_TARGET)

example: $(EXAMPLE_TARGET)
	@./$(EXAMPLE_TARGET)

clean:
	rm -f $(TEST_TARGET)
	rm -rf $(TEST_TARGET).dSYM
	rm -f $(EXAMPLE_TARGET)


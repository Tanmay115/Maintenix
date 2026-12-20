CC = gcc
CXX = g++
CPPFLAGS = -Iinclude
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Werror -MMD -MP
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,build/%.o,$(SRC))
LIBOBJ = $(filter-out build/main.o,$(OBJ))
.PHONY: all run test clean
all: build/maintenix
build/%.o: src/%.c
	mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@
build/maintenix: $(OBJ)
	$(CC) $^ -lm -o $@
build/tests: tests/test.cpp $(LIBOBJ) include/common.h
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test.cpp $(LIBOBJ) -lgtest_main -lgtest -pthread -lm -o $@
run: all
	./build/maintenix
test: build/tests
	./build/tests
clean:
	rm -rf build
-include $(OBJ:.o=.d)

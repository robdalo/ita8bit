# Compiler
CXX = g++

# Flags
CXXFLAGS = -std=c++20 -g -Iinclude -Itests/include -Wall

# Target executable
TARGET = ita8bit

# Default target
all: $(TARGET)

$(TARGET): src/main.cpp src/cpu.cpp src/alu.cpp src/flash.cpp src/memory.cpp src/assembler.cpp src/cpu_register.cpp tests/src/assembler_tests.cpp tests/src/alu_tests.cpp tests/src/cpu_tests.cpp tests/src/test_fixture.cpp tests/src/test_runner.cpp
	$(CXX) $(CXXFLAGS) src/main.cpp src/cpu.cpp src/alu.cpp src/flash.cpp src/memory.cpp src/assembler.cpp src/cpu_register.cpp tests/src/assembler_tests.cpp tests/src/alu_tests.cpp tests/src/cpu_tests.cpp tests/src/test_fixture.cpp tests/src/test_runner.cpp -o $(TARGET)

# Clean up
clean:
	rm -f $(TARGET)

.PHONY: all clean
# Compiler
CXX = g++

# Flags
CXXFLAGS = -std=c++20 -g -Wall

# Target executable
TARGET = ita8bit

# Default target
all: $(TARGET)

$(TARGET): main.cpp cpu.cpp alu.cpp flash.cpp memory.cpp assembler.cpp register.cpp tests/assembler_tests.cpp tests/alu_tests.cpp tests/cpu_tests.cpp tests/test_fixture.cpp tests/test_runner.cpp
	$(CXX) $(CXXFLAGS) main.cpp cpu.cpp alu.cpp flash.cpp memory.cpp assembler.cpp register.cpp tests/assembler_tests.cpp tests/alu_tests.cpp tests/cpu_tests.cpp tests/test_fixture.cpp tests/test_runner.cpp -o $(TARGET)

# Clean up
clean:
	rm -f $(TARGET)

.PHONY: all clean
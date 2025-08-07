#include "test_runner.h"

void test_runner::Run() {
    
    cout << "testing..." << endl;

    alu_tests alu;
    assembler_tests assembler;
    cpu_tests cpu;

    assembler.Run();
    alu.Run();
    cpu.Run();
}
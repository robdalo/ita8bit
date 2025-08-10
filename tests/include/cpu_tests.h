#ifndef CPU_TESTS_H
#define CPU_TESTS_H

#include "test_fixture.h"

using namespace std;

class cpu_tests : test_fixture {
    private:
        void Run_Arithmetic(string title, bitset<CPU_REG_SIZE> expected, vector<string> code);        
        void Run_Compare(string title, bitset<CPU_REG_SIZE> expected, vector<string> code);
        void Run_Compare_Equal();
        void Run_Compare_GreaterThan();        
        void Run_Compare_LessThan();
        void Run_Move_MemoryAddress();
        void Run_Move_MemoryAddress(string title, bitset<CPU_REG_SIZE> address, bitset<CPU_REG_SIZE> expected, vector<string> code);
        void Run_Move_Register();
        void Run_Move_Register(string title, bitset<CPU_REG_SIZE> regCode, bitset<CPU_REG_SIZE> expected, vector<string> code);
    public:
        void Run() override;
        void Bootloader();
        void WriteFlash();
        void Run_Add();
        void Run_Compare();
        void Run_Divide();
        void Run_Jump();
        void Run_Jump_Equal();
        void Run_Jump_GreaterThan();
        void Run_Jump_LessThan();
        void Run_Jump_NotEqual();
        void Run_Move();
        void Run_Multiply();
        void Run_Subtract();
};

#endif
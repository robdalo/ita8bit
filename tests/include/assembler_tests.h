#ifndef ASSEMBLER_TESTS_H
#define ASSEMBLER_TESTS_H

#include "test_fixture.h"

using namespace std;

class assembler_tests : test_fixture {
    public:
        void Run() override;
        void Build_Add();
        void Build_Compare();
        void Build_Divide();
        void Build_Jump();
        void Build_Jump_Equal();
        void Build_Jump_GreaterThan();        
        void Build_Jump_LessThan();
        void Build_Jump_NotEqual();        
        void Build_Move_Immediate_MemoryAddress();
        void Build_Move_Immediate_Register();
        void Build_Move_MemoryAddress_MemoryAddress();
        void Build_Move_MemoryAddress_Register();
        void Build_Move_Register_MemoryAddress();
        void Build_Move_Register_Register();
        void Build_Multiply();
        void Build_Sub();
};

#endif
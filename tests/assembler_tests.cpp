#include "assembler_tests.h"

void assembler_tests::Run() {
    
    cout << "testing assembler..." << endl;

    Build_Add();
    Build_Compare();
    Build_Divide();
    Build_Jump();
    Build_Jump_Equal();
    Build_Jump_GreaterThan();
    Build_Jump_LessThan();
    Build_Jump_NotEqual();
    Build_Move_Immediate_MemoryAddress();    
    Build_Move_Immediate_Register();
    Build_Move_MemoryAddress_MemoryAddress();
    Build_Move_MemoryAddress_Register();
    Build_Move_Register_MemoryAddress();
    Build_Move_Register_Register();
    Build_Multiply();
    Build_Sub();
}

void assembler_tests::Build_Add() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = CPU_OP_ADD | CPU_OP_OP1_IS_REGISTER | CPU_OP_OP2_IS_REGISTER;
    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00000111);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00001000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "add r1 r2"
    });

    // assert

    Assert(
        "Build_Add",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Compare() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = CPU_OP_CMP | CPU_OP_OP1_IS_REGISTER | CPU_OP_OP2_IS_REGISTER;
    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00000111);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00001000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "cmp r1 r2"
    });

    // assert

    Assert(
        "Build_Compare",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Divide() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = CPU_OP_DIV | CPU_OP_OP1_IS_REGISTER | CPU_OP_OP2_IS_REGISTER;;
    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00000111);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00001000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "div r1 r2"
    });

    // assert

    Assert(
        "Build_Divide",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Jump() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = bitset<CPU_REG_SIZE>(CPU_OP_JMP);
    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00001000);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00000000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "jmp 008*"
    });

    // assert

    Assert(
        "Build_Jump",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Jump_Equal() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = bitset<CPU_REG_SIZE>(CPU_OP_JEQ);
    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00001010);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00000000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "jeq 010*"
    });

    // assert

    Assert(
        "Build_Jump_Equal",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Jump_NotEqual() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = bitset<CPU_REG_SIZE>(CPU_OP_JNE);
    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00001111);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00000000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "jne 015*"
    });

    // assert

    Assert(
        "Build_Jump_NotEqual",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Jump_LessThan() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = bitset<CPU_REG_SIZE>(CPU_OP_JLT);
    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00100001);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00000000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "jlt 033*"
    });

    // assert

    Assert(
        "Build_Jump_LessThan",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Jump_GreaterThan() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = bitset<CPU_REG_SIZE>(CPU_OP_JGT);
    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00010011);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00000000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "jgt 019*"
    });

    // assert

    Assert(
        "Build_Jump_GreaterThan",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Move_Immediate_Register() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = 
        bitset<CPU_REG_SIZE>(CPU_OP_MOV) | 
        bitset<CPU_REG_SIZE>(CPU_OP_OP2_IS_REGISTER);

    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00000001);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(CPU_REG_R1);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "mov 001 r1"
    });

    // assert

    Assert(
        "Build_Move_Immediate_Register",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Move_Immediate_MemoryAddress() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = 
        bitset<CPU_REG_SIZE>(CPU_OP_MOV) | 
        bitset<CPU_REG_SIZE>(CPU_OP_OP2_IS_MEMORY_ADDRESS);

    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00000010);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00000100);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "mov 002 004*"
    });

    // assert

    Assert(
        "Build_Move_Immediate_MemoryAddress",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Move_MemoryAddress_MemoryAddress() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = 
        bitset<CPU_REG_SIZE>(CPU_OP_MOV) | 
        bitset<CPU_REG_SIZE>(CPU_OP_OP1_IS_MEMORY_ADDRESS) |
        bitset<CPU_REG_SIZE>(CPU_OP_OP2_IS_MEMORY_ADDRESS);

    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00000111);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00011000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "mov 007* 024*"
    });

    // assert

    Assert(
        "Build_Move_MemoryAddress_MemoryAddress",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Move_MemoryAddress_Register() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = 
        bitset<CPU_REG_SIZE>(CPU_OP_MOV) | 
        bitset<CPU_REG_SIZE>(CPU_OP_OP1_IS_MEMORY_ADDRESS) |
        bitset<CPU_REG_SIZE>(CPU_OP_OP2_IS_REGISTER);

    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00000010);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(CPU_REG_R1);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "mov 002* r1"
    });

    // assert

    Assert(
        "Build_Move_MemoryAddress_Register",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Move_Register_MemoryAddress() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = 
        bitset<CPU_REG_SIZE>(CPU_OP_MOV) | 
        bitset<CPU_REG_SIZE>(CPU_OP_OP1_IS_REGISTER) |
        bitset<CPU_REG_SIZE>(CPU_OP_OP2_IS_MEMORY_ADDRESS);

    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(CPU_REG_R1);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00000100);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "mov r1 004*"
    });

    // assert

    Assert(
        "Build_Move_Register_MemoryAddress",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Move_Register_Register() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = 
        bitset<CPU_REG_SIZE>(CPU_OP_MOV) | 
        bitset<CPU_REG_SIZE>(CPU_OP_OP1_IS_REGISTER) |
        bitset<CPU_REG_SIZE>(CPU_OP_OP2_IS_REGISTER);

    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(CPU_REG_R1);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(CPU_REG_R2);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "mov r1 r2"
    });

    // assert

    Assert(
        "Build_Move_Register_Register",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Multiply() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = CPU_OP_MUL | CPU_OP_OP1_IS_REGISTER | CPU_OP_OP2_IS_REGISTER;
    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00000111);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00001000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "mul r1 r2"
    });

    // assert

    Assert(
        "Build_Multiply",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}

void assembler_tests::Build_Sub() {
 
    assembler assembler;

    // expected

    bitset<CPU_REG_SIZE> expOpCode = CPU_OP_SUB | CPU_OP_OP1_IS_REGISTER | CPU_OP_OP2_IS_REGISTER;
    bitset<CPU_REG_SIZE> expOperand1 = bitset<CPU_REG_SIZE>(0b00000111);
    bitset<CPU_REG_SIZE> expOperand2 = bitset<CPU_REG_SIZE>(0b00001000);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "sub r1 r2"
    });

    // assert

    Assert(
        "Build_Sub",
            format("{} {} {}", bytes[0].to_string(), bytes[1].to_string(), bytes[2].to_string()),
            format("{} {} {}", expOpCode.to_string(), expOperand1.to_string(), expOperand2.to_string()),
                bytes[0] == expOpCode &&
                bytes[1] == expOperand1 &&
                bytes[2] == expOperand2);
}
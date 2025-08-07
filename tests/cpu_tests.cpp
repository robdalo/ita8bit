#include "cpu_tests.h"

void cpu_tests::Run() {
    
    cout << "testing cpu..." << endl;

    Bootloader();
    WriteFlash();
    Run_Add();
    Run_Compare();
    Run_Divide();
    Run_Jump();
    Run_Jump_Equal();
    Run_Jump_GreaterThan();
    Run_Jump_LessThan();
    Run_Jump_NotEqual();
    Run_Move();
    Run_Multiply();
    Run_Subtract();
}

void cpu_tests::Bootloader() {

    assembler assembler;
    cpu cpu(GetCPUSettings());

    // expected

    bitset<CPU_REG_SIZE> expBootAddress = bitset<CPU_REG_SIZE>(CPU_ADD_BOOT);

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "mov 001 r1",
        "mov 023 r2",
        "mov 004 r1",
        "mov 036 r2",
        "jmp 000"
    });

    cpu.WriteFlash(bytes);
    cpu.Bootloader();

    // assert

    array<bitset<CPU_REG_SIZE>, RAM_MEM_SIZE> memory = cpu.GetMemory().Read();

    for (size_t i=0; i<bytes.size(); i++) {

        Assert(
            "CPU_Bootloader",
                format("{:03} {}", i, memory[i].to_string()),
                format("{:03} {}", i, bytes[i].to_string()),
                    memory[i] == bytes[i]);
    }

    bitset<CPU_REG_SIZE> ip = cpu.GetRegister(CPU_REG_IP).Read();

    Assert(
        "CPU_Bootloader",
            format("IP {}", ip.to_string()),
            format("IP {}", expBootAddress.to_string()),
                ip == expBootAddress);
}

void cpu_tests::WriteFlash() {

    assembler assembler;
    cpu cpu(GetCPUSettings());

    // execute
    
    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build({
        "mov 001 r1",
        "mov 023 r2",
        "mov 004 r1",
        "mov 036 r2",
        "jmp 000"
    });

    cpu.WriteFlash(bytes);

    // assert

    vector<bitset<CPU_REG_SIZE>> flash = cpu.GetFlash().Read();

    for (size_t i=0; i<bytes.size(); i++) {

        Assert(
            "CPU_WriteFlash",
                format("{:03} {}", i, flash[i].to_string()),
                format("{:03} {}", i, bytes[i].to_string()),
                    flash[i] == bytes[i]);
    }
}

void cpu_tests::Run_Add() {

    Run_Arithmetic("Run_Add_Immediate_Immediate", 27, {
        "add 012 015"
    });

    Run_Arithmetic("Run_Add_Immediate_MemoryAddress", 63, {
        "mov 029 072*",
        "add 034 072*"
    });

    Run_Arithmetic("Run_Add_Immediate_Register", 60, {
        "mov 028 r2",
        "add 032 r2"
    });

    Run_Arithmetic("Run_Add_MemoryAddress_Immediate", 11, {
        "mov 003 091*",
        "add 091* 008"
    });

    Run_Arithmetic("Run_Add_MemoryAddress_MemoryAddress", 39, {
        "mov 008 091*",
        "mov 031 063*",
        "add 091* 063*"
    });

    Run_Arithmetic("Run_Add_MemoryAddress_Register", 36, {
        "mov 017 055*",
        "mov 019 r1",
        "add 055* r1"
    });
    
    Run_Arithmetic("Run_Add_Register_Immediate", 63, {
        "mov 045 r1",
        "add r1 018"
    });

    Run_Arithmetic("Run_Add_Register_MemoryAddress", 192, {
        "mov 101 r1",
        "mov 091 183*",
        "add r1 183*"
    });

    Run_Arithmetic("Run_Add_Register_Register", 242, {
        "mov 239 r1",
        "mov 003 r2",
        "add r1 r2"
    });
}

void cpu_tests::Run_Compare() {
    
    Run_Compare_Equal();
    Run_Compare_GreaterThan();
    Run_Compare_LessThan();
}

void cpu_tests::Run_Compare_Equal() {

    Run_Compare(
        "Run_Compare_Equal_Immediate_Immediate", CPU_REG_CR_EQUAL, {
            "cmp 024 024" });

    Run_Compare(
        "Run_Compare_Equal_Immediate_Register", CPU_REG_CR_EQUAL, {
            "mov 011 r2",
            "cmp 011 r2" });

    Run_Compare(
        "Run_Compare_Equal_Immediate_MemoryAddress", CPU_REG_CR_EQUAL, {
            "mov 017 072*",
            "cmp 017 072*" });

    Run_Compare(
        "Run_Compare_Equal_MemoryAddress_Immediate", CPU_REG_CR_EQUAL, {
            "mov 083 108*",
            "cmp 108* 083" });

    Run_Compare(
        "Run_Compare_Equal_MemoryAddress_MemoryAddress", CPU_REG_CR_EQUAL, {
            "mov 089 108*",
            "mov 089 047*",
            "cmp 108* 047*" });

    Run_Compare(
        "Run_Compare_Equal_MemoryAddress_Register", CPU_REG_CR_EQUAL, {
            "mov 031 071*",
            "mov 031 r1",
            "cmp 071* r1" });

    Run_Compare(
        "Run_Compare_Equal_Register_Immediate", CPU_REG_CR_EQUAL, {
            "mov 015 r1",
            "cmp r1 015" });

    Run_Compare(
        "Run_Compare_Equal_Register_MemoryAddress", CPU_REG_CR_EQUAL, {
            "mov 028 r1",
            "mov 028 101*",
            "cmp r1 101*" });

    Run_Compare(
        "Run_Compare_Equal_Register_Register", CPU_REG_CR_EQUAL, {
            "mov 027 r1",
            "mov 027 r2",
            "cmp r1 r2" });
}

void cpu_tests::Run_Compare_GreaterThan() {

    Run_Compare(
        "Run_Compare_GreaterThan_Immediate_Immediate", CPU_REG_CR_GREATER_THAN, {
            "cmp 025 024" });

    Run_Compare(
        "Run_Compare_GreaterThan_Immediate_Register", CPU_REG_CR_GREATER_THAN, {
            "mov 011 r2",
            "cmp 012 r2" });

    Run_Compare(
        "Run_Compare_GreaterThan_Immediate_MemoryAddress", CPU_REG_CR_GREATER_THAN, {
            "mov 017 072*",
            "cmp 018 072*" });

    Run_Compare(
        "Run_Compare_GreaterThan_MemoryAddress_Immediate", CPU_REG_CR_GREATER_THAN, {
            "mov 084 108*",
            "cmp 108* 083" });

    Run_Compare(
        "Run_Compare_GreaterThan_MemoryAddress_MemoryAddress", CPU_REG_CR_GREATER_THAN, {
            "mov 090 108*",
            "mov 089 047*",
            "cmp 108* 047*" });

    Run_Compare(
        "Run_Compare_GreaterThan_MemoryAddress_Register", CPU_REG_CR_GREATER_THAN, {
            "mov 032 071*",
            "mov 031 r1",
            "cmp 071* r1" });

    Run_Compare(
        "Run_Compare_GreaterThan_Register_Immediate", CPU_REG_CR_GREATER_THAN, {
            "mov 016 r1",
            "cmp r1 015" });

    Run_Compare(
        "Run_Compare_GreaterThan_Register_MemoryAddress", CPU_REG_CR_GREATER_THAN, {
            "mov 029 r1",
            "mov 028 101*",
            "cmp r1 101*" });

    Run_Compare(
        "Run_Compare_GreaterThan_Register_Register", CPU_REG_CR_GREATER_THAN, {
            "mov 028 r1",
            "mov 027 r2",
            "cmp r1 r2" });
}

void cpu_tests::Run_Compare_LessThan() {

    Run_Compare(
        "Run_Compare_LessThan_Immediate_Immediate", CPU_REG_CR_LESS_THAN, {
            "cmp 023 024" });

    Run_Compare(
        "Run_Compare_LessThan_Immediate_Register", CPU_REG_CR_LESS_THAN, {
            "mov 011 r2",
            "cmp 010 r2" });

    Run_Compare(
        "Run_Compare_LessThan_Immediate_MemoryAddress", CPU_REG_CR_LESS_THAN, {
            "mov 017 072*",
            "cmp 016 072*" });

    Run_Compare(
        "Run_Compare_LessThan_MemoryAddress_Immediate", CPU_REG_CR_LESS_THAN, {
            "mov 082 108*",
            "cmp 108* 083" });

    Run_Compare(
        "Run_Compare_LessThan_MemoryAddress_MemoryAddress", CPU_REG_CR_LESS_THAN, {
            "mov 088 108*",
            "mov 089 047*",
            "cmp 108* 047*" });

    Run_Compare(
        "Run_Compare_LessThan_MemoryAddress_Register", CPU_REG_CR_LESS_THAN, {
            "mov 030 071*",
            "mov 031 r1",
            "cmp 071* r1" });

    Run_Compare(
        "Run_Compare_LessThan_Register_Immediate", CPU_REG_CR_LESS_THAN, {
            "mov 014 r1",
            "cmp r1 015" });

    Run_Compare(
        "Run_Compare_LessThan_Register_MemoryAddress", CPU_REG_CR_LESS_THAN, {
            "mov 027 r1",
            "mov 028 101*",
            "cmp r1 101*" });

    Run_Compare(
        "Run_Compare_LessThan_Register_Register", CPU_REG_CR_LESS_THAN, {
            "mov 026 r1",
            "mov 027 r2",
            "cmp r1 r2" });          
}

void cpu_tests::Run_Compare(
    string title, 
    bitset<CPU_REG_SIZE> expected,    
    vector<string> code) {

    cpu cpu = GetCPU(code);

    // execute

    cpu.Run();

    // assert

    bitset<CPU_REG_SIZE> actual = cpu.GetRegister(CPU_REG_CR).Read();

    Assert(
        title,
            format("CR {}", actual.to_string()),
            format("CR {}", expected.to_string()),
                actual == expected);
}

void cpu_tests::Run_Divide() {

    Run_Arithmetic(
        "Run_Divide_Immediate_Immediate", 8, {
            "div 003 024"
    });

    Run_Arithmetic(
        "Run_Divide_Immediate_MemoryAddress", 3, {
            "mov 027 082*",
            "div 009 082*"
    });

    Run_Arithmetic(
        "Run_Divide_Immediate_Register", 9, {
            "mov 081 r1",
            "div 009 r1"
    });

    Run_Arithmetic(
        "Run_Divide_MemoryAddress_Immediate", 8, {
            "mov 003 222*",
            "div 222* 024"
    });

    Run_Arithmetic(
        "Run_Divide_MemoryAddress_MemoryAddress", 3, {
            "mov 009 109*",
            "mov 027 217*",
            "div 109* 217*"
    });

    Run_Arithmetic(
        "Run_Divide_MemoryAddress_Register", 9, {
            "mov 009 r1",
            "mov 081 r2",
            "div r1 r2"
    });

    Run_Arithmetic(
        "Run_Divide_Register_Immediate", 8, {
            "mov 003 r1",
            "div r1 024"
    });

    Run_Arithmetic(
        "Run_Divide_Register_MemoryAddress", 3, {
            "mov 009 r1",
            "mov 027 r2",
            "div r1 r2"
    });

    Run_Arithmetic(
        "Run_Divide_Register_Register", 9, {
            "mov 009 r1",
            "mov 081 r2",
            "div r1 r2"
    });
}

void cpu_tests::Run_Jump() {

    cpu cpu = GetCPU({
        "mov 057 r1",
        "jmp 009*",
        "mov 058 r1",
        "mov 059 r2"
    });

    // expected

    bitset<CPU_REG_SIZE> expR1 = bitset<CPU_REG_SIZE>(57);
    bitset<CPU_REG_SIZE> expR2 = bitset<CPU_REG_SIZE>(59);

    // execute

    cpu.Run();

    // assert

    bitset<CPU_REG_SIZE> actualR1 = cpu.GetRegister(CPU_REG_R1).Read();
    bitset<CPU_REG_SIZE> actualR2 = cpu.GetRegister(CPU_REG_R2).Read();

    Assert(
        "CPU_Run_Jump",
            format("R1 {} R2 {}", actualR1.to_string(), actualR2.to_string()),
            format("R1 {} R2 {}", expR1.to_string(), expR2.to_string()),
                actualR1 == expR1 &&
                actualR2 == expR2);
}

void cpu_tests::Run_Jump_Equal() {

    // first jump should be skipped
    // second jump should be executed
    // jeq should only execute if the equal flag is set in the condition register

    cpu cpu = GetCPU({
        "jeq 018*",
        "mov 057 r1",
        "mov 002 cr",
        "jeq 015*",
        "mov 058 r1",
        "mov 059 r2"
    });

    // expected

    bitset<CPU_REG_SIZE> expR1 = bitset<CPU_REG_SIZE>(57);
    bitset<CPU_REG_SIZE> expR2 = bitset<CPU_REG_SIZE>(59);

    // execute

    cpu.Run();

    // assert

    bitset<CPU_REG_SIZE> actualR1 = cpu.GetRegister(CPU_REG_R1).Read();
    bitset<CPU_REG_SIZE> actualR2 = cpu.GetRegister(CPU_REG_R2).Read();

    Assert(
        "CPU_Run_Jump_Equal",
            format("R1 {} R2 {}", actualR1.to_string(), actualR2.to_string()),
            format("R1 {} R2 {}", expR1.to_string(), expR2.to_string()),
                actualR1 == expR1 &&
                actualR2 == expR2);
}

void cpu_tests::Run_Jump_GreaterThan() {

    // first jump should be skipped
    // second jump should be executed
    // jgt should only execute if the greater than flag is set in the condition register

    cpu cpu = GetCPU({
        "jgt 018*",
        "mov 057 r1",
        "mov 008 cr",
        "jgt 015*",
        "mov 058 r1",
        "mov 059 r2"
    });

    // expected

    bitset<CPU_REG_SIZE> expR1 = bitset<CPU_REG_SIZE>(57);
    bitset<CPU_REG_SIZE> expR2 = bitset<CPU_REG_SIZE>(59);

    // execute

    cpu.Run();

    // assert

    bitset<CPU_REG_SIZE> actualR1 = cpu.GetRegister(CPU_REG_R1).Read();
    bitset<CPU_REG_SIZE> actualR2 = cpu.GetRegister(CPU_REG_R2).Read();

    Assert(
        "CPU_Run_Jump_GreaterThan",
            format("R1 {} R2 {}", actualR1.to_string(), actualR2.to_string()),
            format("R1 {} R2 {}", expR1.to_string(), expR2.to_string()),
                actualR1 == expR1 &&
                actualR2 == expR2);
}

void cpu_tests::Run_Jump_LessThan() {

    // first jump should be skipped
    // second jump should be executed
    // jlt should only execute if the less than flag is set in the condition register

    cpu cpu = GetCPU({
        "jlt 018*",
        "mov 057 r1",
        "mov 004 cr",
        "jlt 015*",
        "mov 058 r1",
        "mov 059 r2"
    });

    // expected

    bitset<CPU_REG_SIZE> expR1 = bitset<CPU_REG_SIZE>(57);
    bitset<CPU_REG_SIZE> expR2 = bitset<CPU_REG_SIZE>(59);

    // execute

    cpu.Run();

    // assert

    bitset<CPU_REG_SIZE> actualR1 = cpu.GetRegister(CPU_REG_R1).Read();
    bitset<CPU_REG_SIZE> actualR2 = cpu.GetRegister(CPU_REG_R2).Read();

    Assert(
        "CPU_Run_Jump_LessThan",
            format("R1 {} R2 {}", actualR1.to_string(), actualR2.to_string()),
            format("R1 {} R2 {}", expR1.to_string(), expR2.to_string()),
                actualR1 == expR1 &&
                actualR2 == expR2);
}

void cpu_tests::Run_Jump_NotEqual() {

    // first jump should be skipped
    // second jump should be executed
    // jne should only execute if the less than or greater than flag is set in the condition register

    cpu cpu = GetCPU({
        "jne 018*",
        "mov 057 r1",
        "mov 004 cr",
        "jne 015*",
        "mov 058 r1",
        "mov 059 r2"
    });

    // expected

    bitset<CPU_REG_SIZE> expR1 = bitset<CPU_REG_SIZE>(57);
    bitset<CPU_REG_SIZE> expR2 = bitset<CPU_REG_SIZE>(59);

    // execute

    cpu.Run();

    // assert

    bitset<CPU_REG_SIZE> actualR1 = cpu.GetRegister(CPU_REG_R1).Read();
    bitset<CPU_REG_SIZE> actualR2 = cpu.GetRegister(CPU_REG_R2).Read();

    Assert(
        "CPU_Run_Jump_NotEqual",
            format("R1 {} R2 {}", actualR1.to_string(), actualR2.to_string()),
            format("R1 {} R2 {}", expR1.to_string(), expR2.to_string()),
                actualR1 == expR1 &&
                actualR2 == expR2);
}

void cpu_tests::Run_Move() {

    Run_Move_MemoryAddress();
    Run_Move_Register();
}

void cpu_tests::Run_Move_MemoryAddress() {

    Run_Move_MemoryAddress(
        "CPU_Run_Move_Immediate_MemoryAddress", 8, 12, {
            "mov 012 008*"
    });

    Run_Move_MemoryAddress(
        "CPU_Run_Move_MemoryAddress_MemoryAddress", 19, 64, {
            "mov 064 011*",
            "mov 011* 019*"
    });

    Run_Move_MemoryAddress(
        "CPU_Run_Move_Register_MemoryAddress", 125, 53, {
            "mov 053 r1",
            "mov r1 125*"
    });
}

void cpu_tests::Run_Move_Register() {

    Run_Move_Register(
        "CPU_Run_Move_Immediate_Register", CPU_REG_R1, 31, {
            "mov 031 r1"
    });

    Run_Move_Register(
        "CPU_Run_Move_MemoryAddress_Register", CPU_REG_R2, 41, {
            "mov 041 017*",
            "mov 017* r2"
    });    

    Run_Move_Register(
        "CPU_Run_Move_Register_Register", CPU_REG_R2, 57, {
            "mov 057 r1",
            "mov r1 r2"
    });
}

void cpu_tests::Run_Move_MemoryAddress(
    string title, 
    bitset<CPU_REG_SIZE> address,
    bitset<CPU_REG_SIZE> expected,
    vector<string> code) {

    cpu cpu = GetCPU(code);

    // execute

    cpu.Run();

    // assert

    bitset<CPU_REG_SIZE> actual = cpu.GetMemory().Read(address);

    Assert(
        title,
            format("{} {}", address.to_string(), actual.to_string()),
            format("{} {}", address.to_string(), expected.to_string()),
                actual == expected);
}

void cpu_tests::Run_Move_Register(
    string title, 
    bitset<CPU_REG_SIZE> regCode,
    bitset<CPU_REG_SIZE> expected,
    vector<string> code) {

    cpu cpu = GetCPU(code);

    // execute

    cpu.Run();

    // assert

    bitset<CPU_REG_SIZE> actual = cpu.GetRegister(regCode).Read();

    Assert(
        title,
            format("{} {}", regCode.to_string(), actual.to_string()),
            format("{} {}", regCode.to_string(), expected.to_string()),
                actual == expected);
}

void cpu_tests::Run_Multiply() {

    Run_Arithmetic(
        "Run_Multiply_Immediate_Immediate", 72, {
            "mul 003 024"
    });

    Run_Arithmetic(
        "Run_Multiply_Immediate_MemoryAddress", 108, {
            "mov 027 082*",
            "mul 004 082*"
    });

    Run_Arithmetic(
        "Run_Multiply_Immediate_Register", 63, {
            "mov 007 r1",
            "mul 009 r1"
    });

    Run_Arithmetic(
        "Run_Multiply_MemoryAddress_Immediate", 40, {
            "mov 002 222*",
            "mul 222* 020"
    });

    Run_Arithmetic(
        "Run_Multiply_MemoryAddress_MemoryAddress", 243, {
            "mov 009 109*",
            "mov 027 217*",
            "mul 109* 217*"
    });

    Run_Arithmetic(
        "Run_Multiply_MemoryAddress_Register", 99, {
            "mov 009 r1",
            "mov 011 r2",
            "mul r1 r2"
    });

    Run_Arithmetic(
        "Run_Multiply_Register_Immediate", 196, {
            "mov 098 r1",
            "mul r1 002"
    });

    Run_Arithmetic(
        "Run_Multiply_Register_MemoryAddress", 54, {
            "mov 002 r1",
            "mov 027 r2",
            "mul r1 r2"
    });

    Run_Arithmetic(
        "Run_Multiply_Register_Register", 85, {
            "mov 017 r1",
            "mov 005 r2",
            "mul r1 r2"
    });
}

void cpu_tests::Run_Arithmetic(
    string title, 
    bitset<CPU_REG_SIZE> expected, 
    vector<string> code) {

    cpu cpu = GetCPU(code);

    // execute

    cpu.Run();

    // assert

    bitset<CPU_REG_SIZE> actual = cpu.GetRegister(CPU_REG_AR).Read();

    Assert(
        title,
            format("CR {}", actual.to_string()),
            format("CR {}", expected.to_string()),
                actual == expected);
}

void cpu_tests::Run_Subtract() {

    Run_Arithmetic("Run_Subtract_Immediate_Immediate", 36, {
        "sub 011 047"
    });

    Run_Arithmetic("Run_Subtract_Immediate_MemoryAddress", 18, {
        "mov 023 126*",
        "sub 005 126*"
    });

    Run_Arithmetic("Run_Subtract_Immediate_Register", 3, {
        "mov 124 r1",
        "sub 121 r1"
    });

    Run_Arithmetic("Run_Subtract_MemoryAddress_Immediate", 247, {
        "mov 007 252*",
        "sub 252* 254"
    });

    Run_Arithmetic("Run_Subtract_MemoryAddress_MemoryAddress", 6, {
        "mov 018 198*",
        "mov 012 197*",
        "sub 197* 198*"
    });        

    Run_Arithmetic("Run_Subtract_MemoryAddress_Register", 64, {
        "mov 136 103*",
        "mov 200 r1",
        "sub 103* r1"
    });

    Run_Arithmetic("Run_Subtract_Register_Immediate", 2, {
        "mov 001 r1",
        "sub r1 003"
    });

    Run_Arithmetic("Run_Subtract_Register_MemoryAddress", 14, {
        "mov 065 r1",
        "mov 079 071*",
        "sub r1 071*"
    });

    Run_Arithmetic("Run_Subtract_Register_Register", 32, {
        "mov 049 r1",
        "mov 081 r2",
        "sub r1 r2"
    });
}
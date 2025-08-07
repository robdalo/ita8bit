#include "cpu.h"

cpu::cpu(cpu_settings settings) {
    _settings = settings;
}

void cpu::Add() {

    LogInstruction("add", _o1.Read(), _o2.Read(), _ip.Read());

    // execute

    bitset<CPU_REG_SIZE> value1 = GetValue(_o1.Read(), CPU_OP_OP1_IS_MEMORY_ADDRESS, CPU_OP_OP1_IS_REGISTER);
    bitset<CPU_REG_SIZE> value2 = GetValue(_o2.Read(), CPU_OP_OP2_IS_MEMORY_ADDRESS, CPU_OP_OP2_IS_REGISTER);

    _alu.Add(value1, value2, _ar, _cr);
}

void cpu::Bootloader() {
    
    Log("bootloader...");

    // read operating system from flash memory and write to memory

    vector<bitset<CPU_REG_SIZE>> bytes;

    for (bitset<CPU_REG_SIZE> byte : _flash.Read()) {
        bytes.push_back(byte);
    }

    _memory.Write(CPU_ADD_BOOT, bytes);

    // set instruction pointer to initial boot address

    _ip.Write(CPU_ADD_BOOT);
}

void cpu::Compare() {

    LogInstruction("cmp", _o1.Read(), _o2.Read(), _ip.Read());

    // execute

    bitset<CPU_REG_SIZE> value1 = GetValue(_o1.Read(), CPU_OP_OP1_IS_MEMORY_ADDRESS, CPU_OP_OP1_IS_REGISTER);
    bitset<CPU_REG_SIZE> value2 = GetValue(_o2.Read(), CPU_OP_OP2_IS_MEMORY_ADDRESS, CPU_OP_OP2_IS_REGISTER);    

    // set condition register status bit indicating less than, greater than or equal

    if (value1.to_ulong() < value2.to_ulong())
        _cr.Write(CPU_REG_CR_LESS_THAN);
    else if (value1.to_ulong() > value2.to_ulong())
        _cr.Write(CPU_REG_CR_GREATER_THAN);
    else
        _cr.Write(CPU_REG_CR_EQUAL);
}

void cpu::Divide() {

    LogInstruction("div", _o1.Read(), _o2.Read(), _ip.Read());

    // execute

    bitset<CPU_REG_SIZE> value1 = GetValue(_o1.Read(), CPU_OP_OP1_IS_MEMORY_ADDRESS, CPU_OP_OP1_IS_REGISTER);
    bitset<CPU_REG_SIZE> value2 = GetValue(_o2.Read(), CPU_OP_OP2_IS_MEMORY_ADDRESS, CPU_OP_OP2_IS_REGISTER);

    _alu.Divide(value1, value2, _ar, _cr);
}

void cpu::Dump() {
    
    if (!_settings.Dump)
        return;

    // dump registers

    Log("registers...");
    LogRegister("IP", _ip.Read());
    LogRegister("IR", _ir.Read());
    LogRegister("O1", _ir.Read());
    LogRegister("O2", _ir.Read());
    LogRegister("CR", _cr.Read());
    LogRegister("AR", _ar.Read());
    LogRegister("R1", _r1.Read());
    LogRegister("R2", _r2.Read());

    // dump memory

    _memory.Dump();

    // dump flash memory

    _flash.Dump();
}

int cpu::GetOperation() {
    
    bitset<CPU_REG_SIZE> instruction = _ir.Read();

    // clear operand mode flags

    instruction &= ~(
        CPU_OP_OP1_IS_REGISTER |
        CPU_OP_OP2_IS_REGISTER |
        CPU_OP_OP1_IS_MEMORY_ADDRESS |
        CPU_OP_OP2_IS_MEMORY_ADDRESS
    );

    return (int)(instruction.to_ulong());
}

flash& cpu::GetFlash() {
    return _flash;
}

memory& cpu::GetMemory() {
    return _memory;
}

cpu_register& cpu::GetRegister(bitset<CPU_REG_SIZE> code) {

    switch (((int)(code.to_ulong()))) {

        case CPU_REG_IP: return _ip;
        case CPU_REG_IR: return _ir;
        case CPU_REG_O1: return _o1;
        case CPU_REG_O2: return _o2;        
        case CPU_REG_CR: return _cr;
        case CPU_REG_AR: return _ar;
        case CPU_REG_R1: return _r1;
        case CPU_REG_R2: return _r2;

        default: return _r1;
    }
}

bitset<CPU_REG_SIZE> cpu::GetValue(
    bitset<CPU_REG_SIZE> operand,
    bitset<CPU_REG_SIZE> isMemoryAddress,
    bitset<CPU_REG_SIZE> isRegister) {

    // check operand mode status

    bitset<CPU_REG_SIZE> value;

    // if operand is a register, fetch the value from the register

    if (_ir.Test(isRegister))
        value = GetRegister(operand).Read();

    // if operand is a memory address, fetch the value from the memory address

    else if (_ir.Test(isMemoryAddress))
        value = _memory.Read(operand);

    // operand is not a register or memory address, so it must be a hard coded value

    else
        value = operand;

    return value;
}

void cpu::IncrementInstructionPointer() {

    // do not increment instruction pointer if jump instruction executed

    if (_cr.Test(CPU_REG_CR_JUMP))
        return;

    _ip.Write((int)(_ip.Read().to_ulong()) + CPU_IP_INCREMENT);
}

void cpu::Jump() {

    LogInstruction("jmp", _o1.Read(), _ip.Read());

    // execute

    _ip.Write(_o1.Read());

    // set status bit to indicate jump has executed

    _cr.Write(_cr.Read() | bitset<CPU_REG_SIZE>(CPU_REG_CR_JUMP));
}

void cpu::JumpEqual() {

    LogInstruction("jeq", _o1.Read(), _ip.Read());

    // check condition register for equality

    if (!_cr.Test(CPU_REG_CR_EQUAL)) // bit set indicates equality
        return;

    // execute

    _ip.Write(_o1.Read());

    // set status bit to indicate jump has executed

    _cr.Write(_cr.Read() | bitset<CPU_REG_SIZE>(CPU_REG_CR_JUMP));
}

void cpu::JumpGreaterThan() {

    LogInstruction("jgt", _o1.Read(), _ip.Read());

    // check condition register for greater than

    if (!_cr.Test(CPU_REG_CR_GREATER_THAN)) // bit set indicates greater than
        return;

    // execute

    _ip.Write(_o1.Read());

    // set status bit to indicate jump has executed

    _cr.Write(_cr.Read() | bitset<CPU_REG_SIZE>(CPU_REG_CR_JUMP));
}

void cpu::JumpLessThan() {

    LogInstruction("jlt", _o1.Read(), _ip.Read());

    // check condition register for less than

    if (!_cr.Test(CPU_REG_CR_LESS_THAN)) // bit set indicates less than
        return;

    // execute

    _ip.Write(_o1.Read());

    // set status bit to indicate jump has executed

    _cr.Write(_cr.Read() | bitset<CPU_REG_SIZE>(CPU_REG_CR_JUMP));
}

void cpu::JumpNotEqual() {

    LogInstruction("jne", _o1.Read(), _ip.Read());

    // check condition register for non equality

    if (!_cr.Test(CPU_REG_CR_GREATER_THAN | CPU_REG_CR_LESS_THAN))
        return;

    // execute

    _ip.Write(_o1.Read());

    // set status bit to indicate jump has executed

    _cr.Write(_cr.Read() | bitset<CPU_REG_SIZE>(CPU_REG_CR_JUMP));
}

void cpu::Log(string value) {

    if (!_settings.Logging)
        return;

    cout << value << endl;
}

void cpu::LogInstruction(string operation, bitset<CPU_REG_SIZE> operand1, bitset<CPU_REG_SIZE> ip) {
    
    if (_settings.Binary)
        Log(format("{} {} {}", ip.to_string(), operation, operand1.to_string()));
    else
        Log(format("{:03} {} {:03}", ip.to_ulong(), operation, operand1.to_ulong()));
}

void cpu::LogInstruction(string operation, bitset<CPU_REG_SIZE> operand1, bitset<CPU_REG_SIZE> operand2, bitset<CPU_REG_SIZE> ip) {
    
    if (_settings.Binary)
        Log(format("{} {} {} {}", ip.to_string(), operation, operand1.to_string(), operand2.to_string()));
    else
        Log(format("{:03} {} {:03} {:03}", ip.to_ulong(), operation, operand1.to_ulong(), operand2.to_ulong()));
}

void cpu::LogRegister(string reg, bitset<CPU_REG_SIZE> value) {
    Log(format("{} {}", reg, value.to_string()));
}

void cpu::LogRegisters() {

    if (!_settings.Registers)
        return;

    if (_settings.Binary)
        Log(format("R1 {} R2 {}", _r1.Read().to_string(), _r2.Read().to_string()));
    else
        Log(format("R1 {} R2 {}", _r1.Read().to_ulong(), _r2.Read().to_ulong()));
}

void cpu::Move() {

    LogInstruction("mov", _o1.Read(), _o2.Read(), _ip.Read());

    // get operands

    bitset<CPU_REG_SIZE> operand1 = _o1.Read();
    bitset<CPU_REG_SIZE> operand2 = _o2.Read();

    // get value from operand

    bitset<CPU_REG_SIZE> value = GetValue(operand1, CPU_OP_OP1_IS_MEMORY_ADDRESS, CPU_OP_OP1_IS_REGISTER);

    // get target from operand and write value

    WriteValue(operand2, value);
}

void cpu::Multiply() {

    LogInstruction("mul", _o1.Read(), _o2.Read(), _ip.Read());

    // execute

    bitset<CPU_REG_SIZE> value1 = GetValue(_o1.Read(), CPU_OP_OP1_IS_MEMORY_ADDRESS, CPU_OP_OP1_IS_REGISTER);
    bitset<CPU_REG_SIZE> value2 = GetValue(_o2.Read(), CPU_OP_OP2_IS_MEMORY_ADDRESS, CPU_OP_OP2_IS_REGISTER);

    _alu.Multiply(value1, value2, _ar, _cr);
}

void cpu::Run() {

    Log("running...");

    while (_running) {
        
        // fetch instruction from memory and load registers

        int address = (int)(_ip.Read().to_ulong());

        _ir.Write(_memory.Read(address));
        _o1.Write(_memory.Read(address + 1));
        _o2.Write(_memory.Read(address + 2));

        // get out if we have reached the end of the program

        if (_ir.Read() == 0)
            break;

        // decode and execute instruction

        switch (GetOperation()) {

            case CPU_OP_ADD: Add(); break;
            case CPU_OP_CMP: Compare(); break;
            case CPU_OP_DIV: Divide(); break;
            case CPU_OP_JMP: Jump(); break;
            case CPU_OP_JLT: JumpLessThan(); break;
            case CPU_OP_JGT: JumpGreaterThan(); break;
            case CPU_OP_JEQ: JumpEqual(); break;
            case CPU_OP_JNE: JumpNotEqual(); break;
            case CPU_OP_MOV: Move(); break;
            case CPU_OP_MUL: Multiply(); break;
            case CPU_OP_SUB: Subtract(); break;

            default: break;
        }

        // check status flags

        if (_cr.Test(CPU_REG_CR_OVERFLOW))
            throw new logic_error("Arithmetic overflow");

        // increment program counter

        IncrementInstructionPointer();

        // clear temporal status flags

        _cr.Clear(CPU_REG_CR_JUMP);

        // log registers

        LogRegisters();

        // sync clock

        SyncClock();
    }
}

void cpu::Subtract() {

    LogInstruction("sub", _o1.Read(), _o2.Read(), _ip.Read());

    // execute

    bitset<CPU_REG_SIZE> value1 = GetValue(_o1.Read(), CPU_OP_OP1_IS_MEMORY_ADDRESS, CPU_OP_OP1_IS_REGISTER);
    bitset<CPU_REG_SIZE> value2 = GetValue(_o2.Read(), CPU_OP_OP2_IS_MEMORY_ADDRESS, CPU_OP_OP2_IS_REGISTER);

    _alu.Subtract(value1, value2, _ar, _cr);
}

void cpu::SyncClock() {
    int wait = 1.0 / _settings.ClockSpeed * 1000;
    this_thread::sleep_for(chrono::milliseconds(wait));
}

void cpu::WriteFlash(vector<bitset<CPU_REG_SIZE>> bytes) {
    
    Log("flash...");

    // write operating system to flash memory

    _flash.Clear();
    _flash.Write(bytes);
}

void cpu::WriteValue(bitset<CPU_REG_SIZE> operand, bitset<CPU_REG_SIZE> value) {

    // if operand2 is a register, write the value to the register

    if (_ir.Test(CPU_OP_OP2_IS_REGISTER))
        GetRegister(operand).Write(value);

    // if operand2 is a memory address, write the value to the memory address

    else if (_ir.Test(CPU_OP_OP2_IS_MEMORY_ADDRESS))
        _memory.Write(operand, value);
}
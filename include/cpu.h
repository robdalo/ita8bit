#ifndef CPU_H
#define CPU_H

#include <chrono>
#include <thread>

#include "alu.h"
#include "assembler.h"
#include "cpu_register.h"
#include "cpu_settings.h"
#include "flash.h"
#include "memory.h"


using namespace std;

class cpu {
    private:
		cpu_register _ip; // instruction pointer
		cpu_register _ir; // instruction register
		cpu_register _o1; // operand register 1
		cpu_register _o2; // operand register 2
		cpu_register _ar; // accumulator register
		cpu_register _cr; // condition register
		cpu_register _r1; // general purpose register 1
		cpu_register _r2; // general purpose register 2

		alu _alu;
		cpu_settings _settings;
		flash _flash;
		memory _memory;

		bool _running = true;

		int GetOperation();
		bitset<CPU_REG_SIZE> GetValue(bitset<CPU_REG_SIZE> operand, bitset<CPU_REG_SIZE> isRegister, bitset<CPU_REG_SIZE> isMemoryAddress);
		void IncrementInstructionPointer();
		void Log(string value);
		void LogInstruction(string operation, bitset<CPU_REG_SIZE> operand1, bitset<CPU_REG_SIZE> ip);
		void LogInstruction(string operation, bitset<CPU_REG_SIZE> operand1, bitset<CPU_REG_SIZE> operand2, bitset<CPU_REG_SIZE> ip);
		void LogRegister(string reg, bitset<CPU_REG_SIZE> value);
		void LogRegisters();
		void SyncClock();
		void WriteValue(bitset<CPU_REG_SIZE> operand, bitset<CPU_REG_SIZE> value);

		// instructions

		void Add();
		void Compare();
		void Divide();
		void Jump();
		void JumpEqual();
		void JumpGreaterThan();
		void JumpLessThan();
		void JumpNotEqual();
		void Move();
		void Multiply();
		void Subtract();

    public:
		cpu(cpu_settings settings);
		void Bootloader();
		void Dump();
		flash& GetFlash();
		memory& GetMemory();
		cpu_register& GetRegister(bitset<CPU_REG_SIZE> code);
		void Run();
		void WriteFlash(vector<bitset<CPU_REG_SIZE>> bytes);
};

#endif
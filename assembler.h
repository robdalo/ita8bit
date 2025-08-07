#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <bitset>
#include <iostream>
#include <string>
#include <vector>

#include "settings.h"

using namespace std;

class assembler {
    private:
        bitset<CPU_REG_SIZE> GetInstruction(string op, string operand1, string operand2);
        bitset<CPU_REG_SIZE> GetOperation(string instruction);
        bitset<CPU_REG_SIZE> GetOperand(string operand);
        string ParseOperation(string line);
        string ParseOperand1(string line);
        string ParseOperand2(string line);
        bool IsMemoryAddress(string operand);
        bool IsRegister(string operand);
        
    public:
        vector<bitset<CPU_REG_SIZE>> Build(vector<string> value);
};

#endif
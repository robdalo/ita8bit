#ifndef MEMORY_H
#define MEMORY_H

#include <array>
#include <bitset>
#include <format>
#include <iostream>
#include <vector>

#include "settings.h"

using namespace std;

class memory {
    private:
        array<bitset<CPU_REG_SIZE>, RAM_MEM_SIZE> _value;
        void Log(string value);
        void LogEndLine();
        void LogMemory(size_t address, bitset<CPU_REG_SIZE> value);        
    public:
        void Dump();
        array<bitset<CPU_REG_SIZE>, RAM_MEM_SIZE> Read();
        bitset<CPU_REG_SIZE> Read(bitset<CPU_REG_SIZE> address);
        void Write(bitset<CPU_REG_SIZE> address, bitset<CPU_REG_SIZE> value);
        void Write(bitset<CPU_REG_SIZE> address, vector<bitset<CPU_REG_SIZE>> value);
};

#endif
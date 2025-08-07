#ifndef FLASH_H
#define FLASH_H

#include <array>
#include <bitset>
#include <format>
#include <iostream>
#include <vector>

#include "settings.h"

using namespace std;

class flash {
    private:
        array<bitset<CPU_REG_SIZE>, FLASH_MEM_SIZE> _value;     
        void Log(string value);
        void LogEndLine();
        void LogMemory(size_t address, bitset<CPU_REG_SIZE> value);

    public:
        void Clear();
        void Dump();
	    vector<bitset<CPU_REG_SIZE>> Read();
        void Write(vector<bitset<CPU_REG_SIZE>> value);
};

#endif
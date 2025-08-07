#ifndef REGISTER_H
#define REGISTER_H

#include <bitset>

#include "settings.h"

using namespace std;

class cpu_register {
    private:
	    bitset<CPU_REG_SIZE> _value;
    public:
        void Clear(bitset<CPU_REG_SIZE> value);
        bitset<CPU_REG_SIZE> Read();
        void Set(bitset<CPU_REG_SIZE> value);
        bool Test(bitset<CPU_REG_SIZE> value);
        void Write(bitset<CPU_REG_SIZE> value);
};

#endif
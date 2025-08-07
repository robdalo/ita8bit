#include "memory.h"

void memory::Dump() {

    Log("memory...");
    
    int batch = 0;
    
    for (size_t i=0; i<_value.size(); i++) {
        
        LogMemory(i, _value[i]);

        if (++batch == 3) {
            LogEndLine();
            batch = 0;
        }
    }

    LogEndLine();
}

void memory::Log(string value) {
    cout << value << endl;
}

void memory::LogEndLine() {
    cout << endl;
}

void memory::LogMemory(size_t address, bitset<CPU_REG_SIZE> value) {
    cout << format("{:03} {} ", address, value.to_string());
}

array<bitset<CPU_REG_SIZE>, RAM_MEM_SIZE> memory::Read() {
    return _value;
}

bitset<CPU_REG_SIZE> memory::Read(bitset<CPU_REG_SIZE> address) {

    return _value[(int)(address.to_ulong())];
}

void memory::Write(bitset<CPU_REG_SIZE> address, bitset<CPU_REG_SIZE> value) {
    
    _value[(int)(address.to_ulong())] = value;
}

void memory::Write(bitset<CPU_REG_SIZE> address, vector<bitset<CPU_REG_SIZE>> values) {
    
    int i = (int)(address.to_ulong());

    for (bitset<CPU_REG_SIZE> value : values) {
        _value[i++] = value;
    }
}
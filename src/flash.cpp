#include "flash.h"

using namespace std;

void flash::Clear() {
    for (bitset<CPU_REG_SIZE> value : _value) {
        value.reset();
    }
}

void flash::Dump() {

    Log("flash...");
    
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

void flash::Log(string value) {
    cout << value << endl;
}

void flash::LogEndLine() {
    cout << endl;
}

void flash::LogMemory(size_t address, bitset<CPU_REG_SIZE> value) {
    cout << format("{:03} {} ", address, value.to_string());
}

vector<bitset<CPU_REG_SIZE>> flash::Read() {
    
    vector<bitset<CPU_REG_SIZE>> reduced;

    for (bitset<CPU_REG_SIZE> value : _value)
        reduced.push_back(value);

    return reduced;
};

void flash::Write(vector<bitset<CPU_REG_SIZE>> values) {
    for (size_t i=0; i<values.size(); i++) {
        _value[i] = values[i];
    }
};
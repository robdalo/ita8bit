#include "cpu_register.h"

void cpu_register::Clear(bitset<CPU_REG_SIZE> value) {
    _value &= ~value;
}

bitset<CPU_REG_SIZE> cpu_register::Read() {
    return _value;
}

void cpu_register::Set(bitset<CPU_REG_SIZE> value) {
    _value |= value;
}

bool cpu_register::Test(bitset<CPU_REG_SIZE> value) {
    return ((_value & value) != 0);
}

void cpu_register::Write(bitset<CPU_REG_SIZE> value) {
    _value = value;
}
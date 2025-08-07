#include "alu.h"

void alu::Add(
    bitset<CPU_REG_SIZE> value1, 
    bitset<CPU_REG_SIZE> value2,
    cpu_register& ar,
    cpu_register& cr) {

    Add(value1.to_ulong(), value2.to_ulong(), ar, cr);

    // todo - implement bitwise addition

    // bool carry = false;

    // bitset<CPU_REG_SIZE> result = Add(value1, value2, carry);

    // if (carry)
    //     cr.Set(CPU_REG_CR_OVERFLOW);

    // ar.Write(result);
}

void alu::Add(
    int value1, 
    int value2,
    cpu_register& ar,
    cpu_register& cr) {

    bitset<CPU_REG_SIZE> result;
    
    result = bitset<CPU_REG_SIZE>(value1 + value2);

    ar.Write(result);
}

bitset<CPU_REG_SIZE> alu::Add(
    bitset<CPU_REG_SIZE> value1, 
    bitset<CPU_REG_SIZE> value2,
    bool& carry) {

    bitset<CPU_REG_SIZE> result;
    
    for (int i=0; i<CPU_REG_SIZE; i++) {
        result[i] = Add(value1[i], value2[i], carry);
    }

    return result;
}

bool alu::Add(bool value1, bool value2, bool& carry) {

    // 1 bit adder with carry

    bool result =  
        (value1 & value2 & carry) |
        (value1 ^ value2 ^ carry);

    carry =
        (value1 & value2 & carry) |
        (value1 & value2) |
        (value1 & carry) |
        (value2 & carry);
        
    return result;
}

bitset<CPU_REG_SIZE> alu::And(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2) {
    return value1 & value2;
}

bool alu::And(bool value1, bool value2) {
    return value1 & value2;
}

void alu::Divide(
    bitset<CPU_REG_SIZE> value1, 
    bitset<CPU_REG_SIZE> value2,
    cpu_register& ar,
    cpu_register& cr) {

    Divide(value1.to_ulong(), value2.to_ulong(), ar, cr);

    // todo - implement bitwise division
}

void alu::Divide(
    int value1, 
    int value2,
    cpu_register& ar,
    cpu_register& cr) {

    bitset<CPU_REG_SIZE> result;

    result = bitset<CPU_REG_SIZE>((int)(value2 / value1));

    ar.Write(result);
}

void alu::Multiply(
    bitset<CPU_REG_SIZE> value1, 
    bitset<CPU_REG_SIZE> value2,
    cpu_register& ar,
    cpu_register& cr) {

    Multiply(value1.to_ulong(), value2.to_ulong(), ar, cr);

    // todo - implement bitwise multiplication
}

void alu::Multiply(
    int value1, 
    int value2,
    cpu_register& ar,
    cpu_register& cr) {

    bitset<CPU_REG_SIZE> result;

    result = bitset<CPU_REG_SIZE>(value1 * value2);

    ar.Write(result);
}

bitset<CPU_REG_SIZE> alu::Not(bitset<CPU_REG_SIZE> value) {
    return ~value;
}

bool alu::Not(bool value) {
    return !value;
}

bitset<CPU_REG_SIZE> alu::Or(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2) {
    return value1 | value2;
}

bool alu::Or(bool value1, bool value2) {
    return value1 | value2;
}

void alu::Subtract(
    bitset<CPU_REG_SIZE> value1,
    bitset<CPU_REG_SIZE> value2,
    cpu_register& ar,
    cpu_register& cr) {

    Subtract(value1.to_ulong(), value2.to_ulong(), ar, cr);

    // todo - implement bitwise subtraction
}

void alu::Subtract(
    int value1,
    int value2,
    cpu_register& ar,
    cpu_register& cr) {

    bitset<CPU_REG_SIZE> result;

    result = bitset<CPU_REG_SIZE>(value2 - value1);

    ar.Write(result);
}

bitset<CPU_REG_SIZE> alu::TwosComplement(bitset<CPU_REG_SIZE> value) {
    bool carry;
    return Add(Not(value), bitset<CPU_REG_SIZE>(1), carry);
}

bitset<CPU_REG_SIZE> alu::Xor(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2) {
    return value1 ^ value2;
}

bool alu::Xor(bool value1, bool value2) {
    return value1 ^ value2;
}
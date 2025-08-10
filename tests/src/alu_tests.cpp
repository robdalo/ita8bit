#include "alu_tests.h"

void alu_tests::Run() {
    
    cout << "testing alu..." << endl;

    Add();
    And();
    Divide();
    Multiply();
    Not();
    Or();
    Subtract();
    Xor();
}

void alu_tests::Add() {

    Add(36, 72, 108);
    Add(240, 15, 255);
    Add(240, 16, 0);
    Add(240, 17, 1);
}

void alu_tests::Add(int value1, int value2, int expected) {

    alu alu;
    cpu_register ar; cpu_register cr;

    alu.Add(bitset<CPU_REG_SIZE>(value1), bitset<CPU_REG_SIZE>(value2), ar, cr);

    int actual = (int)(ar.Read().to_ulong());

    Assert(
        "Add",
            format("AR {}", actual),
            format("AR {}", expected),
                actual == expected);
}

void alu_tests::And() {

    And(false, false, false);
    And(false, true, false);
    And(true, false, false);
    And(true, true, true);
}

void alu_tests::And(bool value1, bool value2, bool expected) {

    alu alu;
    
    bool actual = alu.And(value1, value2);

    Assert(
        "And",
            format("{}", actual),
            format("{}", expected),
                actual == expected);
}

void alu_tests::Divide() {

    Divide(5, 255, 51);
    Divide(4, 36, 9);
    Divide(1, 1, 1);
    Divide(1, 0, 0);
}

void alu_tests::Divide(int value1, int value2, int expected) {

    alu alu;
    cpu_register ar; cpu_register cr;

    alu.Divide(bitset<CPU_REG_SIZE>(value1), bitset<CPU_REG_SIZE>(value2), ar, cr);

    int actual = (int)(ar.Read().to_ulong());

    Assert(
        "Divide",
            format("AR {}", actual),
            format("AR {}", expected),
                actual == expected);
}

void alu_tests::Multiply() {

    Multiply(5, 4, 20);
    Multiply(51, 5, 255);
    Multiply(52, 5, 4);
    Multiply(1, 0, 0);
    Multiply(0, 1, 0);
}

void alu_tests::Multiply(int value1, int value2, int expected) {

    alu alu;
    cpu_register ar; cpu_register cr;

    alu.Multiply(bitset<CPU_REG_SIZE>(value1), bitset<CPU_REG_SIZE>(value2), ar, cr);

    int actual = (int)(ar.Read().to_ulong());

    Assert(
        "Multiply",
            format("AR {}", actual),
            format("AR {}", expected),
                actual == expected);
}

void alu_tests::Not() {

    Not(false, true);
    Not(true, false);
}

void alu_tests::Not(bool value, bool expected) {

    alu alu;
    
    bool actual = alu.Not(value);

    Assert(
        "Not",
            format("{}", actual),
            format("{}", expected),
                actual == expected);
}

void alu_tests::Or() {

    Or(false, false, false);
    Or(false, true, true);
    Or(true, false, true);
    Or(true, true, true);
}

void alu_tests::Or(bool value1, bool value2, bool expected) {

    alu alu;
    
    bool actual = alu.Or(value1, value2);

    Assert(
        "Or",
            format("{}", actual),
            format("{}", expected),
                actual == expected);
}

void alu_tests::Subtract() {

    Subtract(65, 255, 190);
    Subtract(16, 16, 0);
}

void alu_tests::Subtract(int value1, int value2, int expected) {

    alu alu;
    cpu_register ar; cpu_register cr;

    alu.Subtract(bitset<CPU_REG_SIZE>(value1), bitset<CPU_REG_SIZE>(value2), ar, cr);

    int actual = (int)(ar.Read().to_ulong());

    Assert(
        "Subtract",
            format("AR {}", actual),
            format("AR {}", expected),
                actual == expected);
}

void alu_tests::Xor() {

    Xor(false, false, false);
    Xor(false, true, true);
    Xor(true, false, true);
    Xor(true, true, false);
}

void alu_tests::Xor(bool value1, bool value2, bool expected) {

    alu alu;
    
    bool actual = alu.Xor(value1, value2);

    Assert(
        "Xor",
            format("{}", actual),
            format("{}", expected),
                actual == expected);
}
#ifndef ALU_TESTS_H
#define ALU_TESTS_H

#include "test_fixture.h"

using namespace std;

class alu_tests : test_fixture {
    private:
        void Add(int value1, int value2, int expected);
        void And(bool value1, bool value2, bool expected);
        void Divide(int value1, int value2, int expected);
        void Multiply(int value1, int value2, int expected);
        void Not(bool value, bool expected);
        void Or(bool value1, bool value2, bool expected);
        void Subtract(int value1, int value2, int expected);
        void Xor(bool value1, bool value2, bool expected);
    public:
        void Run() override;
        void Add();
        void And();
        void Divide();
        void Multiply();
        void Not();
        void Or();
        void Subtract();
        void Xor();
};

#endif
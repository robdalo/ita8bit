#ifndef TEST_RUNNER_H
#define TEST_RUNNER_H

#include <fstream>

#include "alu_tests.h"
#include "assembler_tests.h"
#include "cpu_tests.h"

using namespace std;

class test_runner {
    public:
        void Run();
};

#endif
#ifndef TEST_FIXTURE_H
#define TEST_FIXTURE_H

#include <format>
#include <iostream>
#include <string>

#include "../cpu.h"

using namespace std;

class test_fixture {
    protected:
        void Assert(string title, string actual, string expected, bool condition);
        void Failure(string title, string actual, string expected);
        virtual cpu GetCPU(vector<string> code);
        virtual cpu_settings GetCPUSettings();
        virtual void Run() = 0;
};

#endif
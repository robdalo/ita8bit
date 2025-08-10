#include "test_fixture.h"

void test_fixture::Assert(
    string title,
    string actual,
    string expected,
    bool condition) {

    if (condition)
        return;
        
    Failure(title, actual, expected);
}

void test_fixture::Failure(string title, string actual, string expected) {

    cout << "FAIL: " << title << endl
         << "Actual: " << actual << endl
         << "Expected: " << expected << endl;
}

cpu test_fixture::GetCPU(vector<string> code) {

    // this method returns a pre bootloaded CPU instance

    assembler assembler;
    cpu cpu(GetCPUSettings());

    // execute

    vector<bitset<CPU_REG_SIZE>> bytes = assembler.Build(code);

    cpu.WriteFlash(bytes);
    cpu.Bootloader();
    
    return cpu;
}

cpu_settings test_fixture::GetCPUSettings() {
    
    cpu_settings settings;

    settings.ClockSpeed = 100; // 100 hz, 100 cycles per second
    settings.Logging = false; // logging disabled

    return settings;
}
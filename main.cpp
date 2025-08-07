#include "tests/test_runner.h"

using namespace std;

int GetClockSpeed(int argc, char* argv[]);
cpu_settings GetCPUSettings(int argc, char* argv[]);
bool IsEnabled(string option, int argc, char* argv[]);
vector<string> ReadLoadFile(string fileName);
void Run(cpu_settings settings);
void RunTests();

int main(int argc, char* argv[]) {

    try
    {
        cout << "ita8bit" << endl;
        
        if (argc > 1 && (string)(argv[1]) == "test")
            RunTests();
        else {
            Run(GetCPUSettings(argc, argv));
        }
    }
    catch (exception* e)
    {
        cout << e->what() << endl;
    }

    return 0;
}

void Run(cpu_settings settings) {

    // read program code from load file

    vector<string> code = ReadLoadFile(settings.Load);

    // build program from code using assembler

    vector<bitset<CPU_REG_SIZE>> bytes = assembler().Build(code);

    // configure cpu

    cpu cpu(settings);

    // write new program build to flash memory

    cpu.WriteFlash(bytes);

    // initiate cpu bootloader

    cpu.Bootloader();

    // dump state to console
    
    cpu.Dump();

    // hand control to cpu

    cpu.Run();
}

void RunTests() {
    test_runner().Run();
}

int GetClockSpeed(int argc, char* argv[]) {
     
    if (argc <= 2)
        return CPU_CLOCK_SPEED;

    for (int i=2; i<argc; i++) {
        if ((string)(argv[i]) == "-clock")
            return stoi(argv[i + 1]);
    }

    return CPU_CLOCK_SPEED; 
}

cpu_settings GetCPUSettings(int argc, char* argv[]) {

    cpu_settings settings;

    settings.Binary = IsEnabled("-binary", argc, argv);
    settings.ClockSpeed = GetClockSpeed(argc, argv);
    settings.Dump = IsEnabled("-dump", argc, argv);
    settings.Load = argv[1];
    settings.Logging = true;
    settings.Registers = IsEnabled("-registers", argc, argv);

    return settings;
}

bool IsEnabled(string option, int argc, char* argv[]) {

    if (argc <= 2)
        return false;

    for (int i=2; i<argc; i++) {
        if ((string)(argv[i]) == option)
            return true;
    }

    return false;
}

vector<string> ReadLoadFile(string fileName) {

    vector<string> lines;
    ifstream file(fileName);
    string line;

    while (getline(file, line))
        lines.push_back(line);

    return lines;
}
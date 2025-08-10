#include "assembler.h"

vector<bitset<CPU_REG_SIZE>> assembler::Build(vector<string> lines) {

    vector<bitset<CPU_REG_SIZE>> value;

    for (string line : lines) {

        string operation = ParseOperation(line);
        string operand1 = ParseOperand1(line);
        string operand2 = ParseOperand2(line);

        value.push_back(GetInstruction(operation, operand1, operand2));
        value.push_back(GetOperand(operand1));
        value.push_back(GetOperand(operand2));
    }

    return value;
};

bitset<CPU_REG_SIZE> assembler::GetInstruction(
    string operation,
    string operand1,
    string operand2) {
    
    bitset<CPU_REG_SIZE> value = GetOperation(operation);

    if (value == CPU_OP_MOV || 
        value == CPU_OP_ADD || 
        value == CPU_OP_SUB ||
        value == CPU_OP_MUL || 
        value == CPU_OP_DIV ||
        value == CPU_OP_CMP)
    {
        // set mode flags for operand1

        if (IsRegister(operand1))
            value |= CPU_OP_OP1_IS_REGISTER;
        else if (IsMemoryAddress(operand1))
            value |= CPU_OP_OP1_IS_MEMORY_ADDRESS;

        // set mode flags for operand2

        if (IsRegister(operand2))
            value |= CPU_OP_OP2_IS_REGISTER;
        else if (IsMemoryAddress(operand2))
            value |= CPU_OP_OP2_IS_MEMORY_ADDRESS;
    }

    return value;
};

bitset<CPU_REG_SIZE> assembler::GetOperand(string operand) {

    // operands may not always be specified

    if (operand.empty())
        return bitset<CPU_REG_SIZE>(0);

    // cpu registers

    if (operand == "ip")
        return CPU_REG_IP;    
    else if (operand == "ir")
        return CPU_REG_IR;
    else if (operand == "o1")
        return CPU_REG_O1;
    else if (operand == "o2")
        return CPU_REG_O2;
    else if (operand == "cr")
        return CPU_REG_CR;
    else if (operand == "ar")
        return CPU_REG_AR;
    else if (operand == "r1")
        return CPU_REG_R1;
    else if (operand == "r2")
        return CPU_REG_R2;

    // memory addresses - indicated with a * suffix

    else if (operand[operand.length() - 1] == '*')
        return bitset<CPU_REG_SIZE>(stoi(operand.substr(0, operand.length() - 1)));

    // hardcoded values

    else    
        return bitset<CPU_REG_SIZE>(stoi(operand));

    return bitset<CPU_REG_SIZE>(0);
}

bitset<CPU_REG_SIZE> assembler::GetOperation(string operation) {
        
    if (operation == "mov")
        return CPU_OP_MOV;
    else if (operation == "add")
        return CPU_OP_ADD;
    else if (operation == "sub")
        return CPU_OP_SUB;
    else if (operation == "mul")
        return CPU_OP_MUL;
    else if (operation == "div")
        return CPU_OP_DIV;
    else if (operation == "cmp")
        return CPU_OP_CMP;
    else if (operation == "jmp")
        return CPU_OP_JMP;
    else if (operation == "jlt")
        return CPU_OP_JLT;
    else if (operation == "jgt")
        return CPU_OP_JGT;
    else if (operation == "jeq")
        return CPU_OP_JEQ;
    else if (operation == "jne")
        return CPU_OP_JNE;

    return bitset<CPU_REG_SIZE>(0);
};

string assembler::ParseOperation(string line) {
    return line.substr(0, 3);
};

string assembler::ParseOperand1(string line) {
    
    int first = line.find(' ');
    int last = line.find(' ', first + 1);

    return line.substr(first + 1, last - first - 1);
};

string assembler::ParseOperand2(string line) { 
    
    int first = line.find(' ');
    int second = line.find(' ', first + 1);

    if (second < first)
        return "";

    int last = line.find(' ', second + 1);

    return line.substr(second + 1, last - second);
};

bool assembler::IsMemoryAddress(string operand) {

    if (operand.empty())
        return false;    

    return operand[operand.length() - 1] == '*';
}

bool assembler::IsRegister(string operand) {

    if (operand.empty())
        return false;

    return 
        operand == "ip" ||
        operand == "ir" ||
        operand == "o1" ||
        operand == "o2" ||        
        operand == "cr" ||
        operand == "ar" ||
        operand == "r1" ||
        operand == "r2";
}
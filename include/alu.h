#ifndef ALU_H
#define ALU_H

#include <bitset>

#include "cpu_register.h"
#include "settings.h"

using namespace std;

class alu {
	private:
		bool Add(bool value1, bool value2, bool& carry);
		void Add(int value1, int value2, cpu_register& ar, cpu_register& cr);
		bitset<CPU_REG_SIZE> Add(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2, bool& carry);
		void Divide(int value1, int value2, cpu_register& ar, cpu_register& cr);		
		void Multiply(int value1, int value2, cpu_register& ar, cpu_register& cr);
		void Subtract(int value1, int value2, cpu_register& ar, cpu_register& cr);		
		bitset<CPU_REG_SIZE> TwosComplement(bitset<CPU_REG_SIZE> value);
	public:
		void Add(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2, cpu_register& ar, cpu_register& cr);
		bitset<CPU_REG_SIZE> And(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2);
		bool And(bool value1, bool value2);
		void Divide(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2, cpu_register& ar, cpu_register& cr);
		void Multiply(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2, cpu_register& ar, cpu_register& cr);
		bitset<CPU_REG_SIZE> Not(bitset<CPU_REG_SIZE> value);
		bool Not(bool value);
		bitset<CPU_REG_SIZE> Or(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2);
		bool Or(bool value1, bool value2);
		void Subtract(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2, cpu_register& ar, cpu_register& cr);
		bitset<CPU_REG_SIZE> Xor(bitset<CPU_REG_SIZE> value1, bitset<CPU_REG_SIZE> value2);
		bool Xor(bool value1, bool value2);
};

#endif
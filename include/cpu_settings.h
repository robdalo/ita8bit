#ifndef CPU_SETTINGS_H
#define CPU_SETTINGS_H

#include "settings.h"

using namespace std;

class cpu_settings {
    public:
		bool Binary = false;
		int ClockSpeed = CPU_CLOCK_SPEED;
		bool Dump = false;
		string Load = "";
		bool Logging = true;
		bool Registers = false;
};

#endif
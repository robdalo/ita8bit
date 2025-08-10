#ifndef SETTINGS_H
#define SETTINGS_H

// architecture
#define CPU_CLOCK_SPEED 4 // 4 hz = 4 cycles per second
#define CPU_REG_SIZE 8 // 8 bit
#define CPU_IP_INCREMENT 3 // increment instruction pointer by 3 bytes each cycle
#define FLASH_MEM_SIZE 128 // 128 bytes
#define RAM_MEM_SIZE 256 // 256 bytes

// cpu instructions
#define CPU_OP_MOV 0b00000001 // 00000001 = 1
#define CPU_OP_ADD 0b00000010 // 00000010 = 2
#define CPU_OP_SUB 0b00000011 // 00000011 = 3
#define CPU_OP_MUL 0b00000100 // 00000100 = 4
#define CPU_OP_DIV 0b00000101 // 00000101 = 5
#define CPU_OP_CMP 0b00000110 // 00000110 = 6
#define CPU_OP_JMP 0b00000111 // 00000111 = 7
#define CPU_OP_JLT 0b00001000 // 00001000 = 8
#define CPU_OP_JGT 0b00001001 // 00001001 = 9
#define CPU_OP_JEQ 0b00001010 // 00001010 = 10
#define CPU_OP_JNE 0b00001011 // 00001011 = 11

// cpu registers
#define CPU_REG_IP 0b00000001 // 00000001 = 1
#define CPU_REG_IR 0b00000010 // 00000010 = 2
#define CPU_REG_O1 0b00000011 // 00000101 = 3
#define CPU_REG_O2 0b00000100 // 00000110 = 4
#define CPU_REG_CR 0b00000101 // 00000011 = 5
#define CPU_REG_AR 0b00000110 // 00000100 = 6
#define CPU_REG_R1 0b00000111 // 00000111 = 7
#define CPU_REG_R2 0b00001000 // 00001000 = 8

// cpu initial addresses
#define CPU_ADD_BOOT 0b00000000 // 00000000 = 0

// cpu instruction status flags
// the first 4 bits in instruction register are used for the op code
// the last 4 bits in instruction register are used for the operand status flags
#define CPU_OP_OP1_IS_REGISTER 0b00010000 // indicates operand1 is a register
#define CPU_OP_OP2_IS_REGISTER 0b00100000 // indicates operand2 is a register
#define CPU_OP_OP1_IS_MEMORY_ADDRESS 0b01000000 // indicates operand1 is a memory address
#define CPU_OP_OP2_IS_MEMORY_ADDRESS 0b10000000 // indicates operand2 is a memory address

// condition register status flags
#define CPU_REG_CR_JUMP 0b00000001 // indicates jump instruction executed
#define CPU_REG_CR_EQUAL 0b00000010 // indicates tested values were equal
#define CPU_REG_CR_LESS_THAN 0b00000100 // indicates tested value was less than
#define CPU_REG_CR_GREATER_THAN 0b00001000 // indicates tested value was greater than
#define CPU_REG_CR_CARRY 0b00010000 // indicates arithmetic operation resulted in carry
#define CPU_REG_CR_OVERFLOW 0b00100000 // indicates arithmetic operation resulted in overflow

#endif
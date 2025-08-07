# ita8bit

## Introduction

This is a very basic 8 bit computer emulator with a MISC architecture. MISC means minimal instruction set computer and this emulator features only 11 assembly instructions.

## How to use

- Run from command line passing filename of file including your assembly code.
    - ./ita8bit test.asm
- The assembly code will be assembled into a binary using the assembler.
- The binary will be written to flash memory.
- The CPU bootloader will then run.
    - Copies the program in flash memory into random access memory.
    - Sets the instruction pointer to the default boot address of 00000000.
- Control is then handed to the CPU and your program will execute.

## Additional settings

- When running from command line, the following switches can be specified.
    - ./ita8bit <program.asm> (-binary) (-clock) (-dump) (-registers)
- (-binary)
    - Logs integers in binary format.
- (-clock)
    - Configures CPU with custom clock speed e.g. 32 hz.
- (-dump)
    - Logs flash memory, random access memory and registers following bootloading.
- (-registers)
    - Logs registers each CPU cycle.

## Machine specification

The default specification for the emulator is configured as follows.
    - CPU Clock Speed: 4 hz = 4 cycles per second
    - CPU Register Size: 8 bit
    - Flash Memory Size: 128 bytes
    - Random Access Memory Size: 256 bytes 

## Instructions

- mov src dst
    - Move values between registers and memory addresses.
- add value1 value2
    - Add integer values writing result to accumulator register.
- sub value1 value2
    - Subtract integer values writing result to accumulator register.
- mul value1 value2
    - Multiply integer values writing result to accumulator register.
- div value1 value2
    - Divide integer values writing result to accumulator register.
- cmp value1 value2
    - Compare integer values writing result to condition register.
- jmp address
    - Set instruction pointer to address.
- jlt address
    - Set instruction pointer to address if result of compare was less than.
- jgt address
    - Set instruction pointer to address if result of compare was greater than.
- jeq address
    - Set instruction pointer to address if result of compare was equal.
- jne address
    - Set instruction pointer to address if result of compare was not equal.

## Registers

    - IP (instruction pointer)
        - The memory address of the next instruction to be executed by the CPU.
    - IR (instruction register)
        - The op code and operand mode status flags of the next instruction.
            - 0000xxxx (lower digits represent op code)
            - yyyy0000 (upper digits represent operand conditions)
                - 00010000 (operand 1 is register)
                - 00100000 (operand 2 is register)
                - 01000000 (operand 1 is memory address)
                - 10000000 (operand 2 is memory address)
    - O1 (operand 1 register)
        - The first operand of the instruction in the instruction register.
    - O2 (operand2 register)
        - The second operand of the instruction in the instruction register.
    - AR (accumulator register)
        - The result of arithmetic operations such as add, sub, mul and div.
    - CR (condition register)
        - The status of operations including arithmetic, comparisons and jumps.
            - 00000001 (jump operation executed)
            - 00000010 (compare operation result was equal)
            - 00000100 (compare operation result was less than)
            - 00001000 (compare operation result was greater than)
            - 00010000 (arithmetic operation resulted in carry)
            - 00100000 (arithmetic operation resulted in overflow)
    - R1 (general purpose register 1)
        - General purpose register for use when writing programs.
    - R2 (general purpose register 2)
        - General purpose register for use when writing programs.

## Sample

A sample assembly language program is included in test.asm. This program simulates two for loops.

The first loop counts upwards from 0 to 255 before breaking. The second loop counts downwards from 255 to 0 before breaking. The program then exits.

## Backlog

- Fully bitwise ALU
- Negative number handling
- Assembler error checking

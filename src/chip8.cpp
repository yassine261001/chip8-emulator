#include "chip8.hpp"
#include <fstream>
#include <iostream>
#include <chrono>
#include <cstring>

// Chip-8 memory from 0x000 to 0x1FF reserved
    const unsigned int START_ADDRESS = 0x200;
    const unsigned int FONTSET_SIZE = 80;
    const unsigned int FONTSET_START_ADDRESS = 0x50;

    // translated into rows of 8 bit binary numbers (draws pixels)
    uint8_t fontset[FONTSET_SIZE] = {
	0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
	0x20, 0x60, 0x20, 0x20, 0x70, // 1
	0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
	0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
	0x90, 0x90, 0xF0, 0x10, 0x10, // 4
	0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
	0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
	0xF0, 0x10, 0x20, 0x40, 0x40, // 7
	0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
	0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
	0xF0, 0x90, 0xF0, 0x90, 0x90, // A
	0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
	0xF0, 0x80, 0x80, 0x80, 0xF0, // C
	0xE0, 0x90, 0x90, 0x90, 0xE0, // D
	0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
	0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

    Chip8::Chip8() 
        : randGen(std::chrono::system_clock::now().time_since_epoch().count())
        {
        pc = START_ADDRESS; // first instruction starts at 0x200

        // get rand number between 0 and 255
        randByte = std::uniform_int_distribution<uint8_t>(0, 255U);

        // load fonts into memory[4096], starting at 0x50
        for (unsigned int i = 0; i < FONTSET_SIZE; ++i) {
            memory[FONTSET_START_ADDRESS + i] = fontset[i];
        }
    }

    // load ROM into memory
    void Chip8::LoadROM(char const *filename) {
        // open file as a stream of binary and move file pointer to end
        std::ifstream file(filename, std::ios::binary | std::ios::ate);

        if (file.is_open()) {
            // get file size and allocate buffer to hold contents
            std::streampos size = file.tellg();
            char* buffer = new char[size];

            // Go back to beginning of file and fill buffer
            file.seekg(0, std::ios::beg);
            file.read(buffer, size);
            file.close();

            // load rom content into chip8 memory, start at 0x200
            for(long i = 0; i < size; ++i) {
                memory[START_ADDRESS + i] = buffer[i];
            }

            // free buffer
            delete[] buffer;
        } else {
            std::cout << "Could not open ROM: " << filename << "\n";
        }
    }

    // 34 instructions

    void Chip8::OP_00E0() {
        memset(video, 0, sizeof(video));
    }

    void Chip8::OP_00EE() {
        --sp;
        pc = stack[sp];
    }

    void Chip8::OP_1nnn() {
        uint16_t address = opcode & 0x0FFFu;
        pc = address;
    }

    void Chip8::OP_2nnn() {
        uint16_t address = opcode & 0x0FFFu;
        stack[sp] = pc;
        ++sp;
        pc = address;
    }

    void Chip8::OP_3xkk() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t byte = opcode & 0x00FFu;

        if (registers[Vx] == byte) {
            pc += 2;
        }
    }

    void Chip8::OP_4xkk() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t byte = opcode & 0x00FFu;

        if (registers[Vx] != byte) {
            pc += 2;
        }
    }

    void Chip8::OP_5xy0() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t Vy = (opcode & 0x00F0u) >> 4u;

        if (registers[Vx] == registers[Vy]) {
            pc += 2;
        }
    }

    void Chip8::OP_6xkk() {
        uint8_t byte = opcode & 0x00FFu;
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        registers[Vx] = byte;
    }

    void Chip8::OP_7xkk() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t byte = opcode & 0x0FFu;
        registers[Vx] += byte; 
    }

    void Chip8::OP_8xy0() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t Vy = (opcode & 0x00F0u) >> 4u;
        registers[Vx] = registers[Vy];
    }

    void Chip8::OP_8xy1() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t Vy = (opcode & 0x00F0u) >> 4u;

        registers[Vx] |= registers[Vy];
    }

    void Chip8::OP_8xy2() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t Vy = (opcode & 0x00F0u) >> 4u;

        registers[Vx] &= registers[Vy];
    }

    void Chip8::OP_8xy3() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t Vy = (opcode & 0x00F0u) >> 4u;

        registers[Vx] ^= registers[Vy];
    }

    void Chip8::OP_8xy4() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t Vy = (opcode & 0x00F0u) >> 4u;
        
        uint16_t sum = registers[Vx] + registers[Vy];

        if (sum > 255U) {
            registers[0xF] = 1;
        } else {
            registers[0xF] = 0;
        }

        registers[Vx] = sum & 0xFFu;
    }

    void Chip8::OP_8xy5() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t Vy = (opcode & 0x00F0u) >> 4u;
        
        if (registers[Vx] > registers[Vy]) {
            registers[0xF] = 1;
        } else {
            registers[0xF] = 0;
        }

        registers[Vx] -= registers[Vy];
    }

    void Chip8::OP_8xy6() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        registers[0xF] = registers[Vx] & 0x1u; // 0x1 bitmask in hex

        registers[Vx] /= 2;
    }

    void Chip8::OP_8xy7() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t Vy = (opcode & 0x00F0u) >> 4u;

        if (registers[Vy] > registers[Vx]) {
            registers[0xF] = 1;
        } else {
            registers[0xF] = 0;
        }

        registers[Vx] = registers[Vy] - registers[Vx];
    }

    void Chip8::OP_8xyE() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        registers[0xF] = (registers[Vx] & 0x80u) >> 7u; // 0x80 bitmask in hex

        registers[Vx] *= 2;
    }

    void Chip8::OP_9xy0() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t Vy = (opcode & 0x00F0u) >> 4u;

        if (registers[Vx] != registers[Vy]) {
            pc += 2;
        }
    }

    void Chip8::OP_Annn() {
        uint16_t address = opcode & 0x0FFFu;
        index = address;     
    }

    void Chip8::OP_Bnnn() {
        uint16_t address = opcode & 0x0FFFu;
        pc = address + registers[0];
    }

    void Chip8::OP_Cxkk() {
        uint8_t byte = opcode & 0x00FFu;
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;

        registers[Vx] = randByte(randGen) & byte;
    }

    void Chip8::OP_Dxyn() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t Vy = (opcode & 0x00F0u) >> 4u;
        uint8_t height = opcode & 0x000Fu;          // n

        // where to start drawing (wrap around if off-screen)
        uint8_t xPos = registers[Vx] % 64;
        uint8_t yPos = registers[Vy] % 32;

        registers[0xF] = 0;                          // no collision yet

        for (unsigned int row = 0; row < height; ++row) {
            uint8_t spriteByte = memory[index + row];        // one row of the picture

            for (unsigned int col = 0; col < 8; ++col) {
                uint8_t spritePixel = spriteByte & (0x80u >> col);   // is this bit 1?

                unsigned int screenIndex = (yPos + row) * 64 + (xPos + col);

                if (spritePixel) {
                    if (video[screenIndex] == 0xFFFFFFFF) {
                        registers[0xF] = 1;                  // collision
                    }
                    video[screenIndex] ^= 0xFFFFFFFF;        // flip the pixel
                }
            }
        }
    }

    void Chip8::OP_Ex9E() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;

        if (keypad[registers[Vx]]) {
            pc += 2;
        }
    }

    void Chip8::OP_ExA1() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;

        if (!(keypad[registers[Vx]])) {
            pc += 2;
        }
    }

    void Chip8::OP_Fx07() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;

        registers[Vx] = delayTimer;
    }

    void Chip8::OP_Fx0A() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;

        if (keypad[0]) {
            registers[Vx] = 0;
        } 
        else if (keypad[1]) {
            registers[Vx] = 1;
        } 
        else if (keypad[2]) {
            registers[Vx] = 2;
        }
        else if (keypad[3]) {
            registers[Vx] = 3;
        }
        else if (keypad[4]) {
            registers[Vx] = 4;
        }
        else if (keypad[5]) {
            registers[Vx] = 5;
        }
        else if (keypad[6]) {
            registers[Vx] = 6;
        }
        else if (keypad[7]) {
            registers[Vx] = 7;
        }
        else if (keypad[8]) {
            registers[Vx] = 8;
        }
        else if (keypad[9]) {
            registers[Vx] = 9;
        }
        else if (keypad[10]) {
            registers[Vx] = 10;
        }
        else if (keypad[11]) {
            registers[Vx] = 11;
        }
        else if (keypad[12]) {
            registers[Vx] = 12;
        }
        else if (keypad[13]) {
            registers[Vx] = 13;
        }
        else if (keypad[14]) {
            registers[Vx] = 14;
        }
        else if (keypad[15]) {
            registers[Vx] = 15;
        }
        else {
            pc -= 2;
        }
    }

    void Chip8::OP_Fx15() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;

        delayTimer = registers[Vx];
    }

    void Chip8::OP_Fx18() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;

        soundTimer = registers[Vx];
    }

    void Chip8::OP_Fx1E() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;

        index += registers[Vx];
    }

    void Chip8::OP_Fx29() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t digit = registers[Vx];

        index = FONTSET_START_ADDRESS + (5 * digit);
        
    }

    void Chip8::OP_Fx33() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;
        uint8_t value = registers[Vx];

        // ones digit
        memory[index + 2] = value % 10;
        value /= 10;

        // tens digit
        memory[index + 1] = value % 10;
        value /= 10;

        // hundreds digit
        memory[index] = value % 10;
    }

    void Chip8::OP_Fx55() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;

        for (uint8_t i = 0; i <= Vx; ++i) {
            memory[index + i] = registers[i];
        }
    }

    void Chip8::OP_Fx65() {
        uint8_t Vx = (opcode & 0x0F00u) >> 8u;

        for (uint8_t i = 0; i <= Vx; ++i) {
            registers[i] = memory[index + i];
        }
    }

    void Chip8::Cycle() {
        // Fetch
        opcode = (memory[pc] << 8u) | memory[pc + 1];
        pc += 2;

        // decode + execute
        Execute();
    }

    void Chip8::TickTimer() {
        if (delayTimer > 0) --delayTimer;
        if (soundTimer > 0) --soundTimer;
    }

    void Chip8::Execute() {
        switch (opcode & 0xF000u) {

            case 0x0000:
                switch (opcode & 0x00FFu) {
                    case 0xE0: OP_00E0(); break;
                    case 0xEE: OP_00EE(); break;
                }
                break;

            case 0x1000: OP_1nnn(); break;
            case 0x2000: OP_2nnn(); break;
            case 0x3000: OP_3xkk(); break;
            case 0x4000: OP_4xkk(); break;
            case 0x5000: OP_5xy0(); break;
            case 0x6000: OP_6xkk(); break;
            case 0x7000: OP_7xkk(); break;

            case 0x8000:
                switch (opcode & 0x000Fu) {
                    case 0x0: OP_8xy0(); break;
                    case 0x1: OP_8xy1(); break;
                    case 0x2: OP_8xy2(); break;
                    case 0x3: OP_8xy3(); break;
                    case 0x4: OP_8xy4(); break;
                    case 0x5: OP_8xy5(); break;
                    case 0x6: OP_8xy6(); break;
                    case 0x7: OP_8xy7(); break;
                    case 0xE: OP_8xyE(); break;
                }
                break;
    
            case 0x9000: OP_9xy0(); break;

            case 0xA000: OP_Annn(); break;
            case 0xB000: OP_Bnnn(); break;
            case 0xC000: OP_Cxkk(); break;
            case 0xD000: OP_Dxyn(); break;

            case 0xE000:
                switch (opcode & 0x00FFu) {
                    case 0x9E: OP_Ex9E(); break;
                    case 0xA1: OP_ExA1(); break;
                }
                break;

            case 0xF000:
                switch (opcode & 0x00FFu) {
                    case 0x07: OP_Fx07(); break;
                    case 0x0A: OP_Fx0A(); break;
                    case 0x15: OP_Fx15(); break;
                    case 0x18: OP_Fx18(); break;
                    case 0x1E: OP_Fx1E(); break;
                    case 0x29: OP_Fx29(); break;
                    case 0x33: OP_Fx33(); break;
                    case 0x55: OP_Fx55(); break;
                    case 0x65: OP_Fx65(); break;
                }
        }
    }
#pragma once
#include <cstdint>
#include <random>
#include <SDL.h>

class Chip8
{
public:
    Chip8();
    void LoadROM(char const *filename);

    // 34 CPU instructions
    void OP_00E0(); // CLS
    void OP_00EE(); // RET
    void OP_1nnn(); // JP addr
    void OP_2nnn(); // CALL addr
    void OP_3xkk(); // SE Vx, byte
    void OP_4xkk(); // SNE Vx, byte
    void OP_5xy0(); // SE Vx, Vy
    void OP_6xkk(); // LD Vx, byte
    void OP_7xkk(); // ADD Vx, byte
    void OP_8xy0(); // LD Vx, Vy
    void OP_8xy1(); // OR Vx, Vy
    void OP_8xy2(); // AND Vx, Vy
    void OP_8xy3(); // XOR Vx, Vy
    void OP_8xy4(); // ADD Vx, Vy
    void OP_8xy5(); // SUB Vx, Vy
    void OP_8xy6(); // SHR Vx
    void OP_8xy7(); // SUBN Vx, Vy
    void OP_8xyE(); // SHL Vx {, Vy}
    void OP_9xy0(); // SNE Vx, Vy
    void OP_Annn(); // LD I, addr
    void OP_Bnnn(); // JP V0, addr
    void OP_Cxkk(); // RND Vx, byte
    void OP_Dxyn(); // DRW Vx, Vy, nibble
    void OP_Ex9E(); // SKP Vx
    void OP_ExA1(); // SKNP Vx
    void OP_Fx07(); // LD Vx, DT
    void OP_Fx0A(); // LD Vx, K
    void OP_Fx15(); // LD DT, Vx
    void OP_Fx18(); // LD ST, Vx
    void OP_Fx1E(); // ADD I, Vx
    void OP_Fx29(); // LD F, Vx
    void OP_Fx33(); // LD B, Vx
    void OP_Fx55(); // LD[I], Vx
    void OP_Fx65(); // LD Vx, [I]

    void Cycle();   // fetch opcode from memory
    void Execute(); // decode and call the right function

    // machine state
    uint8_t registers[16]{}; // 16 8-Bit registers V0-VF
    uint8_t memory[4096]{};  // 4096KB memory 0x000-0xFFF
    uint16_t index{};
    uint16_t pc{};        // program counter
    uint16_t stack[16]{}; // stack containing addresses
    uint8_t sp{};         // stack pointer
    uint8_t delayTimer{};
    uint8_t soundTimer{};
    uint8_t keypad[16]{};
    uint32_t video[64 * 32]{}; // 64x32p screen
    uint16_t opcode;

    // rand engine
    std::default_random_engine randGen;
    std::uniform_int_distribution<uint8_t> randByte;
};

class Platform
{
public:
    Platform(char const *title, int windowWidth, int windowHeight, int textureWidth, int textureHeight)
    {
        SDL_Init(SDL_INIT_VIDEO);

        window = SDL_CreateWindow(title, 0, 0, windowWidth, windowHeight, SDL_WINDOW_SHOWN);

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

        texture = SDL_CreateTexture(
            renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, textureWidth, textureHeight);
    }

    ~Platform()
    {
        SDL_DestroyTexture(texture);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }

    void Update(void const *buffer, int pitch)
    {
        SDL_UpdateTexture(texture, nullptr, buffer, pitch);
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }

    bool ProcessInput(uint8_t *keys)
    {
        bool quit = false;

        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
            {
                quit = true;
            }
            break;

            case SDL_KEYDOWN:
            {
                switch (event.key.keysym.sym)
                {
                case SDLK_ESCAPE:
                {
                    quit = true;
                }
                break;

                case SDLK_x:
                {
                    keys[0] = 1;
                }
                break;

                case SDLK_1:
                {
                    keys[1] = 1;
                }
                break;

                case SDLK_2:
                {
                    keys[2] = 1;
                }
                break;

                case SDLK_3:
                {
                    keys[3] = 1;
                }
                break;

                case SDLK_q:
                {
                    keys[4] = 1;
                }
                break;

                case SDLK_w:
                {
                    keys[5] = 1;
                }
                break;

                case SDLK_e:
                {
                    keys[6] = 1;
                }
                break;

                case SDLK_a:
                {
                    keys[7] = 1;
                }
                break;

                case SDLK_s:
                {
                    keys[8] = 1;
                }
                break;

                case SDLK_d:
                {
                    keys[9] = 1;
                }
                break;

                case SDLK_z:
                {
                    keys[0xA] = 1;
                }
                break;

                case SDLK_c:
                {
                    keys[0xB] = 1;
                }
                break;

                case SDLK_4:
                {
                    keys[0xC] = 1;
                }
                break;

                case SDLK_r:
                {
                    keys[0xD] = 1;
                }
                break;

                case SDLK_f:
                {
                    keys[0xE] = 1;
                }
                break;

                case SDLK_v:
                {
                    keys[0xF] = 1;
                }
                break;
                }
            }
            break;

            case SDL_KEYUP:
            {
                switch (event.key.keysym.sym)
                {
                case SDLK_x:
                {
                    keys[0] = 0;
                }
                break;

                case SDLK_1:
                {
                    keys[1] = 0;
                }
                break;

                case SDLK_2:
                {
                    keys[2] = 0;
                }
                break;

                case SDLK_3:
                {
                    keys[3] = 0;
                }
                break;

                case SDLK_q:
                {
                    keys[4] = 0;
                }
                break;

                case SDLK_w:
                {
                    keys[5] = 0;
                }
                break;

                case SDLK_e:
                {
                    keys[6] = 0;
                }
                break;

                case SDLK_a:
                {
                    keys[7] = 0;
                }
                break;

                case SDLK_s:
                {
                    keys[8] = 0;
                }
                break;

                case SDLK_d:
                {
                    keys[9] = 0;
                }
                break;

                case SDLK_z:
                {
                    keys[0xA] = 0;
                }
                break;

                case SDLK_c:
                {
                    keys[0xB] = 0;
                }
                break;

                case SDLK_4:
                {
                    keys[0xC] = 0;
                }
                break;

                case SDLK_r:
                {
                    keys[0xD] = 0;
                }
                break;

                case SDLK_f:
                {
                    keys[0xE] = 0;
                }
                break;

                case SDLK_v:
                {
                    keys[0xF] = 0;
                }
                break;
                }
            }
            break;
            }
        }

        return quit;
    }

private:
    SDL_Window *window{};
    SDL_Renderer *renderer{};
    SDL_Texture *texture{};
};
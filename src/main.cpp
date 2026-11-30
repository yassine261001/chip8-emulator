#include "chip8.hpp"
#include <iostream>
#include <chrono>
#include "platform.hpp"

int main(int argc, char* argv[]) {
    
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <Scale> <CyclesPerFrame> <ROM>\n";
        std::exit(EXIT_FAILURE);
    }

    int videoScale = std::stoi(argv[1]);
    int cyclesPerFrame = std::stoi(argv[2]);
    char const* romFilename = argv[3];

    Platform platform("CHIP-8 Emulator", 64 * videoScale, 32 * videoScale, 64, 32);
    
    Chip8 chip8;
    chip8.LoadROM(romFilename);

    int videoPitch = sizeof(chip8.video[0]) * 64;

    const float frameTime = 1000.0f / 60.0f; // 60 FPS
    auto lastFrameTime = std::chrono::high_resolution_clock::now();
    bool quit = false;

    while (!quit) {
        quit = platform.ProcessInput(chip8.keypad);

        auto currentTime = std::chrono::high_resolution_clock::now();
		float dt = std::chrono::duration<float, std::chrono::milliseconds::period>(currentTime - lastFrameTime).count();

        if (dt >= frameTime) {
            lastFrameTime = currentTime;

            // run multiple instructions per frame
            for (int i = 0; i < cyclesPerFrame; ++i) {
                chip8.Cycle();

            }

            // timers tick once per frame = 60x per second
            chip8.TickTimer();

            // draw once per frame
            platform.Update(chip8.video, videoPitch);
        }
    }

    return 0;
}
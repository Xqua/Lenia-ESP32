/**
 * @file main.cpp
 * @brief Main application for Lenia on ESP32-S3 (Arduino + ESP-DSP)
 */

#include <Arduino.h>
#include <memory>

#include "Config.h"
#include "Kernel.h"
#include "LeniaCore.h"
#include "LeniaDisplay.h"
#include "LeniaPatterns.h"

using namespace Lenia;

// ESP32-S3 USB CDC handling
#if ARDUINO_USB_CDC_ON_BOOT
#define HWSerial Serial
#else
#define HWSerial Serial0
#endif

// Global objects
Kernel* g_kernel = nullptr;
LeniaCore* g_lenia = nullptr;
LeniaDisplay* g_display = nullptr;

// Pattern management
uint8_t g_current_pattern = 0;
volatile bool g_button_pressed = false;
volatile bool g_spawn_pressed = false;
const char* g_current_species_name = nullptr;

// Button pins
constexpr uint8_t BUTTON_PIN = 14;   // GPIO14 = change species
constexpr uint8_t BOOT_BUTTON = 0;   // GPIO0 = spawn random pattern

// Button ISRs
void IRAM_ATTR buttonISR() {
    static uint32_t last_press = 0;
    uint32_t now = millis();

    // Debounce: 200ms
    if (now - last_press > 200) {
        g_button_pressed = true;
        last_press = now;
    }
}

void IRAM_ATTR bootButtonISR() {
    static uint32_t last_press = 0;
    uint32_t now = millis();

    // Debounce: 200ms
    if (now - last_press > 200) {
        g_spawn_pressed = true;
        last_press = now;
    }
}

void loadPattern(uint8_t pattern_index) {
    pattern_index = pattern_index % Catalog::PATTERN_COUNT;
    const Pattern& pattern = Catalog::ALL_PATTERNS[pattern_index];

    HWSerial.printf("\n>>> Loading pattern: %s <<<\n", pattern.name);
    HWSerial.printf("    %s\n", pattern.description);
    HWSerial.printf("    R=%d, μ=%.3f, σ=%.4f\n\n",
                    pattern.radius, pattern.mu, pattern.sigma);

    // Delete old objects
    if (g_lenia) delete g_lenia;
    if (g_kernel) delete g_kernel;

    // Create new kernel with pattern parameters
    g_kernel = new Kernel(pattern.radius, Kernel::Type::BUMP4);

    // Create new Lenia with pattern-specific parameters
    std::shared_ptr<Kernel> kernel_ptr(g_kernel, [](Kernel*){});
    g_lenia = new LeniaCore(kernel_ptr, pattern.mu, pattern.sigma);

    // Initialize with RLE pattern if available
    g_lenia->initialize(pattern.rle);

    g_current_pattern = pattern_index;
    g_current_species_name = pattern.name;
}

void setup() {
    HWSerial.begin(115200);
    delay(3000);  // Wait for USB CDC

    // Initialize random seed using hardware noise
    randomSeed(analogRead(0) + micros());

    // Setup buttons with interrupts
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    pinMode(BOOT_BUTTON, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), buttonISR, FALLING);
    attachInterrupt(digitalPinToInterrupt(BOOT_BUTTON), bootButtonISR, FALLING);

    HWSerial.println("\n\n");
    HWSerial.println("╔════════════════════════════════════╗");
    HWSerial.println("║   Lenia - ESP32-S3 + ESP-DSP      ║");
    HWSerial.println("║   Continuous Cellular Automaton   ║");
    HWSerial.println("╚════════════════════════════════════╝");
    HWSerial.println();

    HWSerial.printf("Chip: %s\n", ESP.getChipModel());
    HWSerial.printf("CPU: %d MHz\n", ESP.getCpuFreqMHz());
    HWSerial.printf("Free Heap: %d bytes\n", ESP.getFreeHeap());
    HWSerial.println();

    HWSerial.println("Initializing display (LILYGO T-Display-S3 pins)...");
    g_display = new LeniaDisplay();
    if (!g_display || !g_display->begin()) {
        HWSerial.println("ERROR: Display initialization failed!");
        while (true) delay(1000);
    }
    g_display->setPalette(LeniaDisplay::Palette::VIRIDIS);
    g_display->clear();
    HWSerial.println("Display ready!");

    // Load random pattern from catalog
    HWSerial.printf("Pattern catalog loaded: %d patterns available\n", Catalog::PATTERN_COUNT);
    HWSerial.println("GPIO14: Change species | GPIO0 (BOOT): Spawn random creature!\n");
    loadPattern(random(0, Catalog::PATTERN_COUNT));

    HWSerial.println("\n✓ Initialization complete!");
    HWSerial.printf("Grid: %dx%d (%d cells)\n", GRID_WIDTH, GRID_HEIGHT, GRID_SIZE);
    HWSerial.printf("Initial mass: %.2f\n", g_lenia->getMass());
    HWSerial.printf("Free Heap: %d bytes\n\n", ESP.getFreeHeap());
    HWSerial.println("Starting simulation...\n");
}

void loop() {
    static uint32_t last_print = 0;
    static uint32_t frame_count = 0;

    // Check for button press - select random pattern
    if (g_button_pressed) {
        g_button_pressed = false;

        // Generate random pattern index (avoid repeating current pattern)
        uint8_t next_pattern;
        if (Catalog::PATTERN_COUNT > 1) {
            do {
                next_pattern = random(0, Catalog::PATTERN_COUNT);
            } while (next_pattern == g_current_pattern);
        } else {
            next_pattern = 0;
        }

        loadPattern(next_pattern);
        frame_count = 0;  // Reset frame counter
    }

    // Check for boot button press - spawn random RLE with rotation
    if (g_spawn_pressed) {
        g_spawn_pressed = false;

        // Pick random pattern
        uint8_t rand_pattern = random(0, Catalog::PATTERN_COUNT);
        const Pattern& pattern = Catalog::ALL_PATTERNS[rand_pattern];

        // Random rotation (0, 90, 180, 270)
        uint16_t rotations[] = {0, 90, 180, 270};
        uint16_t rotation = rotations[random(0, 4)];

        HWSerial.printf("Spawning %s with %d° rotation\n", pattern.name, rotation);

        // Spawn pattern with rotation
        if (g_lenia && pattern.rle) {
            g_lenia->spawnPattern(pattern.rle, rotation);
        }
    }

    uint32_t start = micros();
    g_lenia->step();
    uint32_t compute_time = micros() - start;

    // Render to display
    uint32_t render_start = micros();
    if (g_display) g_display->render(*g_lenia, g_current_species_name);
    uint32_t render_time = micros() - render_start;

    frame_count++;

    // Print stats every 2 seconds
    if (millis() - last_print >= 2000) {
        HWSerial.println("=== Stats ===");
        HWSerial.printf("Gen: %u\n", g_lenia->getGeneration());
        HWSerial.printf("Time: %.2f\n", g_lenia->getTime());
        HWSerial.printf("Mass: %.2f\n", g_lenia->getMass());
        HWSerial.printf("Compute: %u us (%.2f ms)\n", compute_time, compute_time / 1000.0f);
        HWSerial.printf("Frames: %u\n", frame_count);
        HWSerial.printf("Heap: %d bytes\n", ESP.getFreeHeap());
        HWSerial.println();

        last_print = millis();
    }

    delayMicroseconds(100);
}

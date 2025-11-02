/**
 * @file Config.h
 * @brief Configuration constants for Lenia simulation
 * @author ESP32 Port
 */

#pragma once

#include <cstdint>
#include <cstddef>

namespace Lenia {

// =============================================================================
// Grid Configuration
// =============================================================================

constexpr uint16_t GRID_WIDTH = 128;   // Landscape orientation!
constexpr uint16_t GRID_HEIGHT = 64;   // 128×64 matches display landscape
constexpr uint16_t GRID_SIZE = GRID_WIDTH * GRID_HEIGHT;

// =============================================================================
// Display Configuration
// =============================================================================

constexpr uint16_t DISPLAY_WIDTH = 320;   // Landscape: 320 wide
constexpr uint16_t DISPLAY_HEIGHT = 170;  // Landscape: 170 tall

// Calculate optimal non-uniform scaling to fill screen
// Grid is 128x64, Display is 320x170
constexpr uint8_t SCALE_X = 2;  // 128 * 2 = 256 (leaves 64px margin)
constexpr uint8_t SCALE_Y = 2;  // 64 * 2 = 128 (leaves 42px margin)

// Center the display by calculating offsets
constexpr int16_t OFFSET_X = (DISPLAY_WIDTH - GRID_WIDTH * SCALE_X) / 2;   // Centers horizontally
constexpr int16_t OFFSET_Y = (DISPLAY_HEIGHT - GRID_HEIGHT * SCALE_Y) / 2;  // Centers vertically

// Color mapping (16-bit RGB565)
constexpr uint16_t COLOR_DEAD = 0x0000;      // Black
constexpr uint16_t COLOR_ALIVE = 0xFFFF;     // White
constexpr uint16_t COLOR_PALETTE_SIZE = 256;

// =============================================================================
// Lenia Parameters
// =============================================================================

namespace Params {
    // Kernel parameters (matching official Lenia patterns)
    constexpr uint8_t RADIUS = 13;               // R: kernel radius (official Lenia R=13)
    constexpr uint8_t KERNEL_SIZE = RADIUS * 2 + 1;
    constexpr float BETA = 3.0f;                 // Kernel shape parameter

    // Growth function parameters (will be overridden by pattern selection)
    constexpr float MU = 0.15f;                  // μ: growth center (default)
    constexpr float SIGMA = 0.017f;              // σ: growth width (default)

    // Time step
    constexpr uint8_t TIME_STEPS = 10;           // T: steps per generation
    constexpr float DT = 1.0f / TIME_STEPS;      // dt: delta time

    // Cell value range (fixed point: 0-255 maps to 0.0-1.0)
    constexpr uint8_t CELL_MIN = 0;
    constexpr uint8_t CELL_MAX = 255;
    constexpr float CELL_SCALE = 1.0f / CELL_MAX;
}

// =============================================================================
// Optimization Configuration
// =============================================================================

// Use lookup tables for transcendental functions
constexpr uint16_t LUT_SIZE = 256;
constexpr bool USE_SEPARABLE_CONVOLUTION = true;

// Performance monitoring
constexpr bool ENABLE_FPS_COUNTER = true;
constexpr uint16_t FPS_UPDATE_INTERVAL_MS = 1000;

// =============================================================================
// Memory Layout
// =============================================================================

// Buffer sizes
constexpr size_t CELL_BUFFER_SIZE = GRID_SIZE;
constexpr size_t KERNEL_BUFFER_SIZE = Params::KERNEL_SIZE * Params::KERNEL_SIZE;
constexpr size_t LUT_BUFFER_SIZE = LUT_SIZE;

// =============================================================================
// Initial Conditions
// =============================================================================

namespace Patterns {
    // Simple glider pattern (Orbium) center coordinates
    constexpr uint8_t GLIDER_SIZE = 15;

    // Pattern: Orbium (from Lenia catalog)
    // Will be defined in implementation
}

} // namespace Lenia

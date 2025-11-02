/**
 * @file LeniaCore.h
 * @brief Core Lenia simulation engine
 * @details High-performance cellular automaton with continuous space/time/states
 */

#pragma once

#include "Config.h"
#include "Kernel.h"
#include <memory>
#include <cstdint>

namespace Lenia {

/**
 * @class LeniaCore
 * @brief Main simulation engine for Lenia cellular automaton
 *
 * Implements the Lenia update rule:
 * 1. Convolve cells with kernel -> potential
 * 2. Apply growth function: g(U) = 2*exp(-(U-μ)²/(2σ²)) - 1
 * 3. Update: A_new = clip(A + dt*g(U), 0, 1)
 *
 * Optimizations:
 * - Fixed-point arithmetic (uint8_t: 0-255)
 * - Separable convolution (row then column)
 * - Lookup tables for growth function
 * - Double buffering (pointer swap)
 * - ESP-DSP optimized convolution
 */
class LeniaCore {
public:
    /**
     * @brief Construct Lenia simulation
     * @param kernel Precomputed convolution kernel
     * @param mu Growth center parameter
     * @param sigma Growth width parameter
     */
    explicit LeniaCore(std::shared_ptr<Kernel> kernel, float mu = Params::MU, float sigma = Params::SIGMA);

    /**
     * @brief Destructor
     */
    ~LeniaCore();

    /**
     * @brief Initialize with pattern
     * @param rle Optional RLE string for initial pattern
     */
    void initialize(const char* rle = nullptr);

    /**
     * @brief Reset to initial state
     */
    void reset();

    /**
     * @brief Execute one simulation step
     */
    void step();

    /**
     * @brief Execute multiple simulation steps
     * @param steps Number of steps to execute
     */
    void update(uint8_t steps = 1);

    /**
     * @brief Get current cell state (read-only)
     * @return Pointer to cell buffer
     */
    inline const uint8_t* getCells() const { return cells_; }

    /**
     * @brief Get cell value at position
     * @param x X coordinate
     * @param y Y coordinate
     * @return Cell value [0, 255]
     */
    inline uint8_t getCell(uint16_t x, uint16_t y) const {
        return cells_[y * GRID_WIDTH + x];
    }

    /**
     * @brief Set cell value at position
     * @param x X coordinate
     * @param y Y coordinate
     * @param value Cell value [0, 255]
     */
    inline void setCell(uint16_t x, uint16_t y, uint8_t value) {
        cells_[y * GRID_WIDTH + x] = value;
    }

    /**
     * @brief Get current generation count
     */
    inline uint32_t getGeneration() const { return generation_; }

    /**
     * @brief Get simulation time
     */
    inline float getTime() const { return time_; }

    /**
     * @brief Get total mass (sum of all cells)
     */
    float getMass() const;

    /**
     * @brief Load Orbium glider pattern
     */
    void loadOrbiumPattern();

    /**
     * @brief Spawn RLE pattern at random location with random rotation
     * @param rle RLE string
     * @param rotation Rotation in degrees (0, 90, 180, 270)
     */
    void spawnPattern(const char* rle, uint16_t rotation);

private:
    /**
     * @brief Compute convolution using FFT (cells * kernel -> potential)
     * Much faster: O(n²log n) vs O(n²k²)
     */
    void convolve();

    /**
     * @brief Initialize FFT lookup tables and kernel FFT
     */
    void initFFT();

    /**
     * @brief Apply growth function to potential
     * @param potential Input potential value [0.0, 1.0]
     * @return Growth value [-1.0, 1.0]
     */
    inline float growthFunction(float potential) const {
        return growth_lut_[static_cast<uint8_t>(potential * 255.0f)];
    }

    /**
     * @brief Update cells with growth
     */
    void updateCells();

    /**
     * @brief Initialize lookup table for growth function
     */
    void initGrowthLUT();

    // Core buffers
    uint8_t* cells_;              // Current cell state [0-255]
    float* potential_;            // Convolution result [0.0-1.0]
    float* temp_buffer_;          // Temporary buffer

    // FFT buffers (complex: real + imag interleaved)
    float* cells_fft_;            // FFT of cells [n²×2]
    float* kernel_fft_;           // Pre-computed FFT of kernel [n²×2]
    float* fft_scratch_;          // Scratch buffer for FFT

    // FFT configuration
    void* fft_table_;             // FFT twiddle factors

    // Lookup tables
    float growth_lut_[LUT_SIZE];  // Growth function LUT

    // Kernel reference
    std::shared_ptr<Kernel> kernel_;

    // Simulation state
    uint32_t generation_;
    float time_;

    // Parameters (configurable)
    float mu_;
    float sigma_;
    static constexpr float DT = Params::DT;
};

} // namespace Lenia

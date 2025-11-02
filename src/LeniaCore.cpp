/**
 * @file LeniaCore.cpp
 * @brief Implementation of Lenia simulation engine
 */

#include "LeniaCore.h"
#include "RLE.h"
#include <Arduino.h>
#include <cstring>
#include <cmath>

// ESP-DSP for hardware-accelerated operations
#include "esp_dsp.h"

// ESP-DSP FFT functions
#include "dsps_fft2r.h"

namespace Lenia {

// FFT size must be power of 2 (width and height can differ!)
static_assert((GRID_WIDTH & (GRID_WIDTH - 1)) == 0, "Grid width must be power of 2 for FFT");
static_assert((GRID_HEIGHT & (GRID_HEIGHT - 1)) == 0, "Grid height must be power of 2 for FFT");

LeniaCore::LeniaCore(std::shared_ptr<Kernel> kernel, float mu, float sigma)
    : kernel_(kernel)
    , cells_(nullptr)
    , potential_(nullptr)
    , temp_buffer_(nullptr)
    , cells_fft_(nullptr)
    , kernel_fft_(nullptr)
    , fft_scratch_(nullptr)
    , fft_table_(nullptr)
    , generation_(0)
    , time_(0.0f)
    , mu_(mu)
    , sigma_(sigma)
{
    if (!kernel_) {
        Serial.println("ERROR: Kernel is null!");
        return;
    }

    const size_t fft_complex_size = GRID_SIZE * 2;  // Complex: real + imag

    Serial.printf("Allocating FFT buffers (grid=%dx%d)...\n", GRID_WIDTH, GRID_HEIGHT);
    Serial.printf("Free heap before: %d bytes\n", ESP.getFreeHeap());

    // Allocate core buffers
    cells_ = static_cast<uint8_t*>(malloc(GRID_SIZE));
    potential_ = static_cast<float*>(malloc(GRID_SIZE * sizeof(float)));
    temp_buffer_ = static_cast<float*>(malloc(GRID_SIZE * sizeof(float)));

    // Allocate FFT buffers
    cells_fft_ = static_cast<float*>(malloc(fft_complex_size * sizeof(float)));
    kernel_fft_ = static_cast<float*>(malloc(fft_complex_size * sizeof(float)));
    fft_scratch_ = static_cast<float*>(malloc(fft_complex_size * sizeof(float)));

    if (!cells_ || !potential_ || !temp_buffer_ ||
        !cells_fft_ || !kernel_fft_ || !fft_scratch_) {
        Serial.println("ERROR: Failed to allocate buffers!");
        return;
    }

    Serial.printf("Buffers allocated, Free heap: %d bytes\n", ESP.getFreeHeap());

    // Initialize FFT
    initFFT();

    // Initialize lookup table
    initGrowthLUT();

    // Clear buffers
    memset(cells_, 0, GRID_SIZE);
    memset(potential_, 0, GRID_SIZE * sizeof(float));

    Serial.printf("LeniaCore initialized: %dx%d grid\n", GRID_WIDTH, GRID_HEIGHT);
}

LeniaCore::~LeniaCore() {
    if (cells_) free(cells_);
    if (potential_) free(potential_);
    if (temp_buffer_) free(temp_buffer_);
    if (cells_fft_) free(cells_fft_);
    if (kernel_fft_) free(kernel_fft_);
    if (fft_scratch_) free(fft_scratch_);

    // Deinit FFT tables
    dsps_fft2r_deinit_fc32();
}

void LeniaCore::initialize(const char* rle) {
    reset();

    if (rle) {
        // Decode RLE string to cells
        Serial.println("Decoding RLE pattern...");
        if (decodeRLE(rle, cells_, GRID_WIDTH, GRID_HEIGHT)) {
            Serial.printf("RLE decoded successfully, mass=%.2f\n", getMass());
        } else {
            Serial.println("RLE decode failed, using fallback pattern");
            loadOrbiumPattern();
        }
    } else {
        // Load fallback pattern
        Serial.println("No RLE provided, using fallback pattern");
        loadOrbiumPattern();
    }
}

void LeniaCore::reset() {
    memset(cells_, 0, GRID_SIZE);
    memset(potential_, 0, GRID_SIZE * sizeof(float));
    generation_ = 0;
    time_ = 0.0f;
}

void LeniaCore::step() {
    // 1. Convolve cells with kernel -> potential
    convolve();

    // Debug: Check center and max potential on first few steps
    if (generation_ < 3) {
        uint16_t center_idx = (GRID_HEIGHT / 2) * GRID_WIDTH + (GRID_WIDTH / 2);

        // Find max potential
        float max_pot = 0.0f;
        uint16_t max_idx = 0;
        for (uint16_t i = 0; i < GRID_SIZE; ++i) {
            if (potential_[i] > max_pot) {
                max_pot = potential_[i];
                max_idx = i;
            }
        }

        Serial.printf("  [Gen %u] Center: cell=%u, pot=%.4f, growth=%.4f | Max pot=%.4f at cell=%u\n",
                      generation_, cells_[center_idx], potential_[center_idx],
                      growthFunction(potential_[center_idx]), max_pot, cells_[max_idx]);
    }

    // 2. Update cells using growth function
    updateCells();

    // Update state
    ++generation_;
    time_ += DT;
}

void LeniaCore::update(uint8_t steps) {
    for (uint8_t i = 0; i < steps; ++i) {
        step();
    }
}

// convolve() and initFFT() now in LeniaCore_FFT.cpp

void LeniaCore::updateCells() {
    // Growth function already has *0.1 scaling baked into LUT
    // So just: A_new = clip(A + dt * growth, 0, 1)

    for (uint16_t i = 0; i < GRID_SIZE; ++i) {
        // Get growth value from LUT (already scaled by 0.1)
        float growth = growthFunction(potential_[i]);

        // Update cell: A_new = clip(A + dt * growth, 0, 1)
        float cell_value = cells_[i] * Params::CELL_SCALE;
        cell_value += DT * growth;

        // Clip to [0, 1] and convert back to uint8_t
        if (cell_value < 0.0f) cell_value = 0.0f;
        if (cell_value > 1.0f) cell_value = 1.0f;

        cells_[i] = static_cast<uint8_t>(cell_value * Params::CELL_MAX);
    }
}

void LeniaCore::initGrowthLUT() {
    // Pre-compute growth function: g(U) = 2*exp(-(U-μ)²/(2σ²)) - 1
    // NO scaling - running at full speed
    const float inv_2sigma_sq = 1.0f / (2.0f * sigma_ * sigma_);

    for (uint16_t i = 0; i < LUT_SIZE; ++i) {
        float u = i / 255.0f;  // Normalized potential [0, 1]
        float diff = u - mu_;
        growth_lut_[i] = 2.0f * std::exp(-diff * diff * inv_2sigma_sq) - 1.0f;
    }

    Serial.printf("Growth LUT initialized (μ=%.3f, σ=%.4f)\n", mu_, sigma_);
}

float LeniaCore::getMass() const {
    uint32_t sum = 0;
    for (uint16_t i = 0; i < GRID_SIZE; ++i) {
        sum += cells_[i];
    }
    return sum * Params::CELL_SCALE;
}

void LeniaCore::loadOrbiumPattern() {
    // For now, create a simple test pattern
    // TODO: Implement proper RLE decoding for exact patterns
    const uint16_t center_x = GRID_WIDTH / 2;
    const uint16_t center_y = GRID_HEIGHT / 2;

    uint32_t cells_set = 0;

    // Create a simple smoothed blob
    // This is a generic pattern that should at least show some activity
    const float radius = 6.0f;
    const float sigma = 2.5f;

    for (int8_t dy = -12; dy <= 12; ++dy) {
        for (int8_t dx = -12; dx <= 12; ++dx) {
            float dist = std::sqrt(dx * dx + dy * dy);

            if (dist <= 12.0f) {
                // Gaussian blob with smooth edges
                float value_f = 255.0f * std::exp(-(dist * dist) / (2.0f * sigma * sigma));

                uint8_t value = static_cast<uint8_t>(value_f);

                uint16_t x = center_x + dx;
                uint16_t y = center_y + dy;
                if (x < GRID_WIDTH && y < GRID_HEIGHT && value > 5) {
                    setCell(x, y, value);
                    cells_set++;
                }
            }
        }
    }

    float initial_mass = getMass();
    Serial.printf("Test pattern loaded: %u cells, mass=%.2f, mu=%.3f, sigma=%.4f\n",
                  cells_set, initial_mass, mu_, sigma_);
    Serial.println("NOTE: Using generic blob - real patterns need RLE decoding!");
}

void LeniaCore::spawnPattern(const char* rle, uint16_t rotation) {
    if (!rle) return;

    // Decode RLE into temporary buffer
    uint8_t* temp = new uint8_t[GRID_SIZE];
    if (!temp) return;
    memset(temp, 0, GRID_SIZE);

    if (!decodeRLE(rle, temp, GRID_WIDTH, GRID_HEIGHT)) {
        delete[] temp;
        return;
    }

    // Find bounding box of decoded pattern
    uint16_t min_x = GRID_WIDTH, max_x = 0, min_y = GRID_HEIGHT, max_y = 0;
    for (uint16_t y = 0; y < GRID_HEIGHT; y++) {
        for (uint16_t x = 0; x < GRID_WIDTH; x++) {
            if (temp[y * GRID_WIDTH + x] > 0) {
                if (x < min_x) min_x = x;
                if (x > max_x) max_x = x;
                if (y < min_y) min_y = y;
                if (y > max_y) max_y = y;
            }
        }
    }

    if (min_x > max_x || min_y > max_y) {
        delete[] temp;
        return;
    }

    uint16_t pattern_w = max_x - min_x + 1;
    uint16_t pattern_h = max_y - min_y + 1;

    // Choose random position (ensure pattern fits after rotation)
    uint16_t spawn_w = (rotation == 90 || rotation == 270) ? pattern_h : pattern_w;
    uint16_t spawn_h = (rotation == 90 || rotation == 270) ? pattern_w : pattern_h;

    uint16_t rand_x = random(0, GRID_WIDTH - spawn_w);
    uint16_t rand_y = random(0, GRID_HEIGHT - spawn_h);

    Serial.printf("Spawning at (%d,%d), rot=%d°, size=%dx%d\n",
                  rand_x, rand_y, rotation, spawn_w, spawn_h);

    // Add pattern to grid with rotation
    for (uint16_t py = min_y; py <= max_y; py++) {
        for (uint16_t px = min_x; px <= max_x; px++) {
            uint8_t value = temp[py * GRID_WIDTH + px];
            if (value > 0) {
                // Calculate position relative to pattern origin
                int16_t dx = px - min_x;
                int16_t dy = py - min_y;
                int16_t rx, ry;

                // Apply rotation
                switch (rotation) {
                    case 90:
                        rx = pattern_h - dy - 1;
                        ry = dx;
                        break;
                    case 180:
                        rx = pattern_w - dx - 1;
                        ry = pattern_h - dy - 1;
                        break;
                    case 270:
                        rx = dy;
                        ry = pattern_w - dx - 1;
                        break;
                    default: // 0
                        rx = dx;
                        ry = dy;
                        break;
                }

                // Place on grid at random position
                uint16_t grid_x = rand_x + rx;
                uint16_t grid_y = rand_y + ry;
                if (grid_x < GRID_WIDTH && grid_y < GRID_HEIGHT) {
                    // Add to existing cells (don't replace)
                    uint16_t combined = cells_[grid_y * GRID_WIDTH + grid_x] + value;
                    cells_[grid_y * GRID_WIDTH + grid_x] = (combined > 255) ? 255 : combined;
                }
            }
        }
    }

    delete[] temp;
    Serial.printf("Pattern spawned! Mass=%.2f\n", getMass());
}

} // namespace Lenia

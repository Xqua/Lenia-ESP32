/**
 * @file LeniaDisplay.h
 * @brief Display manager for Lenia visualization
 * @details Handles TFT display output with color mapping and scaling
 */

#pragma once

#include "Config.h"
#include "LeniaCore.h"
#include <TFT_eSPI.h>
#include <memory>

namespace Lenia {

/**
 * @class LeniaDisplay
 * @brief Manages display output for Lenia simulation
 *
 * Features:
 * - Color mapping with smooth gradients
 * - Efficient scaling from grid to display
 * - FPS counter
 * - DMA acceleration where available
 */
class LeniaDisplay {
public:
    /**
     * @brief Color palette types
     */
    enum class Palette {
        GRAYSCALE,    // Black to white
        VIRIDIS,      // Perceptually uniform colormap
        PLASMA,       // High contrast colormap
        FIRE,         // Black -> Red -> Yellow -> White
        OCEAN         // Deep blue to cyan
    };

    /**
     * @brief Construct display manager
     */
    LeniaDisplay();

    /**
     * @brief Initialize display hardware
     * @return true if successful
     */
    bool begin();

    /**
     * @brief Render Lenia state to display
     * @param core Lenia simulation core
     * @param species_name Optional species name to display
     */
    void render(const LeniaCore& core, const char* species_name = nullptr);

    /**
     * @brief Clear display
     */
    void clear();

    /**
     * @brief Set color palette
     * @param palette Palette type
     */
    void setPalette(Palette palette);

    /**
     * @brief Toggle FPS counter
     * @param enable Enable/disable FPS display
     */
    inline void setShowFPS(bool enable) { show_fps_ = enable; }

    /**
     * @brief Get current FPS
     */
    inline float getFPS() const { return fps_; };

private:
    /**
     * @brief Initialize color palette
     */
    void initPalette();

    /**
     * @brief Map cell value to color
     * @param value Cell value [0-255]
     * @return RGB565 color
     */
    inline uint16_t mapColor(uint8_t value) const {
        return palette_[value];
    }

    /**
     * @brief Update FPS counter
     */
    void updateFPS();

    /**
     * @brief Create RGB565 color
     */
    static inline uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
        return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
    }

    TFT_eSPI* tft_;  // Use pointer to avoid static init issues
    uint16_t palette_[COLOR_PALETTE_SIZE];
    Palette current_palette_;

    // FPS tracking
    bool show_fps_;
    float fps_;
    uint32_t frame_count_;
    uint32_t last_fps_update_;

    // Display orientation
    uint8_t rotation_;
};

} // namespace Lenia

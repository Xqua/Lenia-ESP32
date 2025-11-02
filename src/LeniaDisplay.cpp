/**
 * @file LeniaDisplay.cpp
 * @brief Implementation of display manager
 */

#include "LeniaDisplay.h"
#include <Arduino.h>

namespace Lenia {

LeniaDisplay::LeniaDisplay()
    : tft_(nullptr)
    , current_palette_(Palette::VIRIDIS)
    , show_fps_(ENABLE_FPS_COUNTER)
    , fps_(0.0f)
    , frame_count_(0)
    , last_fps_update_(0)
    , rotation_(1)  // Landscape mode
{
    initPalette();
}

bool LeniaDisplay::begin() {
    // Create TFT object here, not in constructor
    tft_ = new TFT_eSPI();
    if (!tft_) {
        Serial.println("ERROR: Failed to create TFT object!");
        return false;
    }

    tft_->init();
    tft_->setRotation(rotation_);
    tft_->fillScreen(TFT_BLACK);

    Serial.printf("Display initialized: %dx%d\n",
                  tft_->width(), tft_->height());

    return true;
}

void LeniaDisplay::render(const LeniaCore& core, const char* species_name) {
    const uint8_t* cells = core.getCells();

    // Render grid with scaling and centering offsets
    for (uint16_t gy = 0; gy < GRID_HEIGHT; ++gy) {
        for (uint16_t gx = 0; gx < GRID_WIDTH; ++gx) {
            uint8_t value = cells[gy * GRID_WIDTH + gx];
            uint16_t color = mapColor(value);

            // Scale to display with centering offsets
            uint16_t dx = OFFSET_X + gx * SCALE_X;
            uint16_t dy = OFFSET_Y + gy * SCALE_Y;

            // Draw scaled pixel block
            if (SCALE_X == 1 && SCALE_Y == 1) {
                tft_->drawPixel(dx, dy, color);
            } else if (SCALE_X == 2 && SCALE_Y == 2) {
                // Optimized 2x2 block
                tft_->fillRect(dx, dy, 2, 2, color);
            } else {
                // General case for non-uniform or larger scaling
                tft_->fillRect(dx, dy, SCALE_X, SCALE_Y, color);
            }
        }
    }

    // Render bottom bar with species name and FPS
    const uint16_t text_y = DISPLAY_HEIGHT - 12;

    // Draw semi-transparent background bar
    tft_->fillRect(0, text_y - 2, DISPLAY_WIDTH, 14, TFT_BLACK);

    tft_->setTextColor(TFT_WHITE, TFT_BLACK);
    tft_->setTextSize(1);

    // Draw species name at bottom left
    if (species_name) {
        tft_->setCursor(4, text_y);
        tft_->print(species_name);
    }

    // Draw FPS at bottom right
    if (show_fps_) {
        char fps_text[16];
        snprintf(fps_text, sizeof(fps_text), "%.1f fps", fps_);

        // Calculate text width (approximate: 6 pixels per character for size 1)
        int text_width = strlen(fps_text) * 6;
        tft_->setCursor(DISPLAY_WIDTH - text_width - 4, text_y);
        tft_->print(fps_text);
    }

    updateFPS();
}

void LeniaDisplay::clear() {
    tft_->fillScreen(TFT_BLACK);
}

void LeniaDisplay::setPalette(Palette palette) {
    current_palette_ = palette;
    initPalette();
}

void LeniaDisplay::initPalette() {
    switch (current_palette_) {
        case Palette::GRAYSCALE:
            for (uint16_t i = 0; i < COLOR_PALETTE_SIZE; ++i) {
                uint8_t v = i;
                palette_[i] = rgb565(v, v, v);
            }
            break;

        case Palette::VIRIDIS:
            // Viridis colormap approximation
            for (uint16_t i = 0; i < COLOR_PALETTE_SIZE; ++i) {
                float t = i / 255.0f;
                uint8_t r = static_cast<uint8_t>(255 * (0.267 + 0.005 * t + 2.817 * t * t - 5.108 * t * t * t + 2.545 * t * t * t * t));
                uint8_t g = static_cast<uint8_t>(255 * (0.005 + 1.404 * t - 2.799 * t * t + 3.183 * t * t * t - 1.093 * t * t * t * t));
                uint8_t b = static_cast<uint8_t>(255 * (0.329 + 2.040 * t - 5.184 * t * t + 4.645 * t * t * t - 1.513 * t * t * t * t));
                palette_[i] = rgb565(r, g, b);
            }
            break;

        case Palette::PLASMA:
            // Plasma colormap approximation
            for (uint16_t i = 0; i < COLOR_PALETTE_SIZE; ++i) {
                float t = i / 255.0f;
                uint8_t r = static_cast<uint8_t>(255 * (0.050 + 2.426 * t - 5.138 * t * t + 3.932 * t * t * t - 0.983 * t * t * t * t));
                uint8_t g = static_cast<uint8_t>(255 * (0.231 + 1.523 * t - 2.566 * t * t + 1.466 * t * t * t - 0.325 * t * t * t * t));
                uint8_t b = static_cast<uint8_t>(255 * (0.754 + 1.048 * t - 3.535 * t * t + 4.041 * t * t * t - 1.548 * t * t * t * t));
                palette_[i] = rgb565(r, g, b);
            }
            break;

        case Palette::FIRE:
            // Fire: Black -> Red -> Yellow -> White
            for (uint16_t i = 0; i < COLOR_PALETTE_SIZE; ++i) {
                uint8_t r, g, b;
                if (i < 85) {
                    r = i * 3;
                    g = 0;
                    b = 0;
                } else if (i < 170) {
                    r = 255;
                    g = (i - 85) * 3;
                    b = 0;
                } else {
                    r = 255;
                    g = 255;
                    b = (i - 170) * 3;
                }
                palette_[i] = rgb565(r, g, b);
            }
            break;

        case Palette::OCEAN:
            // Ocean: Deep blue to cyan
            for (uint16_t i = 0; i < COLOR_PALETTE_SIZE; ++i) {
                float t = i / 255.0f;
                uint8_t r = static_cast<uint8_t>(t * 64);
                uint8_t g = static_cast<uint8_t>(128 + t * 127);
                uint8_t b = static_cast<uint8_t>(128 + t * 127);
                palette_[i] = rgb565(r, g, b);
            }
            break;
    }
}

void LeniaDisplay::updateFPS() {
    ++frame_count_;
    uint32_t now = millis();

    if (now - last_fps_update_ >= FPS_UPDATE_INTERVAL_MS) {
        fps_ = frame_count_ * 1000.0f / (now - last_fps_update_);
        frame_count_ = 0;
        last_fps_update_ = now;
    }
}

} // namespace Lenia

/**
 * @file RLE.cpp
 * @brief Implementation of RLE decoder
 */

#include "RLE.h"
#include "Config.h"
#include <Arduino.h>
#include <cstring>

namespace Lenia {

bool decodeRLE(const char* rle, uint8_t* cells, uint16_t width, uint16_t height) {
    if (!rle || !cells) {
        Serial.println("ERROR: RLE or cells is null!");
        return false;
    }

    // Clear the grid first
    memset(cells, 0, width * height);

    uint16_t x = 0, y = 0;
    size_t i = 0;
    size_t len = strlen(rle);
    uint32_t cells_set = 0;
    uint32_t total_value = 0;

    char last_prefix = 0;
    uint16_t count = 0;

    Serial.printf("Decoding RLE (length=%d)...\n", len);

    while (i < len) {
        unsigned char ch = (unsigned char)rle[i];

        // End marker
        if (ch == '!') break;

        // Row delimiter - move to next row
        if (ch == '/' || ch == '$') {
            y++;
            x = 0;
            i++;
            continue;
        }

        // Digit - accumulate count
        if (ch >= '0' && ch <= '9') {
            count = count * 10 + (ch - '0');
            i++;
            continue;
        }

        // Prefix character for two-char encoding
        if (ch >= 'p' && ch <= 'y') {
            last_prefix = ch;
            i++;
            continue;
        }

        // Decode character value (Python ASCII format)
        uint8_t value = 0;

        if (last_prefix != 0) {
            // Two-character encoding: prefix + ch
            // Formula: (prefix - 'p') * 24 + (ch - 'A') + 25
            uint8_t v1 = (last_prefix - 'p');
            uint8_t v2 = (ch - 'A');
            value = v1 * 24 + v2 + 25;
            last_prefix = 0;
        } else {
            // Single character encoding
            value = rleCharToValue(ch);
        }

        // Default count to 1 if not specified
        if (count == 0) count = 1;

        // Place the value 'count' times
        for (uint16_t c = 0; c < count; c++) {
            if (y < height && x < width) {
                cells[y * width + x] = value;
                if (value > 0) {
                    cells_set++;
                    total_value += value;
                }
                x++;
            }
        }

        count = 0;  // Reset count
        i++;
    }

    // Center the pattern
    if (cells_set > 0) {
        // Find bounding box
        uint16_t min_x = width, max_x = 0, min_y = height, max_y = 0;
        for (uint16_t py = 0; py < height; py++) {
            for (uint16_t px = 0; px < width; px++) {
                if (cells[py * width + px] > 0) {
                    if (px < min_x) min_x = px;
                    if (px > max_x) max_x = px;
                    if (py < min_y) min_y = py;
                    if (py > max_y) max_y = py;
                }
            }
        }

        // Calculate shift to center
        uint16_t pattern_w = max_x - min_x + 1;
        uint16_t pattern_h = max_y - min_y + 1;
        int16_t shift_x = (width - pattern_w) / 2 - min_x;
        int16_t shift_y = (height - pattern_h) / 2 - min_y;

        Serial.printf("Pattern bounds: (%d,%d) to (%d,%d), size=%dx%d\n",
                      min_x, min_y, max_x, max_y, pattern_w, pattern_h);
        Serial.printf("Centering: shift by (%d, %d)\n", shift_x, shift_y);

        // Shift pattern if needed
        if (shift_x != 0 || shift_y != 0) {
            uint8_t* temp = new uint8_t[width * height];
            memcpy(temp, cells, width * height);
            memset(cells, 0, width * height);

            for (uint16_t py = 0; py < height; py++) {
                for (uint16_t px = 0; px < width; px++) {
                    if (temp[py * width + px] > 0) {
                        int16_t new_x = px + shift_x;
                        int16_t new_y = py + shift_y;
                        if (new_x >= 0 && new_x < width && new_y >= 0 && new_y < height) {
                            cells[new_y * width + new_x] = temp[py * width + px];
                        }
                    }
                }
            }

            delete[] temp;
        }
    }

    Serial.printf("RLE decoded: %d cells set, total=%d\n", cells_set, total_value);

    // Debug: Print first 10 rows to verify decoding
    Serial.println("First 10 rows (non-zero values):");
    for (uint16_t py = 0; py < 10 && py < height; py++) {
        Serial.printf("  Row %2d: ", py);
        for (uint16_t px = 0; px < width && px < 60; px++) {
            uint8_t val = cells[py * width + px];
            if (val > 0) {
                Serial.printf("%3d ", val);
            } else {
                Serial.print("  . ");
            }
        }
        Serial.println();
    }

    return cells_set > 0;
}

} // namespace Lenia

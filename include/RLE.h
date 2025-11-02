/**
 * @file RLE.h
 * @brief Run-Length Encoding decoder for Lenia patterns
 * @details Decodes RLE format from Lenia-LifeForms.js
 */

#pragma once

#include <cstdint>
#include <cstddef>

namespace Lenia {

/**
 * @brief Decode RLE character to cell value (0-255)
 * @param c Character from RLE string (as unsigned byte)
 * @return Cell value 0-255
 *
 * Encoding from Python: ord(c) - ord('A') + 1
 * So 'A' → 1, 'B' → 2, extended chars like 'Å' (0xC5=197) → 133
 */
inline uint8_t rleCharToValue(unsigned char c) {
    if (c == '.' || c == 'b') return 0;   // Dead cells
    if (c == 'o') return 255;             // Fully alive

    // Single character: value = ord(c) - ord('A') + 1
    // 'A' (65) → 1, 'B' (66) → 2, etc.
    // Extended UTF-8: 'Å' (0xC3 0x85 in UTF-8) needs special handling

    // For two-byte UTF-8 (0xC0-0xDF range), this is the first byte
    // For single byte (ASCII), use standard encoding
    if (c >= 'A') {
        return c - 'A' + 1;
    }

    return 0;
}

/**
 * @brief Decode RLE string to 2D cell array
 * @param rle RLE encoded string
 * @param cells Output buffer (GRID_WIDTH * GRID_HEIGHT)
 * @param width Grid width
 * @param height Grid height
 * @return true if successful
 */
bool decodeRLE(const char* rle, uint8_t* cells, uint16_t width, uint16_t height);

} // namespace Lenia

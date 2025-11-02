# Lenia for ESP32-S3

> **Note:** This is a demonstration project and is **not actively maintained**. It serves as a starting point for those interested in running Lenia on embedded hardware. Feel free to fork and expand upon it for your own projects.

A C++ implementation of Lenia (continuous cellular automaton) running on the ESP32-S3 microcontroller with a 1.9" ST7789V TFT LCD display (170x320 pixels, 8-bit parallel interface).

![Lenia Demo](https://chakazul.github.io/lenia.html)

## What is Lenia?

Lenia is a continuous cellular automaton that creates beautiful, lifelike patterns. Unlike Conway's Game of Life, Lenia uses continuous states (0.0-1.0) and smooth update rules, resulting in organic-looking "creatures" that glide, rotate, and interact.

## Features

- Multiple pre-programmed Lenia species from the official catalog
- Real-time FFT-based convolution using ESP-DSP library
- Multiple color palettes (Viridis, Plasma, Fire, Ocean, Grayscale)
- Interactive controls via GPIO buttons
- 64x128 grid @ ~15+ FPS on ESP32-S3
- RLE pattern decoder for loading complex lifeforms

## Hardware Requirements

### Tested Hardware: LILYGO T-Display-S3

This project is configured for the **LILYGO T-Display-S3** development board, which features:
- **MCU**: ESP32-S3-WROOM-1 (Dual-core Xtensa LX7 @ 240MHz)
- **RAM**: 512KB SRAM + 2MB PSRAM
- **Display**: 1.9" ST7789V LCD (170×320 pixels, 16-bit color)
- **Interface**: 8-bit parallel bus (much faster than SPI)
- **Built-in buttons**: GPIO0 (BOOT) and GPIO14

### Display Specifications

- **Resolution**: 170×320 pixels (portrait), used as 320×170 (landscape)
- **Driver**: ST7789V with 8-bit parallel interface
- **Connection**: Directly integrated on LILYGO T-Display-S3
- **Pin Configuration** (8-bit parallel):
  ```
  TFT_CS   = GPIO 6    TFT_D0  = GPIO 39
  TFT_DC   = GPIO 7    TFT_D1  = GPIO 40
  TFT_RST  = GPIO 5    TFT_D2  = GPIO 41
  TFT_WR   = GPIO 8    TFT_D3  = GPIO 42
  TFT_RD   = GPIO 9    TFT_D4  = GPIO 45
  TFT_BL   = GPIO 38   TFT_D5  = GPIO 46
                       TFT_D6  = GPIO 47
                       TFT_D7  = GPIO 48
  ```

### Other ESP32-S3 Boards

This code can be adapted to other ESP32-S3 boards with ST7789V displays by:
1. Updating the pin definitions in `platformio.ini`
2. Adjusting `GRID_WIDTH` and `GRID_HEIGHT` in `include/Config.h`
3. Modifying scaling factors if your display has different resolution

## How It Works on ESP32-S3

### Architecture

The simulation runs on a 128×64 grid (8,192 cells), which is rendered to the 320×170 display with 2x2 pixel scaling and centered with margins:

```
Grid: 128×64 cells (landscape)
Display: 320×170 pixels (landscape, rotated from native 170×320)
Scaling: 2×2 pixels per cell
Rendered area: 256×128 pixels, centered on display
```

### Performance

Running on ESP32-S3 @ 240MHz with PSRAM:

- **Grid Size**: 128×64 (8,192 cells)
- **Convolution**: FFT-based using ESP-DSP (~5-10ms)
- **Render Time**: ~15-25ms (parallel display writes)
- **Frame Rate**: ~30-40 FPS
- **Memory Usage**: ~150KB PSRAM for FFT buffers

### Convolution with ESP-DSP

The simulation uses **2D FFT convolution** for performance:
1. FFT of cell grid (128×64 → complex frequency domain)
2. Element-wise multiply with pre-computed kernel FFT
3. Inverse FFT back to spatial domain
4. Apply growth function using lookup table

This reduces complexity from O(n²k²) to O(n² log n), where:
- n = grid size (128×64)
- k = kernel radius (13)

### Memory Management

- **PSRAM**: Used for large FFT buffers (cells_fft, kernel_fft, scratch)
- **SRAM**: Used for cell states, potential field, and display buffer
- **Flash**: Stores pattern catalog and RLE strings

## Project Structure

```
Lenia-ESP32/
├── platformio.ini           # PlatformIO build configuration
├── include/
│   ├── Config.h            # Grid size, display config, parameters
│   ├── Kernel.h            # Bump4 kernel generator
│   ├── LeniaCore.h         # Simulation engine (FFT convolution)
│   ├── LeniaDisplay.h      # TFT display manager + palettes
│   ├── LeniaPatterns.h     # Catalog of famous Lenia species
│   └── RLE.h               # Run-length encoding decoder
├── src/
│   ├── main.cpp            # Main loop + button handlers
│   ├── Kernel.cpp          # Kernel computation
│   ├── LeniaCore.cpp       # Growth function + cell updates
│   ├── LeniaCore_FFT.cpp   # FFT-based convolution (ESP-DSP)
│   ├── LeniaDisplay.cpp    # Display rendering + palettes
│   └── RLE.cpp             # RLE pattern decoder
└── README.md
```

## Building and Uploading

### Prerequisites

1. Install [PlatformIO](https://platformio.org/install)
2. Connect LILYGO T-Display-S3 via USB-C

### Build and Upload

```bash
# Build the project
pio run

# Upload to ESP32-S3
pio run -t upload

# Monitor serial output
pio device monitor -b 115200
```

### Using Arduino IDE

1. Install ESP32 board support (v2.0.14+)
2. Install libraries:
   - `TFT_eSPI` (v2.5.43+)
3. Copy all files from `src/` and `include/` to your sketch folder
4. Configure TFT_eSPI for 8-bit parallel mode (or use build flags from `platformio.ini`)
5. Select board: "ESP32-S3 Dev Module"
6. Upload

## Usage

### Button Controls

- **GPIO14 Button**: Cycle through different Lenia species
  - Orbium Unicaudatus (classic glider)
  - Orbium Ignis (fire-like)
  - Orbium Bicaudatus (two-tailed)
  - And more from the pattern catalog...

- **GPIO0 (BOOT) Button**: Spawn random pattern at random location with random rotation
  - Adds new lifeforms to the current simulation
  - Creatures interact and compete

### Serial Monitor Output

The serial monitor (115200 baud) displays:
- Chip info (model, CPU frequency, free heap)
- Current pattern being loaded (name, parameters R, μ, σ)
- Per-frame statistics:
  - Generation count
  - Simulation time
  - Mass (total cell activity)
  - Compute time (convolution + update)
  - Frame count
  - Free heap

Example output:
```
╔════════════════════════════════════╗
║   Lenia - ESP32-S3 + ESP-DSP      ║
║   Continuous Cellular Automaton   ║
╚════════════════════════════════════╝

Chip: ESP32-S3
CPU: 240 MHz
Free Heap: 285424 bytes

>>> Loading pattern: Orbium unicaudatus <<<
    Classic small Orbium glider
    R=13, μ=0.150, σ=0.0170

=== Stats ===
Gen: 123
Time: 12.30
Mass: 145.67
Compute: 8432 us (8.43 ms)
Frames: 42
Heap: 284112 bytes
```

## Configuration

### Adjusting Grid Size

Edit `include/Config.h`:

```cpp
// Grid must be power of 2 for FFT
constexpr uint16_t GRID_WIDTH = 128;   // Options: 64, 128, 256
constexpr uint16_t GRID_HEIGHT = 64;   // Options: 32, 64, 128
```

Larger grids = more detail but slower. ESP32-S3 can handle 128×64 at good frame rates.

### Lenia Parameters

Each pattern in `LeniaPatterns.h` has its own parameters, but you can modify defaults:

```cpp
namespace Params {
    constexpr uint8_t RADIUS = 13;       // Kernel radius (matches official Lenia)
    constexpr float MU = 0.15f;          // Growth center [0, 1]
    constexpr float SIGMA = 0.017f;      // Growth width
    constexpr uint8_t TIME_STEPS = 10;   // Steps per generation
}
```

### Color Palettes

Change palette in `main.cpp` setup():

```cpp
g_display->setPalette(LeniaDisplay::Palette::VIRIDIS);  // Default
// Options: GRAYSCALE, VIRIDIS, PLASMA, FIRE, OCEAN
```

## Algorithm Details

Lenia update rule:

1. **Convolution**: Compute neighborhood potential
   ```
   U(x,y) = Σ K(dx, dy) × A(x+dx, y+dy)
   ```
   Where K is the "bump4" kernel: K(r) = exp(4 - 1/(r(1-r)))

2. **Growth Function**: Convert potential to growth rate
   ```
   g(U) = 2 × exp(-(U - μ)² / (2σ²)) - 1
   ```
   Pre-computed as 256-entry lookup table

3. **Update**: Evolve cell states
   ```
   A_new = clip(A + dt × g(U), 0, 1)
   ```
   Where dt = 0.1 (1/10 generation per step)

## Performance Notes

- **8-bit parallel display** is ~8× faster than SPI
- **FFT convolution** is 10-100× faster than naive convolution for large kernels
- **Lookup tables** eliminate transcendental functions (exp, sqrt)
- **Fixed-point arithmetic** (uint8_t 0-255 maps to float 0.0-1.0)

## Troubleshooting

### Display not working
- Check that you're using LILYGO T-Display-S3 or compatible board
- Verify pin configuration in `platformio.ini` matches your hardware
- Make sure USB CDC is enabled (`-DARDUINO_USB_CDC_ON_BOOT=1`)

### Low frame rate
- Reduce grid size in `Config.h` (try 64×32)
- Reduce kernel radius (try R=10)
- Check CPU frequency is 240MHz

### Out of memory
- FFT buffers require PSRAM (most ESP32-S3 boards have 2-8MB)
- Reduce grid size if PSRAM is limited

## References

- **Original Lenia**: [Chakazul/Lenia](https://github.com/Chakazul/Lenia)
- **Paper**: "Lenia - Biology of Artificial Life" by Bert Wang Chan (2019)
- **Interactive Demo**: [https://chakazul.github.io/lenia.html](https://chakazul.github.io/lenia.html)
- **ESP-DSP**: [espressif/esp-dsp](https://github.com/espressif/esp-dsp)
- **LILYGO T-Display-S3**: [Xinyuan-LilyGO/T-Display-S3](https://github.com/Xinyuan-LilyGO/T-Display-S3)

## License

This project follows the same permissive license as the original Lenia project.

## Contributing

As this is a demo project and not actively maintained, contributions are welcome but may not be reviewed promptly. Feel free to fork and create your own version!

Potential improvements:
- Add WiFi interface for parameter tuning
- Implement more kernel types (polynomial, step)
- Add touch screen controls
- Export/import patterns via serial
- Multi-kernel "particles" extension

---

**Disclaimer**: This is a demonstration project created for educational purposes. It is not maintained and provided as-is for others to learn from and build upon.

/**
 * @file Kernel.h
 * @brief Kernel generation and management for Lenia
 * @details Implements Gaussian bump kernel (bump4) with normalization
 */

#pragma once

#include "Config.h"
#include <array>
#include <cmath>
#include <memory>

namespace Lenia {

/**
 * @class Kernel
 * @brief Manages convolution kernel for Lenia cellular automaton
 *
 * Implements the "bump4" kernel function:
 * K(r) = exp(4 - 1/(r*(1-r))) for r in [0,1)
 *
 * The kernel is pre-computed, normalized, and stored for efficient convolution.
 */
class Kernel {
public:
    /**
     * @brief Kernel function type enum
     */
    enum class Type {
        BUMP4,      // Gaussian bump (default)
        POLYNOMIAL, // Polynomial (4*r*(1-r))^4
        STEP        // Step function
    };

    /**
     * @brief Construct and compute kernel
     * @param radius Kernel radius in cells
     * @param type Kernel function type
     */
    explicit Kernel(uint8_t radius = Params::RADIUS, Type type = Type::BUMP4);

    /**
     * @brief Get kernel value at position
     * @param dx X offset from center
     * @param dy Y offset from center
     * @return Normalized kernel value [0, 1]
     */
    float get(int8_t dx, int8_t dy) const;

    /**
     * @brief Get kernel value by flat index
     * @param idx Flat index in kernel buffer
     * @return Normalized kernel value [0, 1]
     */
    inline float get(uint16_t idx) const {
        return (idx < size_) ? kernel_[idx] : 0.0f;
    }

    /**
     * @brief Get kernel diameter (2*R + 1)
     */
    inline uint8_t getDiameter() const { return diameter_; }

    /**
     * @brief Get kernel radius
     */
    inline uint8_t getRadius() const { return radius_; }

    /**
     * @brief Get kernel sum (for verification)
     */
    inline float getSum() const { return sum_; }

private:
    /**
     * @brief Compute kernel values
     */
    void compute(Type type);

    /**
     * @brief Normalize kernel so sum = 1
     */
    void normalize();

    /**
     * @brief Kernel shell function (radial distance mapping)
     * @param r Normalized radius [0, 1]
     * @param type Kernel function type
     * @return Unnormalized kernel value
     */
    static float kernelShell(float r, Type type);

    /**
     * @brief Bump4 kernel function
     */
    static inline float bump4(float r) {
        if (r <= 0.0f || r >= 1.0f) return 0.0f;
        return std::exp(4.0f - 1.0f / (r * (1.0f - r)));
    }

    /**
     * @brief Polynomial kernel function
     */
    static inline float polynomial(float r) {
        if (r >= 1.0f) return 0.0f;
        float t = 4.0f * r * (1.0f - r);
        return t * t * t * t;  // (4*r*(1-r))^4
    }

    uint8_t radius_;
    uint8_t diameter_;
    uint16_t size_;
    float sum_;

    std::unique_ptr<float[]> kernel_;      // 2D kernel
};

} // namespace Lenia

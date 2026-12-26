#pragma once

#include <cstdint>

class NoiseGenerator {
public:
    explicit NoiseGenerator(uint32_t seed = 20260401u);
    void setSeed(uint32_t seed);
    uint32_t getSeed() const { return m_seed; }

    float value2D(float x, float y) const;
    float value3D(float x, float y, float z) const;
    float fbm2D(float x, float y, int octaves, float lacunarity = 2.0f, float gain = 0.5f) const;
    float ridged2D(float x, float y, int octaves, float lacunarity = 2.1f, float gain = 0.5f) const;
    float fbm3D(float x, float y, float z, int octaves) const;
    uint32_t hash2D(int x, int y) const;
    uint32_t hash3D(int x, int y, int z) const;

private:
    uint32_t m_seed;
    static float fade(float t);
    static float lerp(float a, float b, float t);
};

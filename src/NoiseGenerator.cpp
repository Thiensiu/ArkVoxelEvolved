#include "NoiseGenerator.hpp"
#include <cmath>

NoiseGenerator::NoiseGenerator(uint32_t seed) : m_seed(seed) {}

void NoiseGenerator::setSeed(uint32_t seed) {
    m_seed = seed;
}

float NoiseGenerator::fade(float t) {
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

float NoiseGenerator::lerp(float a, float b, float t) {
    return a + (b - a) * t;
}

uint32_t NoiseGenerator::hash2D(int x, int y) const {
    uint32_t h = m_seed;
    h ^= static_cast<uint32_t>(x) * 374761393u;
    h = (h << 13) | (h >> 19);
    h ^= static_cast<uint32_t>(y) * 668265263u;
    h *= 1274126177u;
    return h ^ (h >> 16);
}

uint32_t NoiseGenerator::hash3D(int x, int y, int z) const {
    uint32_t h = m_seed;
    h ^= static_cast<uint32_t>(x) * 374761393u;
    h ^= static_cast<uint32_t>(y) * 668265263u;
    h ^= static_cast<uint32_t>(z) * 2147483647u;
    h *= 1274126177u;
    return h ^ (h >> 16);
}

static float toUnit(uint32_t h) {
    return static_cast<float>(h & 0x00FFFFFFu) / 16777215.0f;
}

float NoiseGenerator::value2D(float x, float y) const {
    int ix = static_cast<int>(std::floor(x));
    int iy = static_cast<int>(std::floor(y));
    float fx = fade(x - static_cast<float>(ix));
    float fy = fade(y - static_cast<float>(iy));

    float a = toUnit(hash2D(ix, iy));
    float b = toUnit(hash2D(ix + 1, iy));
    float c = toUnit(hash2D(ix, iy + 1));
    float d = toUnit(hash2D(ix + 1, iy + 1));

    return lerp(lerp(a, b, fx), lerp(c, d, fx), fy);
}

float NoiseGenerator::value3D(float x, float y, float z) const {
    int ix = static_cast<int>(std::floor(x));
    int iy = static_cast<int>(std::floor(y));
    int iz = static_cast<int>(std::floor(z));
    float fx = fade(x - static_cast<float>(ix));
    float fy = fade(y - static_cast<float>(iy));
    float fz = fade(z - static_cast<float>(iz));

    float c000 = toUnit(hash3D(ix, iy, iz));
    float c100 = toUnit(hash3D(ix + 1, iy, iz));
    float c010 = toUnit(hash3D(ix, iy + 1, iz));
    float c110 = toUnit(hash3D(ix + 1, iy + 1, iz));
    float c001 = toUnit(hash3D(ix, iy, iz + 1));
    float c101 = toUnit(hash3D(ix + 1, iy, iz + 1));
    float c011 = toUnit(hash3D(ix, iy + 1, iz + 1));
    float c111 = toUnit(hash3D(ix + 1, iy + 1, iz + 1));

    float x00 = lerp(c000, c100, fx);
    float x10 = lerp(c010, c110, fx);
    float x01 = lerp(c001, c101, fx);
    float x11 = lerp(c011, c111, fx);

    return lerp(lerp(x00, x10, fy), lerp(x01, x11, fy), fz);
}

float NoiseGenerator::fbm2D(float x, float y, int octaves, float lacunarity, float gain) const {
    float sum = 0.0f;
    float amp = 0.5f;
    float freq = 1.0f;
    float norm = 0.0f;
    for (int i = 0; i < octaves; ++i) {
        sum += value2D(x * freq, y * freq) * amp;
        norm += amp;
        freq *= lacunarity;
        amp *= gain;
    }
    return norm > 0.0f ? sum / norm : 0.0f;
}

float NoiseGenerator::ridged2D(float x, float y, int octaves, float lacunarity, float gain) const {
    float sum = 0.0f;
    float amp = 0.5f;
    float freq = 1.0f;
    float norm = 0.0f;
    for (int i = 0; i < octaves; ++i) {
        float v = 1.0f - std::fabs(value2D(x * freq, y * freq) * 2.0f - 1.0f);
        sum += (v * v) * amp;
        norm += amp;
        freq *= lacunarity;
        amp *= gain;
    }
    return norm > 0.0f ? sum / norm : 0.0f;
}

float NoiseGenerator::fbm3D(float x, float y, float z, int octaves) const {
    float sum = 0.0f;
    float amp = 0.5f;
    float freq = 1.0f;
    float norm = 0.0f;
    for (int i = 0; i < octaves; ++i) {
        sum += value3D(x * freq, y * freq, z * freq) * amp;
        norm += amp;
        freq *= 2.0f;
        amp *= 0.5f;
    }
    return norm > 0.0f ? sum / norm : 0.0f;
}

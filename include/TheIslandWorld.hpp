#pragma once

#include "NoiseGenerator.hpp"
#include "Types.hpp"
#include <array>
#include <cstdint>
#include <shared_mutex>
#include <unordered_map>

class TheIslandWorld {
public:
    explicit TheIslandWorld(uint32_t seed = 20260401u);

    void setSeed(uint32_t seed);
    uint32_t getSeed() const { return m_noise.getSeed(); }

    BiomeType sampleBiome(int x, int z) const;
    int sampleBaseHeight(int x, int z, BiomeType& outBiome) const;
    bool sampleCaveCarve(int x, int y, int z, int& outCaveId, bool& outLavaPit, bool& outNarrow) const;

    void generateColumn(int cx, int cz,
                        std::array<uint8_t, SUBCHUNK_SIZE * WORLD_HEIGHT * SUBCHUNK_SIZE>& outBlocks) const;

    void setBlockOverride(int x, int y, int z, BlockType b);
    bool tryGetBlockOverride(int x, int y, int z, BlockType& out) const;
    void clearOverrides();

    std::unordered_map<uint64_t, BlockType> copyOverrides() const;
    void loadOverrides(const std::unordered_map<uint64_t, BlockType>& overrides);

    int getSurfaceYApprox(int x, int z) const;

    static uint64_t packCoord(int x, int y, int z) {
        return (static_cast<uint64_t>(x & 0xFFFu) << 24) |
               (static_cast<uint64_t>(y & 0xFFFu) << 12) |
               static_cast<uint64_t>(z & 0xFFFu);
    }

private:
    NoiseGenerator m_noise;
    mutable std::shared_mutex m_overrideMutex;
    std::unordered_map<uint64_t, BlockType> m_overrides;
};

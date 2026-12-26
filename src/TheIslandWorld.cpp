#include "TheIslandWorld.hpp"
#include "Database.hpp"
#include <algorithm>
#include <cmath>

TheIslandWorld::TheIslandWorld(uint32_t seed) : m_noise(seed) {}

void TheIslandWorld::setSeed(uint32_t seed) {
    m_noise.setSeed(seed);
}

static float dist2D(float x0, float z0, float x1, float z1) {
    float dx = x0 - x1;
    float dz = z0 - z1;
    return std::sqrt(dx * dx + dz * dz);
}

static float distPointToSeg3D(float px, float py, float pz,
                              float ax, float ay, float az,
                              float bx, float by, float bz) {
    float vx = bx - ax, vy = by - ay, vz = bz - az;
    float wx = px - ax, wy = py - ay, wz = pz - az;
    float len2 = vx * vx + vy * vy + vz * vz;
    float t = (len2 > 0.0001f) ? std::clamp((wx * vx + wy * vy + wz * vz) / len2, 0.0f, 1.0f) : 0.0f;
    float cx = ax + vx * t - px;
    float cy = ay + vy * t - py;
    float cz = az + vz * t - pz;
    return std::sqrt(cx * cx + cy * cy + cz * cz);
}

BiomeType TheIslandWorld::sampleBiome(int x, int z) const {
    float fx = static_cast<float>(x);
    float fz = static_cast<float>(z);

    if (dist2D(fx, fz, 845.0f, 835.0f) < 62.0f) return BiomeType::HerbivoreIsland;
    if (dist2D(fx, fz, 865.0f, 180.0f) < 58.0f) return BiomeType::CarnoIsland;
    if (dist2D(fx, fz, 715.0f, 228.0f) < 54.0f) return BiomeType::HiddenLake;

    float dVolc = dist2D(fx, fz, 455.0f, 435.0f);
    if (dVolc < 95.0f) return BiomeType::Volcano;

    for (const auto& m : Database::instance().getMountains()) {
        float dm = dist2D(fx, fz, static_cast<float>(m.x), static_cast<float>(m.z));
        if (dm < static_cast<float>(m.radius)) {
            if (m.isSnow) return BiomeType::SnowBiome;
            if (m.isVolcano) return BiomeType::Volcano;
            return BiomeType::MountainFoot;
        }
    }

    float nx = (fx - 512.0f) / 400.0f;
    float nz = (fz - 512.0f) / 400.0f;
    float coastWarp = (m_noise.fbm2D(fx * 0.006f, fz * 0.006f, 3) - 0.5f) * 0.22f;
    float radial = std::sqrt(nx * nx + nz * nz) + coastWarp;
    if (radial > 1.04f) return BiomeType::DeepOcean;
    if (radial > 0.89f) return BiomeType::Ocean;

    if (fx < 395.0f && fz < 375.0f) return BiomeType::SnowBiome;
    if (dist2D(fx, fz, 505.0f, 585.0f) < 126.0f) return BiomeType::RedwoodForest;
    if ((fx > 380.0f && fx < 775.0f && fz > 650.0f && fz < 795.0f) ||
        dist2D(fx, fz, 695.0f, 650.0f) < 88.0f) return BiomeType::WrithingSwamp;
    if (radial > 0.77f && fz > 620.0f) return BiomeType::SouthBeach;
    if (fx > 640.0f && fz > 290.0f && fz < 590.0f) return BiomeType::EasternPlains;
    return BiomeType::Jungle;
}

int TheIslandWorld::sampleBaseHeight(int x, int z, BiomeType& outBiome) const {
    outBiome = sampleBiome(x, z);
    float fx = static_cast<float>(x);
    float fz = static_cast<float>(z);

    if (outBiome == BiomeType::HerbivoreIsland) {
        float d = dist2D(fx, fz, 845.0f, 835.0f);
        float angle = std::atan2(fz - 835.0f, fx - 845.0f);
        if (d < 20.0f && angle > 0.2f && angle < 1.8f) return SEA_LEVEL - 4;
        float t = std::clamp(1.0f - d / 62.0f, 0.0f, 1.0f);
        float n = m_noise.fbm2D(fx * 0.025f, fz * 0.025f, 3) * 8.0f;
        return static_cast<int>(SEA_LEVEL - 5 + t * 22.0f + n);
    }
    if (outBiome == BiomeType::CarnoIsland) {
        float d = dist2D(fx, fz, 865.0f, 180.0f);
        float t = std::clamp(1.0f - d / 58.0f, 0.0f, 1.0f);
        float n = m_noise.ridged2D(fx * 0.025f, fz * 0.025f, 3) * 14.0f;
        return static_cast<int>(SEA_LEVEL - 4 + t * 24.0f + n);
    }
    if (outBiome == BiomeType::HiddenLake) {
        float d = dist2D(fx, fz, 715.0f, 228.0f);
        float angle = std::atan2(fz - 228.0f, fx - 715.0f);
        bool canyon = (std::fabs(angle - 0.5f) < 0.24f) ||
                      (std::fabs(angle + 1.6f) < 0.24f) ||
                      (std::fabs(angle - 2.6f) < 0.24f);
        if (d < 22.0f) return SEA_LEVEL + 2;
        if (d < 34.0f) return SEA_LEVEL + 7;
        float rim = std::exp(-std::pow((d - 44.0f) / 8.0f, 2.0f)) * (canyon ? 4.0f : 34.0f);
        return static_cast<int>(SEA_LEVEL + 8 + rim + m_noise.fbm2D(fx * 0.03f, fz * 0.03f, 2) * 5.0f);
    }

    float nx = (fx - 512.0f) / 400.0f;
    float nz = (fz - 512.0f) / 400.0f;
    float coastWarp = (m_noise.fbm2D(fx * 0.006f, fz * 0.006f, 3) - 0.5f) * 0.22f;
    float radial = std::sqrt(nx * nx + nz * nz) + coastWarp;

    float baseIsland = SEA_LEVEL + 10.0f - std::max(0.0f, radial - 0.72f) * 95.0f;
    if (radial > 0.92f) {
        baseIsland = SEA_LEVEL - 10.0f - std::min(22.0f, (radial - 0.92f) * 55.0f);
    }

    float detail = (m_noise.fbm2D(fx * 0.015f, fz * 0.015f, 4) - 0.5f) * 20.0f;
    float h = baseIsland + detail;

    if (outBiome == BiomeType::WrithingSwamp) {
        h = SEA_LEVEL - 1.5f + m_noise.fbm2D(fx * 0.04f, fz * 0.04f, 3) * 4.2f;
    } else if (outBiome == BiomeType::SouthBeach) {
        h = std::min(h, static_cast<float>(SEA_LEVEL) + 6.0f);
    } else if (outBiome == BiomeType::RedwoodForest) {
        float dLake = dist2D(fx, fz, 535.0f, 560.0f);
        if (dLake < 26.0f) h = SEA_LEVEL + 3.0f;
        else h = std::max(h, static_cast<float>(SEA_LEVEL) + 9.0f);
    }

    for (const auto& m : Database::instance().getMountains()) {
        float dm = dist2D(fx, fz, static_cast<float>(m.x), static_cast<float>(m.z));
        float rad = static_cast<float>(m.radius);
        if (dm < rad) {
            float t = 1.0f - dm / rad;
            float ridge = m_noise.ridged2D(fx * 0.024f, fz * 0.024f, 3) * 18.0f;
            float peakAdd = std::pow(t, 1.45f) * static_cast<float>(m.peakHeight - SEA_LEVEL - 12) + ridge * t;
            h += peakAdd;
            if (m.isVolcano && dm < 30.0f) {
                float craterFactor = 1.0f - dm / 30.0f;
                h -= craterFactor * craterFactor * 38.0f;
            }
        }
    }

    for (const auto& ob : Database::instance().getObelisks()) {
        float dobe = dist2D(fx, fz, static_cast<float>(ob.x), static_cast<float>(ob.z));
        if (dobe < 15.0f) {
            float t = 1.0f - std::clamp((dobe - 10.0f) / 5.0f, 0.0f, 1.0f);
            float targetH = static_cast<float>(ob.y);
            h = h * (1.0f - t) + targetH * t;
        }
    }

    float riverDist = std::fabs((fx - 495.0f) + std::sin(fz * 0.015f) * 58.0f);
    if (fz > 465.0f && fz < 840.0f && riverDist < 12.0f && outBiome != BiomeType::Volcano) {
        float rt = 1.0f - riverDist / 12.0f;
        h = std::min(h, static_cast<float>(SEA_LEVEL) + 3.0f - rt * 6.0f);
    }

    return std::clamp(static_cast<int>(std::round(h)), 6, WORLD_HEIGHT - 12);
}

bool TheIslandWorld::sampleCaveCarve(int x, int y, int z, int& outCaveId, bool& outLavaPit, bool& outNarrow) const {
    outCaveId = -1;
    outLavaPit = false;
    outNarrow = false;
    float px = static_cast<float>(x);
    float py = static_cast<float>(y);
    float pz = static_cast<float>(z);

    for (const auto& c : Database::instance().getCaves()) {
        float minX = static_cast<float>(std::min(c.entranceX, c.artifactX)) - 26.0f;
        float maxX = static_cast<float>(std::max(c.entranceX, c.artifactX)) + 26.0f;
        float minZ = static_cast<float>(std::min(c.entranceZ, c.artifactZ)) - 26.0f;
        float maxZ = static_cast<float>(std::max(c.entranceZ, c.artifactZ)) + 26.0f;
        if (px < minX || px > maxX || pz < minZ || pz > maxZ) continue;

        float ex = static_cast<float>(c.entranceX);
        float ey = static_cast<float>(c.entranceY + 4);
        float ez = static_cast<float>(c.entranceZ);
        float ax = static_cast<float>(c.artifactX);
        float ay = static_cast<float>(c.artifactY + 2);
        float az = static_cast<float>(c.artifactZ);

        float mx1 = ex + (ax - ex) * 0.35f + 8.0f;
        float my1 = ey + (ay - ey) * 0.45f;
        float mz1 = ez + (az - ez) * 0.35f - 6.0f;
        float mx2 = ex + (ax - ex) * 0.70f - 7.0f;
        float my2 = ay + 4.0f;
        float mz2 = ez + (az - ez) * 0.70f + 7.0f;

        float rTunnel = c.isNarrowCrouch ? 2.1f : (c.isTekCave ? 4.8f : 3.4f);
        float d1 = distPointToSeg3D(px, py, pz, ex, ey, ez, mx1, my1, mz1);
        float d2 = distPointToSeg3D(px, py, pz, mx1, my1, mz1, mx2, my2, mz2);
        float d3 = distPointToSeg3D(px, py, pz, mx2, my2, mz2, ax, ay, az);
        float dChamber = std::sqrt((px - ax) * (px - ax) + (py - (ay + 2.0f)) * (py - (ay + 2.0f)) + (pz - az) * (pz - az));

        if (d1 < rTunnel || d2 < rTunnel || d3 < rTunnel || dChamber < (c.isTekCave ? 12.0f : 8.5f)) {
            outCaveId = c.id;
            outNarrow = c.isNarrowCrouch;
            if (c.hasLava && dChamber < 9.0f && py < static_cast<float>(c.artifactY - 1)) {
                outLavaPit = true;
            }
            return true;
        }
    }
    return false;
}

void TheIslandWorld::generateColumn(int cx, int cz,
                                    std::array<uint8_t, SUBCHUNK_SIZE * WORLD_HEIGHT * SUBCHUNK_SIZE>& outBlocks) const {
    outBlocks.fill(static_cast<uint8_t>(BlockType::Air));
    int worldX0 = cx * SUBCHUNK_SIZE;
    int worldZ0 = cz * SUBCHUNK_SIZE;

    auto setB = [&](int lx, int y, int lz, BlockType b) {
        if (lx < 0 || lx >= SUBCHUNK_SIZE || lz < 0 || lz >= SUBCHUNK_SIZE || y < 0 || y >= WORLD_HEIGHT) return;
        outBlocks[(lx * WORLD_HEIGHT + y) * SUBCHUNK_SIZE + lz] = static_cast<uint8_t>(b);
    };

    auto getB = [&](int lx, int y, int lz) -> BlockType {
        if (lx < 0 || lx >= SUBCHUNK_SIZE || lz < 0 || lz >= SUBCHUNK_SIZE || y < 0 || y >= WORLD_HEIGHT) return BlockType::Air;
        return static_cast<BlockType>(outBlocks[(lx * WORLD_HEIGHT + y) * SUBCHUNK_SIZE + lz]);
    };

    for (int lx = 0; lx < SUBCHUNK_SIZE; ++lx) {
        for (int lz = 0; lz < SUBCHUNK_SIZE; ++lz) {
            int wx = worldX0 + lx;
            int wz = worldZ0 + lz;
            BiomeType biome = BiomeType::Jungle;
            int surfY = sampleBaseHeight(wx, wz, biome);

            for (int y = 0; y < WORLD_HEIGHT; ++y) {
                if (y <= 2) {
                    setB(lx, y, lz, BlockType::Bedrock);
                    continue;
                }
                if (y <= surfY) {
                    BlockType mat = BlockType::Stone;
                    if (biome == BiomeType::Volcano) {
                        mat = (y >= surfY - 2) ? BlockType::VolcanicRock : BlockType::Basalt;
                    } else if (biome == BiomeType::SnowBiome) {
                        mat = (y == surfY) ? BlockType::Snow : ((y >= surfY - 3) ? BlockType::Dirt : BlockType::Stone);
                    } else if (biome == BiomeType::SouthBeach || biome == BiomeType::Ocean || biome == BiomeType::DeepOcean) {
                        mat = (y >= surfY - 3) ? BlockType::Sand : BlockType::Limestone;
                    } else if (biome == BiomeType::WrithingSwamp) {
                        mat = (y >= surfY - 3) ? BlockType::Mud : BlockType::Stone;
                    } else if (biome == BiomeType::RedwoodForest) {
                        mat = (y == surfY) ? BlockType::RedwoodGrass : ((y >= surfY - 3) ? BlockType::Dirt : BlockType::Stone);
                    } else if (biome == BiomeType::Jungle) {
                        mat = (y == surfY) ? BlockType::JungleGrass : ((y >= surfY - 3) ? BlockType::Dirt : BlockType::Stone);
                    } else if (biome == BiomeType::CarnoIsland) {
                        mat = (y >= surfY - 2) ? BlockType::Basalt : BlockType::Stone;
                    } else {
                        mat = (y == surfY) ? BlockType::Grass : ((y >= surfY - 3) ? BlockType::Dirt : BlockType::Stone);
                    }
                    if (y <= SEA_LEVEL + 1 && y == surfY &&
                        (biome == BiomeType::SouthBeach || biome == BiomeType::HerbivoreIsland || biome == BiomeType::Jungle)) {
                        mat = BlockType::Sand;
                    }
                    setB(lx, y, lz, mat);
                } else {
                    if (biome == BiomeType::HiddenLake && dist2D(static_cast<float>(wx), static_cast<float>(wz), 715.0f, 228.0f) < 25.0f && y <= SEA_LEVEL + 6) {
                        setB(lx, y, lz, BlockType::Water);
                    } else if (biome == BiomeType::RedwoodForest && dist2D(static_cast<float>(wx), static_cast<float>(wz), 535.0f, 560.0f) < 26.0f && y <= SEA_LEVEL + 5) {
                        setB(lx, y, lz, BlockType::Water);
                    } else if (biome == BiomeType::Volcano && dist2D(static_cast<float>(wx), static_cast<float>(wz), 455.0f, 435.0f) < 16.0f && y <= 130) {
                        setB(lx, y, lz, BlockType::Lava);
                    } else if (y <= SEA_LEVEL) {
                        setB(lx, y, lz, (biome == BiomeType::WrithingSwamp) ? BlockType::SwampWater : BlockType::Water);
                    }
                }
            }

            for (int y = 8; y <= surfY - 1; ++y) {
                int caveId = -1;
                bool lavaPit = false;
                bool narrow = false;
                if (sampleCaveCarve(wx, y, wz, caveId, lavaPit, narrow)) {
                    const auto& cInfo = Database::instance().getCaves()[static_cast<size_t>(caveId)];
                    if (cInfo.isUnderwater && y <= SEA_LEVEL) {
                        float dArt = dist2D(static_cast<float>(wx), static_cast<float>(wz),
                                            static_cast<float>(cInfo.artifactX), static_cast<float>(cInfo.artifactZ));
                        if (dArt < 6.0f && y >= cInfo.artifactY) setB(lx, y, lz, BlockType::Air);
                        else setB(lx, y, lz, BlockType::Water);
                    } else if (lavaPit) {
                        setB(lx, y, lz, BlockType::Lava);
                    } else if (cInfo.hasToxicGas && (m_noise.hash3D(wx, y, wz) % 11u == 0u)) {
                        setB(lx, y, lz, BlockType::ToxicGas);
                    } else {
                        setB(lx, y, lz, BlockType::Air);
                    }
                }
            }

            uint32_t hCol = m_noise.hash2D(wx, wz);
            if (surfY > SEA_LEVEL + 1 && surfY < WORLD_HEIGHT - 42) {
                BlockType top = getB(lx, surfY, lz);
                if (top == BlockType::Grass || top == BlockType::JungleGrass || top == BlockType::RedwoodGrass ||
                    top == BlockType::Snow || top == BlockType::Mud) {
                    if (biome == BiomeType::RedwoodForest && (hCol % 180u) == 0u) {
                        int treeH = 26 + static_cast<int>(hCol % 10u);
                        for (int ty = 1; ty <= treeH; ++ty) setB(lx, surfY + ty, lz, BlockType::RedwoodTrunk);
                        for (int dy = -3; dy <= 2; ++dy) {
                            int y = surfY + treeH + dy;
                            if (y < WORLD_HEIGHT) setB(lx, y, lz, BlockType::RedwoodLeaves);
                        }
                    } else if ((biome == BiomeType::Jungle || biome == BiomeType::EasternPlains || biome == BiomeType::HiddenLake) && (hCol % 95u) == 0u) {
                        int treeH = 6 + static_cast<int>(hCol % 4u);
                        for (int ty = 1; ty <= treeH; ++ty) setB(lx, surfY + ty, lz, BlockType::WoodLog);
                        setB(lx, surfY + treeH + 1, lz, BlockType::Leaves);
                    } else if (biome == BiomeType::SnowBiome && (hCol % 110u) == 0u) {
                        int treeH = 6 + static_cast<int>(hCol % 4u);
                        for (int ty = 1; ty <= treeH; ++ty) setB(lx, surfY + ty, lz, BlockType::WoodLog);
                        setB(lx, surfY + treeH + 1, lz, BlockType::SnowLeaves);
                    } else if (biome == BiomeType::WrithingSwamp && (hCol % 85u) == 0u) {
                        int treeH = 5 + static_cast<int>(hCol % 3u);
                        for (int ty = 1; ty <= treeH; ++ty) setB(lx, surfY + ty, lz, BlockType::MangroveLog);
                        setB(lx, surfY + treeH + 1, lz, BlockType::MangroveLeaves);
                    } else if ((hCol % 14u) == 0u && getB(lx, surfY + 1, lz) == BlockType::Air) {
                        uint32_t f = (hCol >> 4) % 10u;
                        if (f < 5u) setB(lx, surfY + 1, lz, BlockType::TallGrass);
                        else if (f < 8u) setB(lx, surfY + 1, lz, BlockType::BerryBush);
                        else if (f == 8u) setB(lx, surfY + 1, lz, BlockType::FlowerRed);
                        else setB(lx, surfY + 1, lz, BlockType::FlowerYellow);
                    }
                }
            }

            if ((biome == BiomeType::Volcano || biome == BiomeType::MountainFoot || biome == BiomeType::HerbivoreIsland) &&
                surfY > SEA_LEVEL + 6 && (hCol % 42u) == 0u) {
                uint32_t r = (hCol >> 5) % 10u;
                BlockType ore = BlockType::MetalOre;
                if (r <= 1u && biome == BiomeType::Volcano) ore = BlockType::ObsidianOre;
                else if (r <= 3u && surfY > 92) ore = BlockType::CrystalOre;
                else if (r <= 5u && surfY > 82) ore = BlockType::RichMetalOre;
                setB(lx, surfY, lz, ore);
                if (surfY + 1 < WORLD_HEIGHT && (hCol & 1u)) setB(lx, surfY + 1, lz, ore);
            }

            if (biome == BiomeType::SnowBiome && surfY <= SEA_LEVEL + 4 && (hCol % 65u) == 0u) {
                setB(lx, surfY, lz, BlockType::OilRock);
            }

            if ((biome == BiomeType::Ocean || biome == BiomeType::DeepOcean) && surfY < SEA_LEVEL - 4 && (hCol % 38u) == 0u) {
                uint32_t r = (hCol >> 3) % 10u;
                if (r <= 1u) setB(lx, surfY + 1, lz, BlockType::SilicaPearl);
                else if (r == 2u) setB(lx, surfY, lz, BlockType::OilRock);
                else if (r <= 5u) setB(lx, surfY + 1, lz, BlockType::CoralRed);
                else if (r <= 7u) setB(lx, surfY + 1, lz, BlockType::CoralBlue);
                else setB(lx, surfY + 1, lz, BlockType::Kelp);
            }

            for (const auto& m : Database::instance().getMountains()) {
                (void)m;
            }
            for (const auto& ob : Database::instance().getObelisks()) {
                int dx = wx - ob.x;
                int dz = wz - ob.z;
                if (std::abs(dx) <= 10 && std::abs(dz) <= 10) {
                    if (std::abs(dx) <= 8 && std::abs(dz) <= 8) {
                        for (int y = ob.y - 2; y <= ob.y; ++y) setB(lx, y, lz, BlockType::TekFloor);
                        for (int y = ob.y + 1; y <= ob.y + 16; ++y) setB(lx, y, lz, BlockType::Air);
                    }
                    if (std::abs(dx) <= 2 && std::abs(dz) <= 2) {
                        BlockType obBlk = (ob.id == 0) ? BlockType::ObeliskGreen :
                                          ((ob.id == 1) ? BlockType::ObeliskBlue : BlockType::ObeliskRed);
                        for (int y = ob.y + 1; y <= ob.y + 22; ++y) {
                            if (y < WORLD_HEIGHT) setB(lx, y, lz, obBlk);
                        }
                        if (dx == 0 && dz == 0) setB(lx, ob.y + 1, lz, BlockType::TekTerminal);
                    }
                }
            }

            for (const auto& c : Database::instance().getCaves()) {
                if (wx == c.artifactX && wz == c.artifactZ) {
                    setB(lx, c.artifactY - 1, lz, BlockType::Basalt);
                    setB(lx, c.artifactY, lz, c.isTekCave ? BlockType::TekTerminal : BlockType::ArtifactPedestal);
                }
            }

            for (const auto& note : Database::instance().getExplorerNotes()) {
                if (wx == note.x && wz == note.z) {
                    int ny = surfY;
                    setB(lx, ny, lz, BlockType::StoneFloor);
                    setB(lx, ny + 1, lz, BlockType::ExplorerNoteChest);
                }
            }

            if (biome == BiomeType::HiddenLake &&
                dist2D(static_cast<float>(wx), static_cast<float>(wz), 715.0f, 228.0f) >= 21.0f &&
                dist2D(static_cast<float>(wx), static_cast<float>(wz), 715.0f, 228.0f) <= 28.0f &&
                (hCol % 37u) == 0u) {
                setB(lx, surfY + 1, lz, BlockType::BeaverDamBlock);
            }
        }
    }

    for (int lx = 0; lx < SUBCHUNK_SIZE; ++lx) {
        for (int lz = 0; lz < SUBCHUNK_SIZE; ++lz) {
            int wx = worldX0 + lx;
            int wz = worldZ0 + lz;
            for (int d = -2; d <= 2; ++d) {
                for (int e = -2; e <= 2; ++e) {
                    if (d == 0 && e == 0) continue;
                    int nx = wx + d;
                    int nz = wz + e;
                    BiomeType nb = sampleBiome(nx, nz);
                    uint32_t nh = m_noise.hash2D(nx, nz);
                    if (nb == BiomeType::RedwoodForest && (nh % 180u) == 0u) {
                        BiomeType dummy;
                        int baseY = sampleBaseHeight(nx, nz, dummy);
                        int th = 26 + static_cast<int>(nh % 10u);
                        if (std::abs(d) <= 1 && std::abs(e) <= 1) {
                            for (int ty = 1; ty <= th - 4; ++ty) {
                                if (getB(lx, baseY + ty, lz) == BlockType::Air) {
                                    setB(lx, baseY + ty, lz, BlockType::RedwoodTrunk);
                                }
                            }
                        }
                        for (int ty = th - 4; ty <= th + 1; ++ty) {
                            if (getB(lx, baseY + ty, lz) == BlockType::Air) {
                                setB(lx, baseY + ty, lz, BlockType::RedwoodLeaves);
                            }
                        }
                    } else if ((nb == BiomeType::Jungle || nb == BiomeType::EasternPlains || nb == BiomeType::HiddenLake ||
                                nb == BiomeType::SnowBiome || nb == BiomeType::WrithingSwamp) &&
                               std::abs(d) <= 1 && std::abs(e) <= 1) {
                        uint32_t mod = (nb == BiomeType::SnowBiome) ? 110u : ((nb == BiomeType::WrithingSwamp) ? 85u : 95u);
                        if ((nh % mod) == 0u) {
                            BiomeType dummy;
                            int baseY = sampleBaseHeight(nx, nz, dummy);
                            int th = (nb == BiomeType::WrithingSwamp) ? 5 + static_cast<int>(nh % 3u) : 6 + static_cast<int>(nh % 4u);
                            BlockType leaf = (nb == BiomeType::SnowBiome) ? BlockType::SnowLeaves :
                                             ((nb == BiomeType::WrithingSwamp) ? BlockType::MangroveLeaves : BlockType::Leaves);
                            for (int ty = th - 1; ty <= th + 1; ++ty) {
                                if (getB(lx, baseY + ty, lz) == BlockType::Air) {
                                    setB(lx, baseY + ty, lz, leaf);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    std::shared_lock<std::shared_mutex> lock(m_overrideMutex);
    for (int lx = 0; lx < SUBCHUNK_SIZE; ++lx) {
        for (int lz = 0; lz < SUBCHUNK_SIZE; ++lz) {
            int wx = worldX0 + lx;
            int wz = worldZ0 + lz;
            for (int y = 0; y < WORLD_HEIGHT; ++y) {
                auto it = m_overrides.find(packCoord(wx, y, wz));
                if (it != m_overrides.end()) {
                    setB(lx, y, lz, it->second);
                }
            }
        }
    }
}

void TheIslandWorld::setBlockOverride(int x, int y, int z, BlockType b) {
    if (x < 0 || x >= WORLD_SIZE_X || y < 0 || y >= WORLD_HEIGHT || z < 0 || z >= WORLD_SIZE_Z) return;
    std::unique_lock<std::shared_mutex> lock(m_overrideMutex);
    m_overrides[packCoord(x, y, z)] = b;
}

bool TheIslandWorld::tryGetBlockOverride(int x, int y, int z, BlockType& out) const {
    std::shared_lock<std::shared_mutex> lock(m_overrideMutex);
    auto it = m_overrides.find(packCoord(x, y, z));
    if (it == m_overrides.end()) return false;
    out = it->second;
    return true;
}

void TheIslandWorld::clearOverrides() {
    std::unique_lock<std::shared_mutex> lock(m_overrideMutex);
    m_overrides.clear();
}

std::unordered_map<uint64_t, BlockType> TheIslandWorld::copyOverrides() const {
    std::shared_lock<std::shared_mutex> lock(m_overrideMutex);
    return m_overrides;
}

void TheIslandWorld::loadOverrides(const std::unordered_map<uint64_t, BlockType>& overrides) {
    std::unique_lock<std::shared_mutex> lock(m_overrideMutex);
    m_overrides = overrides;
}

int TheIslandWorld::getSurfaceYApprox(int x, int z) const {
    BiomeType b;
    return sampleBaseHeight(std::clamp(x, 0, WORLD_SIZE_X - 1), std::clamp(z, 0, WORLD_SIZE_Z - 1), b);
}

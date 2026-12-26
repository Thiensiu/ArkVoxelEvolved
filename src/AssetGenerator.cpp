#include "AssetGenerator.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

AssetGenerator::~AssetGenerator() {
    shutdown();
}

void AssetGenerator::init() {
    if (m_initialized) return;
    generateBlockAtlas();
    generateItemAtlas();
    loadSystemFont();
    compileShaders();
    m_initialized = true;
}

void AssetGenerator::shutdown() {
    if (!m_initialized) return;
    UnloadTexture(m_blockAtlas);
    UnloadTexture(m_itemAtlas);
    if (m_customFontLoaded) UnloadFont(m_font);
    UnloadShader(m_terrainShader);
    UnloadShader(m_waterShader);
    UnloadShader(m_instancedShader);
    m_initialized = false;
}

static uint32_t pxHash(int x, int y, uint32_t seed) {
    uint32_t h = seed ^ (static_cast<uint32_t>(x) * 374761393u) ^ (static_cast<uint32_t>(y) * 668265263u);
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

static Color shadePx(Color base, float mul) {
    auto clampU = [](float v) -> unsigned char {
        return static_cast<unsigned char>(std::clamp(static_cast<int>(std::round(v)), 0, 255));
    };
    return Color{clampU(base.r * mul), clampU(base.g * mul), clampU(base.b * mul), base.a};
}

static void setTilePx(Image& img, int tileX, int tileY, int lx, int ly, Color c) {
    int px = tileX * 16 + lx;
    int py = tileY * 16 + ly;
    if (px < 0 || py < 0 || px >= img.width || py >= img.height) return;
    Color* data = static_cast<Color*>(img.data);
    data[py * img.width + px] = c;
}

static void fillTileNoise(Image& img, int tileIdx, Color base, float variance, uint32_t seed) {
    int tx = tileIdx % 32;
    int ty = tileIdx / 32;
    for (int y = 0; y < 16; ++y) {
        for (int x = 0; x < 16; ++x) {
            float n = static_cast<float>(pxHash(x, y, seed) & 255u) / 255.0f;
            float m = 1.0f + (n * 2.0f - 1.0f) * variance;
            setTilePx(img, tx, ty, x, y, shadePx(base, m));
        }
    }
}

static void fillTileGrassSide(Image& img, int tileIdx, Color dirtCol, Color grassCol, uint32_t seed) {
    int tx = tileIdx % 32;
    int ty = tileIdx / 32;
    for (int y = 0; y < 16; ++y) {
        for (int x = 0; x < 16; ++x) {
            float n = static_cast<float>(pxHash(x, y, seed) & 255u) / 255.0f;
            int overhang = 3 + static_cast<int>(pxHash(x, 0, seed + 19) % 3);
            if (y < overhang) {
                Color gc = shadePx(grassCol, 0.88f + n * 0.24f);
                if (y == overhang - 1) gc = shadePx(gc, 0.84f);
                setTilePx(img, tx, ty, x, y, gc);
            } else {
                Color dc = shadePx(dirtCol, 0.85f + n * 0.28f);
                setTilePx(img, tx, ty, x, y, dc);
            }
        }
    }
}

static void fillTileBark(Image& img, int tileIdx, Color c1, Color c2, uint32_t seed) {
    int tx = tileIdx % 32;
    int ty = tileIdx / 32;
    for (int y = 0; y < 16; ++y) {
        for (int x = 0; x < 16; ++x) {
            float n = static_cast<float>(pxHash(x, y, seed) & 255u) / 255.0f;
            Color col = ((x % 3 == 0) || ((x + y / 4) % 5 == 0)) ? c2 : c1;
            setTilePx(img, tx, ty, x, y, shadePx(col, 0.88f + n * 0.24f));
        }
    }
}

static void fillTileRings(Image& img, int tileIdx, Color outer, Color inner, uint32_t seed) {
    int tx = tileIdx % 32;
    int ty = tileIdx / 32;
    for (int y = 0; y < 16; ++y) {
        for (int x = 0; x < 16; ++x) {
            int dx = std::max(std::abs(x - 7), std::abs(y - 7));
            float n = static_cast<float>(pxHash(x, y, seed) & 255u) / 255.0f;
            Color base = (dx >= 6) ? outer : ((dx % 2 == 0) ? inner : shadePx(inner, 0.88f));
            setTilePx(img, tx, ty, x, y, shadePx(base, 0.90f + n * 0.18f));
        }
    }
}

static void fillTileOre(Image& img, int tileIdx, Color stone, Color ore, Color highlight, uint32_t seed, bool rich) {
    fillTileNoise(img, tileIdx, stone, 0.14f, seed);
    int tx = tileIdx % 32;
    int ty = tileIdx / 32;
    for (int y = 2; y < 14; ++y) {
        for (int x = 2; x < 14; ++x) {
            uint32_t h = pxHash(x, y, seed + 99) % 100u;
            if (h < (rich ? 30u : 18u)) {
                setTilePx(img, tx, ty, x, y, ore);
                if (x + 1 < 14 && (h & 1u) == 0) setTilePx(img, tx, ty, x + 1, y, highlight);
            }
        }
    }
}

static void fillTileLeaves(Image& img, int tileIdx, Color c1, Color c2, uint32_t seed) {
    int tx = tileIdx % 32;
    int ty = tileIdx / 32;
    for (int y = 0; y < 16; ++y) {
        for (int x = 0; x < 16; ++x) {
            uint32_t h = pxHash(x, y, seed);
            if ((h % 9u) == 0u) {
                setTilePx(img, tx, ty, x, y, BLANK);
            } else {
                Color base = ((h & 2u) != 0) ? c1 : c2;
                float m = 0.85f + (static_cast<float>(h & 31u) / 31.0f) * 0.30f;
                setTilePx(img, tx, ty, x, y, shadePx(base, m));
            }
        }
    }
}

static void fillTileCrossPlant(Image& img, int tileIdx, Color stem, Color top, bool flower, uint32_t seed) {
    int tx = tileIdx % 32;
    int ty = tileIdx / 32;
    for (int y = 0; y < 16; ++y) {
        for (int x = 0; x < 16; ++x) {
            setTilePx(img, tx, ty, x, y, BLANK);
        }
    }
    for (int y = 4; y < 16; ++y) {
        for (int x = 2; x < 14; ++x) {
            uint32_t h = pxHash(x, y, seed);
            if (y > 9 && (x == 5 || x == 7 || x == 10 || (h % 5u == 0 && x > 3 && x < 12))) {
                setTilePx(img, tx, ty, x, y, shadePx(stem, 0.85f + (h % 20) * 0.015f));
            } else if (!flower && y >= 5 && (x == 4 || x == 7 || x == 11) && (h % 3u != 0)) {
                setTilePx(img, tx, ty, x, y, shadePx(top, 0.90f + (h % 15) * 0.015f));
            }
        }
    }
    if (flower) {
        for (int y = 2; y <= 7; ++y) {
            for (int x = 5; x <= 10; ++x) {
                if ((x == 7 || x == 8) && (y == 4 || y == 5)) {
                    setTilePx(img, tx, ty, x, y, {245, 225, 95, 255});
                } else if (std::abs(x - 7) + std::abs(y - 4) <= 3) {
                    setTilePx(img, tx, ty, x, y, top);
                }
            }
        }
    }
}

static void fillTileFramed(Image& img, int tileIdx, Color base, Color border, Color detail, uint32_t seed, bool tekGlow) {
    int tx = tileIdx % 32;
    int ty = tileIdx / 32;
    for (int y = 0; y < 16; ++y) {
        for (int x = 0; x < 16; ++x) {
            float n = static_cast<float>(pxHash(x, y, seed) & 63u) / 63.0f;
            bool isEdge = (x == 0 || y == 0 || x == 15 || y == 15);
            bool isDetail = (x == 3 || x == 12 || y == 3 || y == 12) && (x >= 3 && x <= 12 && y >= 3 && y <= 12);
            if (isEdge) {
                setTilePx(img, tx, ty, x, y, border);
            } else if (tekGlow && ((x == 7 || x == 8) && y >= 3 && y <= 12 || (y == 7 || y == 8) && x >= 3 && x <= 12)) {
                setTilePx(img, tx, ty, x, y, detail);
            } else if (!tekGlow && isDetail) {
                setTilePx(img, tx, ty, x, y, detail);
            } else {
                setTilePx(img, tx, ty, x, y, shadePx(base, 0.90f + n * 0.20f));
            }
        }
    }
}

void AssetGenerator::generateBlockAtlas() {
    Image img = GenImageColor(512, 256, BLANK);

    fillTileNoise(img, 0, {38, 38, 42, 255}, 0.16f, 10);
    fillTileNoise(img, 1, {42, 138, 210, 230}, 0.10f, 11);
    fillTileNoise(img, 2, {58, 105, 58, 235}, 0.12f, 12);
    fillTileNoise(img, 3, {245, 92, 22, 255}, 0.22f, 13);
    fillTileNoise(img, 4, {222, 202, 148, 255}, 0.10f, 14);
    fillTileNoise(img, 5, {126, 86, 52, 255}, 0.15f, 15);

    fillTileNoise(img, 6, {88, 168, 66, 255}, 0.14f, 16);
    fillTileGrassSide(img, 7, {126, 86, 52, 255}, {88, 168, 66, 255}, 17);
    fillTileNoise(img, 8, {58, 138, 52, 255}, 0.15f, 18);
    fillTileGrassSide(img, 9, {114, 78, 48, 255}, {58, 138, 52, 255}, 19);
    fillTileNoise(img, 10, {112, 92, 52, 255}, 0.15f, 20);
    fillTileGrassSide(img, 11, {118, 74, 46, 255}, {112, 92, 52, 255}, 21);
    fillTileNoise(img, 12, {88, 76, 52, 255}, 0.16f, 22);
    fillTileNoise(img, 13, {236, 244, 252, 255}, 0.06f, 23);
    fillTileGrassSide(img, 14, {128, 132, 138, 255}, {236, 244, 252, 255}, 24);
    fillTileNoise(img, 15, {158, 212, 245, 255}, 0.10f, 25);

    fillTileNoise(img, 16, {128, 132, 138, 255}, 0.15f, 26);
    fillTileNoise(img, 17, {178, 172, 152, 255}, 0.12f, 27);
    fillTileNoise(img, 18, {72, 74, 82, 255}, 0.15f, 28);
    fillTileNoise(img, 19, {54, 42, 40, 255}, 0.18f, 29);
    fillTileNoise(img, 20, {84, 88, 96, 255}, 0.18f, 30);
    fillTileOre(img, 21, {78, 82, 92, 255}, {115, 235, 255, 255}, {230, 250, 255, 255}, 31, true);
    fillTileNoise(img, 22, {125, 215, 85, 130}, 0.20f, 32);

    fillTileBark(img, 23, {118, 82, 46, 255}, {84, 56, 30, 255}, 33);
    fillTileRings(img, 24, {118, 82, 46, 255}, {178, 138, 86, 255}, 34);
    fillTileBark(img, 25, {126, 52, 34, 255}, {82, 32, 20, 255}, 35);
    fillTileRings(img, 26, {126, 52, 34, 255}, {176, 98, 62, 255}, 36);
    fillTileBark(img, 27, {86, 94, 62, 255}, {58, 64, 42, 255}, 37);

    fillTileLeaves(img, 28, {58, 145, 48, 255}, {40, 112, 34, 255}, 38);
    fillTileLeaves(img, 29, {48, 118, 46, 255}, {34, 88, 32, 255}, 39);
    fillTileLeaves(img, 30, {42, 102, 68, 255}, {28, 76, 48, 255}, 40);
    fillTileLeaves(img, 31, {185, 218, 218, 255}, {95, 138, 128, 255}, 41);
    fillTileLeaves(img, 32, {68, 115, 52, 255}, {48, 85, 36, 255}, 42);

    fillTileCrossPlant(img, 33, {72, 152, 52, 255}, {108, 188, 72, 255}, false, 43);
    fillTileCrossPlant(img, 34, {68, 142, 50, 255}, {225, 62, 68, 255}, true, 44);
    fillTileCrossPlant(img, 35, {68, 142, 50, 255}, {245, 215, 55, 255}, true, 45);
    fillTileCrossPlant(img, 36, {48, 118, 44, 255}, {185, 65, 215, 255}, true, 46);
    fillTileCrossPlant(img, 37, {215, 68, 82, 255}, {245, 105, 120, 255}, false, 47);
    fillTileCrossPlant(img, 38, {58, 135, 215, 255}, {105, 185, 245, 255}, false, 48);
    fillTileCrossPlant(img, 39, {48, 135, 68, 255}, {76, 175, 92, 255}, false, 49);

    fillTileOre(img, 40, {126, 130, 138, 255}, {188, 152, 82, 255}, {235, 205, 125, 255}, 50, false);
    fillTileOre(img, 41, {122, 126, 134, 255}, {225, 185, 65, 255}, {255, 235, 145, 255}, 51, true);
    fillTileOre(img, 42, {122, 132, 145, 255}, {165, 235, 255, 255}, {245, 255, 255, 255}, 52, true);
    fillTileOre(img, 43, {52, 48, 56, 255}, {30, 24, 38, 255}, {105, 78, 145, 255}, 53, true);
    fillTileOre(img, 44, {68, 72, 78, 255}, {24, 24, 28, 255}, {65, 72, 88, 255}, 54, true);
    fillTileOre(img, 45, {195, 205, 215, 255}, {240, 245, 255, 255}, {255, 255, 255, 255}, 55, true);

    fillTileFramed(img, 46, {188, 162, 92, 255}, {148, 124, 66, 255}, {210, 184, 108, 255}, 56, false);
    fillTileFramed(img, 47, {146, 102, 58, 255}, {102, 68, 36, 255}, {122, 82, 44, 255}, 57, false);
    fillTileFramed(img, 48, {136, 138, 144, 255}, {96, 98, 104, 255}, {158, 160, 166, 255}, 58, false);
    fillTileFramed(img, 49, {174, 184, 198, 255}, {112, 122, 136, 255}, {205, 214, 226, 255}, 59, false);
    fillTileFramed(img, 50, {54, 68, 86, 255}, {34, 44, 58, 255}, {72, 232, 255, 255}, 60, true);
    fillTileFramed(img, 51, {158, 222, 238, 155}, {195, 242, 252, 220}, {225, 250, 255, 200}, 61, false);
    fillTileFramed(img, 52, {128, 86, 48, 255}, {88, 56, 30, 255}, {175, 135, 85, 255}, 62, false);
    fillTileFramed(img, 53, {235, 155, 52, 255}, {165, 95, 32, 255}, {255, 230, 115, 255}, 63, true);
    fillTileFramed(img, 54, {152, 152, 158, 255}, {98, 98, 104, 255}, {215, 115, 52, 255}, 64, false);
    fillTileFramed(img, 55, {205, 168, 58, 255}, {132, 98, 34, 255}, {255, 220, 88, 255}, 65, true);
    fillTileFramed(img, 56, {232, 238, 245, 255}, {175, 185, 195, 255}, {145, 215, 245, 255}, 66, false);
    fillTileFramed(img, 57, {122, 88, 54, 255}, {84, 58, 34, 255}, {95, 175, 72, 255}, 67, false);
    fillTileFramed(img, 58, {135, 155, 185, 255}, {92, 112, 142, 255}, {175, 205, 235, 255}, 68, false);
    fillTileFramed(img, 59, {155, 122, 78, 255}, {108, 82, 48, 255}, {210, 68, 68, 255}, 69, false);
    fillTileFramed(img, 60, {68, 185, 96, 255}, {44, 115, 62, 255}, {145, 255, 175, 255}, 70, true);
    fillTileFramed(img, 61, {64, 145, 225, 255}, {42, 92, 155, 255}, {155, 225, 255, 255}, 71, true);
    fillTileFramed(img, 62, {215, 68, 64, 255}, {145, 42, 38, 255}, {255, 165, 125, 255}, 72, true);
    fillTileFramed(img, 63, {215, 185, 75, 255}, {145, 118, 42, 255}, {255, 235, 135, 255}, 73, true);
    fillTileFramed(img, 64, {132, 98, 62, 255}, {88, 62, 36, 255}, {195, 165, 105, 255}, 74, false);
    fillTileFramed(img, 65, {72, 225, 95, 255}, {45, 145, 60, 255}, {195, 255, 205, 255}, 75, true);

    m_blockAtlas = LoadTextureFromImage(img);
    SetTextureFilter(m_blockAtlas, TEXTURE_FILTER_POINT);
    UnloadImage(img);
}

Rectangle AssetGenerator::getBlockFaceRect(BlockType b, int face) const {
    int idx = 16;
    switch (b) {
        case BlockType::Bedrock: idx = 0; break;
        case BlockType::Water: idx = 1; break;
        case BlockType::SwampWater: idx = 2; break;
        case BlockType::Lava: idx = 3; break;
        case BlockType::Sand: idx = 4; break;
        case BlockType::Dirt: idx = 5; break;
        case BlockType::Grass: idx = (face == 0) ? 6 : ((face == 1) ? 5 : 7); break;
        case BlockType::JungleGrass: idx = (face == 0) ? 8 : ((face == 1) ? 5 : 9); break;
        case BlockType::RedwoodGrass: idx = (face == 0) ? 10 : ((face == 1) ? 5 : 11); break;
        case BlockType::Mud: idx = 12; break;
        case BlockType::Snow: idx = (face == 0) ? 13 : ((face == 1) ? 16 : 14); break;
        case BlockType::Ice: idx = 15; break;
        case BlockType::Stone: idx = 16; break;
        case BlockType::Limestone: idx = 17; break;
        case BlockType::Basalt: idx = 18; break;
        case BlockType::VolcanicRock: idx = 19; break;
        case BlockType::CaveStone: idx = 20; break;
        case BlockType::CaveCrystalWall: idx = 21; break;
        case BlockType::ToxicGas: idx = 22; break;
        case BlockType::WoodLog: idx = (face <= 1) ? 24 : 23; break;
        case BlockType::RedwoodTrunk: idx = (face <= 1) ? 26 : 25; break;
        case BlockType::MangroveLog: idx = (face <= 1) ? 24 : 27; break;
        case BlockType::Leaves: idx = 28; break;
        case BlockType::RedwoodLeaves: idx = 29; break;
        case BlockType::PineLeaves: idx = 30; break;
        case BlockType::SnowLeaves: idx = 31; break;
        case BlockType::MangroveLeaves: idx = 32; break;
        case BlockType::TallGrass: idx = 33; break;
        case BlockType::FlowerRed: idx = 34; break;
        case BlockType::FlowerYellow: idx = 35; break;
        case BlockType::BerryBush: idx = 36; break;
        case BlockType::CoralRed: idx = 37; break;
        case BlockType::CoralBlue: idx = 38; break;
        case BlockType::Kelp: idx = 39; break;
        case BlockType::MetalOre: idx = 40; break;
        case BlockType::RichMetalOre: idx = 41; break;
        case BlockType::CrystalOre: idx = 42; break;
        case BlockType::ObsidianOre: idx = 43; break;
        case BlockType::OilRock: idx = 44; break;
        case BlockType::SilicaPearl: idx = 45; break;
        case BlockType::ThatchFloor:
        case BlockType::ThatchWall: idx = 46; break;
        case BlockType::WoodFloor:
        case BlockType::WoodWall:
        case BlockType::TreePlatform:
        case BlockType::DoorFrame:
        case BlockType::DoorClosed:
        case BlockType::DoorOpen:
        case BlockType::StorageBoxBlock:
        case BlockType::CompostBinBlock:
        case BlockType::PreservingBinBlock:
        case BlockType::FeedingTroughBlock: idx = 47; break;
        case BlockType::StoneFloor:
        case BlockType::StoneWall:
        case BlockType::MortarBlock: idx = 48; break;
        case BlockType::MetalFloor:
        case BlockType::MetalWall:
        case BlockType::SmithyBlock:
        case BlockType::FabricatorBlock:
        case BlockType::IndustrialCookerBlock:
        case BlockType::CookingPotBlock:
        case BlockType::TurretBlock: idx = 49; break;
        case BlockType::TekFloor:
        case BlockType::TekWall:
        case BlockType::TekTerminal:
        case BlockType::TekReplicatorBlock:
        case BlockType::CloningChamberBlock:
        case BlockType::CryofridgeBlock:
        case BlockType::BossPortalPad: idx = 50; break;
        case BlockType::GreenhouseGlass: idx = 51; break;
        case BlockType::TorchBlock:
        case BlockType::CampfireBlock:
        case BlockType::ForgeBlock: idx = 53; break;
        case BlockType::GeneratorBlock:
        case BlockType::CableBlock:
        case BlockType::OutletBlock:
        case BlockType::LampBlock: idx = 55; break;
        case BlockType::FridgeBlock:
        case BlockType::AirConBlock: idx = 56; break;
        case BlockType::CropPlotSmall:
        case BlockType::CropPlotMed:
        case BlockType::CropPlotLarge:
        case BlockType::PlantSpeciesX: idx = 57; break;
        case BlockType::PipeIntake:
        case BlockType::PipeStraight:
        case BlockType::PipeTap:
        case BlockType::WaterReservoir: idx = 58; break;
        case BlockType::SleepingBagBlock:
        case BlockType::SimpleBedBlock:
        case BlockType::BunkBedBlock: idx = 59; break;
        case BlockType::ObeliskGreen: idx = 60; break;
        case BlockType::ObeliskBlue: idx = 61; break;
        case BlockType::ObeliskRed: idx = 62; break;
        case BlockType::ExplorerNoteChest:
        case BlockType::ArtifactPedestal: idx = 63; break;
        case BlockType::BeaverDamBlock: idx = 64; break;
        case BlockType::DeathCacheBlock: idx = 65; break;
        default: idx = 16; break;
    }
    int tx = idx % 32;
    int ty = idx / 32;
    return Rectangle{static_cast<float>(tx * 16), static_cast<float>(ty * 16), 16.0f, 16.0f};
}

void AssetGenerator::generateItemAtlas() {
    Image img = GenImageColor(256, 256, BLANK);
    Color* px = static_cast<Color*>(img.data);

    auto drawIconPx = [&](int idx, int x, int y, Color c) {
        int ox = (idx % 16) * 16;
        int oy = (idx / 16) * 16;
        if (x < 0 || y < 0 || x >= 16 || y >= 16) return;
        px[(oy + y) * 256 + (ox + x)] = c;
    };

    for (int idx = 0; idx < 256; ++idx) {
        int ox = (idx % 16) * 16;
        int oy = (idx / 16) * 16;
        if (idx >= 1 && idx <= 4) {
            Color headCol = (idx <= 2) ? Color{155, 158, 165, 255} : Color{210, 220, 232, 255};
            Color shaftCol = {135, 92, 52, 255};
            for (int i = 3; i <= 12; ++i) {
                drawIconPx(idx, i, 15 - i, shaftCol);
                drawIconPx(idx, i + 1, 15 - i, shadePx(shaftCol, 0.85f));
            }
            if (idx == 1 || idx == 3) {
                for (int i = 6; i <= 13; ++i) drawIconPx(idx, i, 3, headCol);
                for (int i = 3; i <= 9; ++i) drawIconPx(idx, 12, i, headCol);
            } else {
                for (int y = 2; y <= 7; ++y)
                    for (int x = 8; x <= 13; ++x)
                        drawIconPx(idx, x, y, headCol);
            }
        } else if (idx == 5) {
            for (int y = 6; y <= 14; ++y) drawIconPx(idx, 8, y, {125, 82, 46, 255});
            for (int y = 2; y <= 6; ++y)
                for (int x = 6; x <= 10; ++x)
                    drawIconPx(idx, x, y, (y < 4) ? Color{255, 225, 75, 255} : Color{255, 125, 35, 255});
        } else if (idx >= 6 && idx <= 9) {
            Color blade = (idx == 6) ? Color{165, 130, 82, 255} : (idx == 9 ? Color{135, 92, 52, 255} : Color{215, 225, 238, 255});
            for (int i = 2; i <= 13; ++i) {
                drawIconPx(idx, i, 15 - i, (i > 9 || idx == 8) ? blade : Color{130, 86, 48, 255});
                if (idx == 8 || idx == 9) drawIconPx(idx, i - 1, 15 - i, blade);
            }
        } else if (idx >= 10 && idx <= 18) {
            Color body = (idx == 18) ? Color{65, 220, 255, 255} : (idx >= 14 ? Color{78, 84, 94, 255} : Color{165, 122, 74, 255});
            if (idx == 11 || idx == 13) {
                for (int y = 2; y <= 13; ++y) {
                    int xOff = static_cast<int>(std::sin((y - 2) / 11.0f * 3.14159f) * 5.0f);
                    drawIconPx(idx, 5 + xOff, y, body);
                    drawIconPx(idx, 5, y, {215, 210, 195, 255});
                }
            } else {
                for (int x = 2; x <= 13; ++x) {
                    drawIconPx(idx, x, 7, body);
                    drawIconPx(idx, x, 8, shadePx(body, 0.8f));
                }
                for (int y = 8; y <= 12; ++y) {
                    drawIconPx(idx, 4, y, {125, 85, 52, 255});
                    drawIconPx(idx, 5, y, {125, 85, 52, 255});
                }
            }
        } else if (idx >= 71 && idx <= 74) {
            for (int y = 4; y <= 11; ++y) {
                for (int x = 4; x <= 11; ++x) {
                    if ((x - 7) * (x - 7) + (y - 7) * (y - 7) <= 18) {
                        drawIconPx(idx, x, y, WHITE);
                    }
                }
            }
            drawIconPx(idx, 7, 3, {72, 165, 62, 255});
            drawIconPx(idx, 8, 3, {72, 165, 62, 255});
        } else if (idx >= 75 && idx <= 86) {
            for (int y = 5; y <= 12; ++y)
                for (int x = 3; x <= 12; ++x)
                    drawIconPx(idx, x, y, ((x + y) % 5 == 0) ? Color{240, 230, 220, 255} : WHITE);
        } else if (idx >= 100 && idx <= 109) {
            for (int y = 3; y <= 12; ++y)
                for (int x = 4; x <= 11; ++x)
                    drawIconPx(idx, x, y, WHITE);
            for (int x = 6; x <= 9; ++x) drawIconPx(idx, x, 3, BLANK);
        } else if (idx >= 130 && idx <= 134) {
            for (int y = 2; y <= 13; ++y)
                for (int x = 2; x <= 13; ++x)
                    if (std::abs(x - 7) + std::abs(y - 7) <= 5)
                        drawIconPx(idx, x, y, WHITE);
        } else {
            for (int y = 3; y <= 12; ++y) {
                for (int x = 3; x <= 12; ++x) {
                    bool edge = (x == 3 || x == 12 || y == 3 || y == 12);
                    drawIconPx(idx, x, y, edge ? Color{200, 200, 205, 255} : WHITE);
                }
            }
        }
        (void)ox;
        (void)oy;
    }

    m_itemAtlas = LoadTextureFromImage(img);
    SetTextureFilter(m_itemAtlas, TEXTURE_FILTER_POINT);
    UnloadImage(img);
}

Rectangle AssetGenerator::getItemIconRect(int iconIndex) const {
    int idx = std::clamp(iconIndex, 0, 255);
    int tx = idx % 16;
    int ty = idx / 16;
    return Rectangle{static_cast<float>(tx * 16), static_cast<float>(ty * 16), 16.0f, 16.0f};
}

void AssetGenerator::loadSystemFont() {
    std::vector<int> cps;
    for (int c = 0x0020; c <= 0x007E; ++c) cps.push_back(c);
    for (int c = 0x00A0; c <= 0x024F; ++c) cps.push_back(c);
    for (int c = 0x1E00; c <= 0x1EFF; ++c) cps.push_back(c);
    cps.push_back(0x2022);
    cps.push_back(0x2192);
    cps.push_back(0x2194);
    cps.push_back(0x00B0);

    const char* candidates[] = {
        "C:/Windows/Fonts/tahoma.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf"
    };
    for (const char* path : candidates) {
        if (FileExists(path)) {
            m_font = LoadFontEx(path, 24, cps.data(), static_cast<int>(cps.size()));
            if (m_font.texture.id > 0) {
                SetTextureFilter(m_font.texture, TEXTURE_FILTER_BILINEAR);
                m_customFontLoaded = true;
                return;
            }
        }
    }
    m_font = GetFontDefault();
    m_customFontLoaded = false;
}

void AssetGenerator::compileShaders() {
    const char* terrainVS = R"GLSL(
#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec3 vertexNormal;
in vec4 vertexColor;
in vec2 vertexTexCoord2;

uniform mat4 mvp;
uniform mat4 matModel;
uniform float uTime;
uniform float uWindEnabled;

out vec3 fragWorldPos;
out vec2 fragTexCoord;
out vec2 fragTileOrigin;
out vec3 fragNormal;
out vec4 fragColor;

void main() {
    vec3 pos = vertexPosition;
    float tag = vertexColor.a;
    if (uWindEnabled > 0.5 && tag > 0.65 && tag < 0.88) {
        float h = fract(pos.y);
        if (h < 0.05) h = 1.0;
        float sway = sin(uTime * 2.4 + pos.x * 0.7 + pos.z * 0.5) * 0.10 * h;
        float swayZ = cos(uTime * 1.9 + pos.z * 0.8 + pos.x * 0.4) * 0.08 * h;
        pos.x += sway;
        pos.z += swayZ;
    }
    vec4 wp = matModel * vec4(pos, 1.0);
    fragWorldPos = wp.xyz;
    fragTexCoord = vertexTexCoord;
    fragTileOrigin = vertexTexCoord2;
    fragNormal = normalize(mat3(matModel) * vertexNormal);
    fragColor = vertexColor;
    gl_Position = mvp * vec4(pos, 1.0);
}
)GLSL";

    const char* terrainFS = R"GLSL(
#version 330
in vec3 fragWorldPos;
in vec2 fragTexCoord;
in vec2 fragTileOrigin;
in vec3 fragNormal;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform vec3 uSunDir;
uniform vec3 uSunColor;
uniform vec3 uAmbientColor;
uniform vec3 uFogColor;
uniform float uFogDist;
uniform vec3 uCamPos;
uniform float uAoEnabled;
uniform float uGreedyMode;

out vec4 finalColor;

void main() {
    vec2 uv = fragTexCoord;
    if (uGreedyMode > 0.5) {
        vec2 tileSize = vec2(16.0 / 512.0, 16.0 / 256.0);
        vec2 localUv = fract(fragTexCoord);
        uv = fragTileOrigin + tileSize * 0.006 + localUv * tileSize * 0.988;
    }
    vec4 texel = texture(texture0, uv);
    if (texel.a < 0.25) discard;

    float aoShade = mix(1.0, fragColor.r, uAoEnabled);
    float skyLight = fragColor.g;
    float torchLight = fragColor.b;
    float tag = fragColor.a;

    if (tag < 0.64) {
        vec3 glow = texel.rgb * (1.28 + 0.12 * sin(fragWorldPos.x + fragWorldPos.z)) * colDiffuse.rgb;
        float dist = length(fragWorldPos - uCamPos);
        float fogF = clamp((dist - uFogDist * 0.55) / (uFogDist * 0.48), 0.0, 0.75);
        finalColor = vec4(mix(glow, uFogColor, fogF), 1.0);
        return;
    }

    vec3 n = normalize(fragNormal);
    float ndotl = max(dot(n, normalize(uSunDir)), 0.0);
    vec3 direct = uSunColor * ndotl * skyLight;
    vec3 ambient = uAmbientColor * (0.35 + 0.65 * skyLight);
    vec3 torch = vec3(1.0, 0.72, 0.36) * torchLight * 0.92;
    vec3 lighting = (ambient + direct + torch) * aoShade;
    vec3 rgb = texel.rgb * colDiffuse.rgb * clamp(lighting, 0.08, 1.55);

    float dist = length(fragWorldPos - uCamPos);
    float fogF = clamp((dist - uFogDist * 0.52) / (uFogDist * 0.48), 0.0, 1.0);
    rgb = mix(rgb, uFogColor, fogF);

    finalColor = vec4(rgb, 1.0);
}
)GLSL";

    m_terrainShader = LoadShaderFromMemory(terrainVS, terrainFS);
    m_terrainShader.locs[SHADER_LOC_MATRIX_MVP] = GetShaderLocation(m_terrainShader, "mvp");
    m_terrainShader.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocation(m_terrainShader, "matModel");
    m_terrainShader.locs[SHADER_LOC_VERTEX_TEXCOORD02] = GetShaderLocationAttrib(m_terrainShader, "vertexTexCoord2");
    m_tTimeLoc = GetShaderLocation(m_terrainShader, "uTime");
    m_tSunDirLoc = GetShaderLocation(m_terrainShader, "uSunDir");
    m_tSunColorLoc = GetShaderLocation(m_terrainShader, "uSunColor");
    m_tAmbientLoc = GetShaderLocation(m_terrainShader, "uAmbientColor");
    m_tFogColorLoc = GetShaderLocation(m_terrainShader, "uFogColor");
    m_tFogDistLoc = GetShaderLocation(m_terrainShader, "uFogDist");
    m_tCamPosLoc = GetShaderLocation(m_terrainShader, "uCamPos");
    m_tWindLoc = GetShaderLocation(m_terrainShader, "uWindEnabled");
    m_tAoLoc = GetShaderLocation(m_terrainShader, "uAoEnabled");
    m_tGreedyLoc = GetShaderLocation(m_terrainShader, "uGreedyMode");

    const char* waterVS = R"GLSL(
#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec3 vertexNormal;
in vec4 vertexColor;
in vec2 vertexTexCoord2;

uniform mat4 mvp;
uniform mat4 matModel;
uniform float uTime;
uniform float uWaveEnabled;

out vec3 fragWorldPos;
out vec2 fragTexCoord;
out vec2 fragTileOrigin;
out vec3 fragNormal;
out vec4 fragColor;

void main() {
    vec3 pos = vertexPosition;
    vec3 n = vertexNormal;
    if (uWaveEnabled > 0.5) {
        float w = sin(pos.x * 0.85 + uTime * 2.6) * cos(pos.z * 0.75 + uTime * 2.1);
        pos.y += w * 0.06 - 0.08;
        n = normalize(vec3(-cos(pos.x * 0.85 + uTime * 2.6) * 0.08, 1.0, sin(pos.z * 0.75 + uTime * 2.1) * 0.08));
    } else {
        pos.y -= 0.08;
    }
    vec4 wp = matModel * vec4(pos, 1.0);
    fragWorldPos = wp.xyz;
    fragTexCoord = vertexTexCoord;
    fragTileOrigin = vertexTexCoord2;
    fragNormal = normalize(mat3(matModel) * n);
    fragColor = vertexColor;
    gl_Position = mvp * vec4(pos, 1.0);
}
)GLSL";

    const char* waterFS = R"GLSL(
#version 330
in vec3 fragWorldPos;
in vec2 fragTexCoord;
in vec2 fragTileOrigin;
in vec3 fragNormal;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec3 uSunDir;
uniform vec3 uSunColor;
uniform vec3 uFogColor;
uniform float uFogDist;
uniform vec3 uCamPos;
uniform float uTime;

out vec4 finalColor;

void main() {
    vec2 tileSize = vec2(16.0 / 512.0, 16.0 / 256.0);
    vec2 localUv = fract(fragTexCoord);
    vec2 uv = fragTileOrigin + tileSize * 0.006 + localUv * tileSize * 0.988;
    vec4 texel = texture(texture0, uv);
    vec3 V = normalize(uCamPos - fragWorldPos);
    vec3 N = normalize(fragNormal);
    vec3 L = normalize(uSunDir);
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), 48.0) * 0.65;
    float fresnel = pow(1.0 - max(dot(N, V), 0.0), 3.0);
    float shimmer = 0.92 + 0.08 * sin(fragWorldPos.x * 1.4 + uTime * 3.0);
    vec3 baseCol = texel.rgb * fragColor.g * shimmer + uSunColor * spec + vec3(0.18, 0.28, 0.36) * fresnel;
    float dist = length(fragWorldPos - uCamPos);
    float fogF = clamp((dist - uFogDist * 0.48) / (uFogDist * 0.52), 0.0, 1.0);
    vec3 rgb = mix(baseCol, uFogColor, fogF);
    float alpha = clamp(texel.a * (0.68 + 0.24 * fresnel), 0.45, 0.92);
    finalColor = vec4(rgb, alpha);
}
)GLSL";

    m_waterShader = LoadShaderFromMemory(waterVS, waterFS);
    m_waterShader.locs[SHADER_LOC_MATRIX_MVP] = GetShaderLocation(m_waterShader, "mvp");
    m_waterShader.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocation(m_waterShader, "matModel");
    m_waterShader.locs[SHADER_LOC_VERTEX_TEXCOORD02] = GetShaderLocationAttrib(m_waterShader, "vertexTexCoord2");
    m_wTimeLoc = GetShaderLocation(m_waterShader, "uTime");
    m_wSunDirLoc = GetShaderLocation(m_waterShader, "uSunDir");
    m_wSunColorLoc = GetShaderLocation(m_waterShader, "uSunColor");
    m_wFogColorLoc = GetShaderLocation(m_waterShader, "uFogColor");
    m_wFogDistLoc = GetShaderLocation(m_waterShader, "uFogDist");
    m_wCamPosLoc = GetShaderLocation(m_waterShader, "uCamPos");
    m_wWaveLoc = GetShaderLocation(m_waterShader, "uWaveEnabled");

    const char* instVS = R"GLSL(
#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;
in vec3 vertexNormal;
in vec4 vertexColor;
in mat4 instanceTransform;

uniform mat4 mvp;
uniform float uTime;
uniform float uWindEnabled;

out vec3 fragWorldPos;
out vec2 fragTexCoord;
out vec3 fragNormal;
out vec4 fragColor;

void main() {
    vec4 wp = instanceTransform * vec4(vertexPosition, 1.0);
    if (uWindEnabled > 0.5 && vertexPosition.y > 0.35) {
        wp.x += sin(uTime * 2.5 + wp.x * 0.6 + wp.z * 0.4) * 0.12;
        wp.z += cos(uTime * 2.0 + wp.z * 0.7) * 0.10;
    }
    fragWorldPos = wp.xyz;
    fragTexCoord = vertexTexCoord;
    fragNormal = normalize(mat3(instanceTransform) * vertexNormal);
    fragColor = vertexColor;
    gl_Position = mvp * wp;
}
)GLSL";

    const char* instFS = R"GLSL(
#version 330
in vec3 fragWorldPos;
in vec2 fragTexCoord;
in vec3 fragNormal;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform vec3 uSunDir;
uniform vec3 uSunColor;
uniform vec3 uAmbientColor;
uniform vec3 uFogColor;
uniform float uFogDist;
uniform vec3 uCamPos;

out vec4 finalColor;

void main() {
    vec4 texel = texture(texture0, fragTexCoord);
    if (texel.a < 0.25) discard;
    vec3 n = normalize(fragNormal);
    float ndotl = 0.45 + 0.55 * max(dot(n, normalize(uSunDir)), 0.0);
    vec3 lighting = uAmbientColor + uSunColor * ndotl;
    vec3 rgb = texel.rgb * colDiffuse.rgb * fragColor.rgb * clamp(lighting, 0.15, 1.45);
    float dist = length(fragWorldPos - uCamPos);
    float fogF = clamp((dist - uFogDist * 0.52) / (uFogDist * 0.48), 0.0, 1.0);
    rgb = mix(rgb, uFogColor, fogF);
    finalColor = vec4(rgb, 1.0);
}
)GLSL";

    m_instancedShader = LoadShaderFromMemory(instVS, instFS);
    m_instancedShader.locs[SHADER_LOC_MATRIX_MVP] = GetShaderLocation(m_instancedShader, "mvp");
    m_instancedShader.locs[SHADER_LOC_MATRIX_MODEL] = GetShaderLocationAttrib(m_instancedShader, "instanceTransform");
    m_iTimeLoc = GetShaderLocation(m_instancedShader, "uTime");
    m_iSunDirLoc = GetShaderLocation(m_instancedShader, "uSunDir");
    m_iSunColorLoc = GetShaderLocation(m_instancedShader, "uSunColor");
    m_iAmbientLoc = GetShaderLocation(m_instancedShader, "uAmbientColor");
    m_iFogColorLoc = GetShaderLocation(m_instancedShader, "uFogColor");
    m_iFogDistLoc = GetShaderLocation(m_instancedShader, "uFogDist");
    m_iCamPosLoc = GetShaderLocation(m_instancedShader, "uCamPos");
    m_iWindLoc = GetShaderLocation(m_instancedShader, "uWindEnabled");
}

void AssetGenerator::updateShaderUniforms(
    float timeSeconds, float timeOfDay, Vector3 camPos,
    float renderDistBlocks, bool windSway, bool waterShader,
    bool vertexAO, bool underwater, Vector3 playerAmbientTint
) const {
    float sunAngle = (timeOfDay - 0.25f) * 6.2831853f;
    Vector3 sunDir = {std::cos(sunAngle), std::sin(sunAngle), 0.32f};
    float sunElev = sunDir.y;

    Vector3 sunColor;
    Vector3 ambientColor;
    Vector3 fogColor;

    if (sunElev > 0.25f) {
        float t = std::clamp((sunElev - 0.25f) / 0.55f, 0.0f, 1.0f);
        sunColor = {1.05f - 0.03f * t, 0.85f + 0.13f * t, 0.65f + 0.30f * t};
        ambientColor = {0.42f + 0.10f * t, 0.48f + 0.08f * t, 0.55f + 0.08f * t};
        fogColor = {0.55f + 0.12f * t, 0.76f + 0.10f * t, 0.94f};
    } else if (sunElev > -0.10f) {
        float t = std::clamp((sunElev + 0.10f) / 0.35f, 0.0f, 1.0f);
        sunColor = {0.35f + 0.70f * t, 0.32f + 0.52f * t, 0.45f + 0.18f * t};
        ambientColor = {0.22f + 0.20f * t, 0.25f + 0.22f * t, 0.38f + 0.16f * t};
        fogColor = {0.24f + 0.68f * t, 0.22f + 0.42f * t, 0.36f + 0.24f * t};
    } else {
        sunDir = {-sunDir.x, -sunDir.y, -0.32f};
        sunColor = {0.24f, 0.34f, 0.58f};
        ambientColor = {0.16f, 0.20f, 0.34f};
        fogColor = {0.06f, 0.09f, 0.18f};
    }

    sunColor.x *= playerAmbientTint.x;
    sunColor.y *= playerAmbientTint.y;
    sunColor.z *= playerAmbientTint.z;

    if (underwater) {
        fogColor = {0.06f, 0.26f, 0.42f};
        renderDistBlocks *= 0.45f;
    }

    float windF = windSway ? 1.0f : 0.0f;
    float waveF = waterShader ? 1.0f : 0.0f;
    float aoF = vertexAO ? 1.0f : 0.0f;

    float sunD[3] = {sunDir.x, sunDir.y, sunDir.z};
    float sunC[3] = {sunColor.x, sunColor.y, sunColor.z};
    float ambC[3] = {ambientColor.x, ambientColor.y, ambientColor.z};
    float fogC[3] = {fogColor.x, fogColor.y, fogColor.z};
    float camP[3] = {camPos.x, camPos.y, camPos.z};

    SetShaderValue(m_terrainShader, m_tTimeLoc, &timeSeconds, SHADER_UNIFORM_FLOAT);
    SetShaderValue(m_terrainShader, m_tSunDirLoc, sunD, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_terrainShader, m_tSunColorLoc, sunC, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_terrainShader, m_tAmbientLoc, ambC, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_terrainShader, m_tFogColorLoc, fogC, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_terrainShader, m_tFogDistLoc, &renderDistBlocks, SHADER_UNIFORM_FLOAT);
    SetShaderValue(m_terrainShader, m_tCamPosLoc, camP, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_terrainShader, m_tWindLoc, &windF, SHADER_UNIFORM_FLOAT);
    SetShaderValue(m_terrainShader, m_tAoLoc, &aoF, SHADER_UNIFORM_FLOAT);

    SetShaderValue(m_waterShader, m_wTimeLoc, &timeSeconds, SHADER_UNIFORM_FLOAT);
    SetShaderValue(m_waterShader, m_wSunDirLoc, sunD, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_waterShader, m_wSunColorLoc, sunC, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_waterShader, m_wFogColorLoc, fogC, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_waterShader, m_wFogDistLoc, &renderDistBlocks, SHADER_UNIFORM_FLOAT);
    SetShaderValue(m_waterShader, m_wCamPosLoc, camP, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_waterShader, m_wWaveLoc, &waveF, SHADER_UNIFORM_FLOAT);

    SetShaderValue(m_instancedShader, m_iTimeLoc, &timeSeconds, SHADER_UNIFORM_FLOAT);
    SetShaderValue(m_instancedShader, m_iSunDirLoc, sunD, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_instancedShader, m_iSunColorLoc, sunC, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_instancedShader, m_iAmbientLoc, ambC, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_instancedShader, m_iFogColorLoc, fogC, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_instancedShader, m_iFogDistLoc, &renderDistBlocks, SHADER_UNIFORM_FLOAT);
    SetShaderValue(m_instancedShader, m_iCamPosLoc, camP, SHADER_UNIFORM_VEC3);
    SetShaderValue(m_instancedShader, m_iWindLoc, &windF, SHADER_UNIFORM_FLOAT);
}

void AssetGenerator::setTerrainGreedyMode(bool greedy) const {
    float g = greedy ? 1.0f : 0.0f;
    SetShaderValue(m_terrainShader, m_tGreedyLoc, &g, SHADER_UNIFORM_FLOAT);
}

void AssetGenerator::drawText(const char* text, float x, float y, float size, Color color) const {
    if (!text) return;
    DrawTextEx(m_font, text, Vector2{x, y}, size, 1.0f, color);
}

void AssetGenerator::drawTextShadow(const char* text, float x, float y, float size, Color color) const {
    if (!text) return;
    DrawTextEx(m_font, text, Vector2{x + 1.5f, y + 1.5f}, size, 1.0f, Color{10, 14, 20, 210});
    DrawTextEx(m_font, text, Vector2{x, y}, size, 1.0f, color);
}

float AssetGenerator::measureText(const char* text, float size) const {
    if (!text) return 0.0f;
    return MeasureTextEx(m_font, text, size, 1.0f).x;
}

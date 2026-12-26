#pragma once

#include "Types.hpp"
#include <raylib.h>

class AssetGenerator {
public:
    AssetGenerator() = default;
    ~AssetGenerator();

    void init();
    void shutdown();

    const Texture2D& getBlockAtlas() const { return m_blockAtlas; }
    const Texture2D& getItemAtlas() const { return m_itemAtlas; }
    const Font& getFont() const { return m_font; }
    const Shader& getTerrainShader() const { return m_terrainShader; }
    const Shader& getWaterShader() const { return m_waterShader; }
    const Shader& getInstancedShader() const { return m_instancedShader; }

    Rectangle getBlockFaceRect(BlockType b, int face) const;
    Rectangle getItemIconRect(int iconIndex) const;

    void updateShaderUniforms(float timeSeconds, float timeOfDay, Vector3 camPos,
                              float renderDistBlocks, bool windSway, bool waterShader,
                              bool vertexAO, bool underwater, Vector3 playerAmbientTint) const;
    void setTerrainGreedyMode(bool greedy) const;

    void drawText(const char* text, float x, float y, float size, Color color) const;
    void drawTextShadow(const char* text, float x, float y, float size, Color color) const;
    float measureText(const char* text, float size) const;

private:
    void generateBlockAtlas();
    void generateItemAtlas();
    void loadSystemFont();
    void compileShaders();

    Texture2D m_blockAtlas{};
    Texture2D m_itemAtlas{};
    Font m_font{};
    bool m_customFontLoaded = false;

    Shader m_terrainShader{};
    Shader m_waterShader{};
    Shader m_instancedShader{};

    int m_tTimeLoc = -1;
    int m_tSunDirLoc = -1;
    int m_tSunColorLoc = -1;
    int m_tAmbientLoc = -1;
    int m_tFogColorLoc = -1;
    int m_tFogDistLoc = -1;
    int m_tCamPosLoc = -1;
    int m_tWindLoc = -1;
    int m_tAoLoc = -1;
    int m_tGreedyLoc = -1;

    int m_wTimeLoc = -1;
    int m_wSunDirLoc = -1;
    int m_wSunColorLoc = -1;
    int m_wFogColorLoc = -1;
    int m_wFogDistLoc = -1;
    int m_wCamPosLoc = -1;
    int m_wWaveLoc = -1;

    int m_iTimeLoc = -1;
    int m_iSunDirLoc = -1;
    int m_iSunColorLoc = -1;
    int m_iAmbientLoc = -1;
    int m_iFogColorLoc = -1;
    int m_iFogDistLoc = -1;
    int m_iCamPosLoc = -1;
    int m_iWindLoc = -1;

    bool m_initialized = false;
};

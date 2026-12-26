#pragma once

#include "Types.hpp"
#include <raylib.h>
#include <array>

enum class SfxType {
    HitWood = 0,
    HitStone,
    HitMetal,
    HitFlesh,
    BowShoot,
    GunShoot,
    TekShoot,
    BolaThrow,
    EatDrink,
    CraftDone,
    LevelUp,
    DinoRoarLarge,
    DinoChirpSmall,
    DinoSonar,
    UiClick,
    UiAlert,
    BossSummon,
    COUNT
};

enum class MusicTrack {
    MenuDawn = 0,
    ExploreDay,
    Combat,
    BossFight,
    COUNT
};

enum class AmbientTrack {
    Ocean = 0,
    SnowWind,
    Swamp,
    CaveDrip,
    COUNT
};

class SoundGenerator {
public:
    SoundGenerator() = default;
    ~SoundGenerator();

    void init();
    void shutdown();
    void update(float dt, const AudioSettings& settings, BiomeType currentBiome, bool inCave,
                bool inCombat, bool inBossFight, float timeOfDay);

    void playSfx(SfxType type, const AudioSettings& settings, float pitchScale = 1.0f);
    void playDinoVocal(float scale, bool aggressive, const AudioSettings& settings);

private:
    Sound synthesizeTone(float duration, float fStart, float fEnd, float noiseMix, float harmonic, bool percussive);
    Music synthesizeLoopMusic(int trackId, float duration);
    Music synthesizeAmbientLoop(int trackId, float duration);

    std::array<Sound, static_cast<size_t>(SfxType::COUNT)> m_sfx{};
    std::array<Music, static_cast<size_t>(MusicTrack::COUNT)> m_music{};
    std::array<Music, static_cast<size_t>(AmbientTrack::COUNT)> m_ambient{};
    std::array<std::vector<uint8_t>, static_cast<size_t>(MusicTrack::COUNT)> m_musicWav;
    std::array<std::vector<uint8_t>, static_cast<size_t>(AmbientTrack::COUNT)> m_ambientWav;

    int m_activeMusic = -1;
    int m_activeAmbient = -1;
    float m_ambientDistantRoarTimer = 18.0f;
    bool m_initialized = false;
};

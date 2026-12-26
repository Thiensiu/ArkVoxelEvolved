#include "SoundGenerator.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <vector>

SoundGenerator::~SoundGenerator() {
    shutdown();
}

static float whiteNoise(uint32_t& state) {
    state = state * 1664525u + 1013904223u;
    return (static_cast<float>(state >> 8) / 8388607.5f) - 1.0f;
}

Sound SoundGenerator::synthesizeTone(float duration, float fStart, float fEnd, float noiseMix, float harmonic, bool percussive) {
    const int sampleRate = 22050;
    int count = std::max(256, static_cast<int>(duration * sampleRate));
    std::vector<short> buf(static_cast<size_t>(count));
    double phase = 0.0;
    uint32_t rng = 987654321u;

    for (int i = 0; i < count; ++i) {
        float t = static_cast<float>(i) / static_cast<float>(count);
        float freq = fStart + (fEnd - fStart) * t;
        phase += 6.283185307 * freq / static_cast<double>(sampleRate);
        float tone = static_cast<float>(std::sin(phase) + harmonic * std::sin(phase * 2.0) + (harmonic * 0.5f) * std::sin(phase * 3.0));
        float n = whiteNoise(rng);
        float env = percussive ? std::exp(-t * 5.5f) : (std::sin(t * 3.14159f) * (1.0f - 0.35f * t));
        float attack = std::min(1.0f, t * 40.0f);
        float sample = (tone * (1.0f - noiseMix) + n * noiseMix) * env * attack * 0.45f;
        buf[static_cast<size_t>(i)] = static_cast<short>(std::clamp(sample, -1.0f, 1.0f) * 32767.0f);
    }

    Wave w{};
    w.frameCount = static_cast<unsigned int>(count);
    w.sampleRate = sampleRate;
    w.sampleSize = 16;
    w.channels = 1;
    w.data = MemAlloc(static_cast<unsigned int>(count * sizeof(short)));
    std::memcpy(w.data, buf.data(), static_cast<size_t>(count) * sizeof(short));
    Sound s = LoadSoundFromWave(w);
    UnloadWave(w);
    return s;
}

static void buildLoopSound(std::vector<short>& pcm, int sampleRate, int count, int trackId, bool isAmbient) {
    pcm.resize(static_cast<size_t>(count));
    uint32_t rng = static_cast<uint32_t>(12345 + trackId * 7919);
    float lp = 0.0f;

    static const float scaleNotes[4][8] = {
        {146.83f, 174.61f, 220.00f, 261.63f, 293.66f, 261.63f, 220.00f, 196.00f},
        {164.81f, 196.00f, 246.94f, 293.66f, 329.63f, 293.66f, 246.94f, 220.00f},
        {110.00f, 130.81f, 146.83f, 164.81f, 110.00f, 155.56f, 146.83f, 130.81f},
        {98.00f, 116.54f, 130.81f, 146.83f, 174.61f, 164.81f, 146.83f, 116.54f}
    };

    double p1 = 0.0, p2 = 0.0, p3 = 0.0;
    for (int i = 0; i < count; ++i) {
        float t = static_cast<float>(i) / static_cast<float>(sampleRate);
        float loopEnv = 1.0f;
        if (i < 400) loopEnv = static_cast<float>(i) / 400.0f;
        else if (i > count - 400) loopEnv = static_cast<float>(count - i) / 400.0f;

        float val = 0.0f;
        if (isAmbient) {
            float n = whiteNoise(rng);
            float cutoff = (trackId == 0) ? 0.06f : ((trackId == 1) ? 0.11f : ((trackId == 2) ? 0.15f : 0.03f));
            lp = lp + cutoff * (n - lp);
            if (trackId == 0) {
                float surf = 0.4f + 0.6f * (0.5f + 0.5f * std::sin(t * 0.85f));
                val = lp * surf * 0.85f;
            } else if (trackId == 1) {
                float gust = 0.35f + 0.65f * (0.5f + 0.5f * std::sin(t * 0.6f + std::sin(t * 0.25f)));
                p1 += 6.2831853 * (160.0 + 45.0 * std::sin(t * 0.5)) / sampleRate;
                val = (lp * 0.7f + static_cast<float>(std::sin(p1)) * 0.08f) * gust;
            } else if (trackId == 2) {
                float chirpGate = std::max(0.0f, std::sin(t * 4.5f)) * std::max(0.0f, std::sin(t * 17.0f));
                p1 += 6.2831853 * 2400.0 / sampleRate;
                val = lp * 0.45f + static_cast<float>(std::sin(p1)) * chirpGate * 0.09f;
            } else {
                float drip = std::max(0.0f, std::sin(t * 1.8f));
                drip = std::pow(drip, 24.0f);
                p1 += 6.2831853 * (580.0 + 200.0 * drip) / sampleRate;
                val = lp * 0.35f + static_cast<float>(std::sin(p1)) * drip * 0.18f;
            }
        } else {
            int beat = static_cast<int>(t * (trackId >= 2 ? 2.2f : 1.0f)) % 8;
            float f = scaleNotes[std::clamp(trackId, 0, 3)][beat];
            float beatLocal = std::fmod(t * (trackId >= 2 ? 2.2f : 1.0f), 1.0f);
            float noteEnv = std::exp(-beatLocal * (trackId >= 2 ? 2.8f : 1.6f));
            p1 += 6.2831853 * f / sampleRate;
            p2 += 6.2831853 * (f * 0.5f) / sampleRate;
            p3 += 6.2831853 * (f * 1.5f) / sampleRate;
            float pad = static_cast<float>(std::sin(p1) * 0.35 + std::sin(p2) * 0.30 + std::sin(p3) * 0.15) * noteEnv;
            float drum = 0.0f;
            if (trackId >= 2 && beatLocal < 0.18f) {
                drum = std::sin(beatLocal * 60.0f) * std::exp(-beatLocal * 18.0f) * 0.35f;
            }
            val = (pad + drum) * 0.36f;
        }
        pcm[static_cast<size_t>(i)] = static_cast<short>(std::clamp(val * loopEnv, -1.0f, 1.0f) * 32767.0f);
    }
}

static void packWavMemory(std::vector<uint8_t>& out, const std::vector<short>& pcm, uint32_t sampleRate) {
    uint32_t dataBytes = static_cast<uint32_t>(pcm.size() * sizeof(short));
    uint32_t riffSize = 36u + dataBytes;
    out.resize(44u + dataBytes);
    auto writeU32 = [&](size_t off, uint32_t v) {
        out[off + 0] = static_cast<uint8_t>(v & 0xFFu);
        out[off + 1] = static_cast<uint8_t>((v >> 8) & 0xFFu);
        out[off + 2] = static_cast<uint8_t>((v >> 16) & 0xFFu);
        out[off + 3] = static_cast<uint8_t>((v >> 24) & 0xFFu);
    };
    auto writeU16 = [&](size_t off, uint16_t v) {
        out[off + 0] = static_cast<uint8_t>(v & 0xFFu);
        out[off + 1] = static_cast<uint8_t>((v >> 8) & 0xFFu);
    };
    std::memcpy(out.data() + 0, "RIFF", 4);
    writeU32(4, riffSize);
    std::memcpy(out.data() + 8, "WAVE", 4);
    std::memcpy(out.data() + 12, "fmt ", 4);
    writeU32(16, 16u);
    writeU16(20, 1u);
    writeU16(22, 1u);
    writeU32(24, sampleRate);
    writeU32(28, sampleRate * 2u);
    writeU16(32, 2u);
    writeU16(34, 16u);
    std::memcpy(out.data() + 36, "data", 4);
    writeU32(40, dataBytes);
    std::memcpy(out.data() + 44, pcm.data(), dataBytes);
}

void SoundGenerator::init() {
    if (m_initialized) return;
    if (!IsAudioDeviceReady()) {
        InitAudioDevice();
    }

    m_sfx[static_cast<size_t>(SfxType::HitWood)] = synthesizeTone(0.14f, 190.0f, 95.0f, 0.45f, 0.2f, true);
    m_sfx[static_cast<size_t>(SfxType::HitStone)] = synthesizeTone(0.12f, 480.0f, 220.0f, 0.65f, 0.3f, true);
    m_sfx[static_cast<size_t>(SfxType::HitMetal)] = synthesizeTone(0.24f, 1180.0f, 890.0f, 0.15f, 0.55f, true);
    m_sfx[static_cast<size_t>(SfxType::HitFlesh)] = synthesizeTone(0.12f, 160.0f, 75.0f, 0.55f, 0.1f, true);
    m_sfx[static_cast<size_t>(SfxType::BowShoot)] = synthesizeTone(0.16f, 520.0f, 180.0f, 0.25f, 0.15f, true);
    m_sfx[static_cast<size_t>(SfxType::GunShoot)] = synthesizeTone(0.22f, 220.0f, 55.0f, 0.85f, 0.2f, true);
    m_sfx[static_cast<size_t>(SfxType::TekShoot)] = synthesizeTone(0.22f, 1450.0f, 380.0f, 0.10f, 0.45f, true);
    m_sfx[static_cast<size_t>(SfxType::BolaThrow)] = synthesizeTone(0.28f, 320.0f, 640.0f, 0.20f, 0.2f, false);
    m_sfx[static_cast<size_t>(SfxType::EatDrink)] = synthesizeTone(0.18f, 280.0f, 440.0f, 0.35f, 0.1f, true);
    m_sfx[static_cast<size_t>(SfxType::CraftDone)] = synthesizeTone(0.26f, 523.0f, 784.0f, 0.08f, 0.25f, false);
    m_sfx[static_cast<size_t>(SfxType::LevelUp)] = synthesizeTone(0.65f, 392.0f, 784.0f, 0.05f, 0.35f, false);
    m_sfx[static_cast<size_t>(SfxType::DinoRoarLarge)] = synthesizeTone(0.62f, 135.0f, 62.0f, 0.48f, 0.45f, false);
    m_sfx[static_cast<size_t>(SfxType::DinoChirpSmall)] = synthesizeTone(0.22f, 680.0f, 940.0f, 0.12f, 0.2f, true);
    m_sfx[static_cast<size_t>(SfxType::DinoSonar)] = synthesizeTone(0.45f, 780.0f, 1180.0f, 0.05f, 0.15f, false);
    m_sfx[static_cast<size_t>(SfxType::UiClick)] = synthesizeTone(0.05f, 720.0f, 540.0f, 0.08f, 0.1f, true);
    m_sfx[static_cast<size_t>(SfxType::UiAlert)] = synthesizeTone(0.24f, 660.0f, 880.0f, 0.05f, 0.2f, true);
    m_sfx[static_cast<size_t>(SfxType::BossSummon)] = synthesizeTone(1.10f, 110.0f, 48.0f, 0.35f, 0.55f, false);

    const int sr = 22050;
    for (int i = 0; i < static_cast<int>(MusicTrack::COUNT); ++i) {
        std::vector<short> pcm;
        buildLoopSound(pcm, sr, sr * 8, i, false);
        packWavMemory(m_musicWav[i], pcm, static_cast<uint32_t>(sr));
        m_music[i] = LoadMusicStreamFromMemory(".wav", m_musicWav[i].data(), static_cast<int>(m_musicWav[i].size()));
        m_music[i].looping = true;
    }

    for (int i = 0; i < static_cast<int>(AmbientTrack::COUNT); ++i) {
        std::vector<short> pcm;
        buildLoopSound(pcm, sr, sr * 6, i, true);
        packWavMemory(m_ambientWav[i], pcm, static_cast<uint32_t>(sr));
        m_ambient[i] = LoadMusicStreamFromMemory(".wav", m_ambientWav[i].data(), static_cast<int>(m_ambientWav[i].size()));
        m_ambient[i].looping = true;
    }

    m_initialized = true;
}

void SoundGenerator::shutdown() {
    if (!m_initialized) return;
    for (auto& s : m_sfx) {
        if (s.frameCount > 0) UnloadSound(s);
    }
    for (auto& m : m_music) {
        if (m.frameCount > 0) UnloadMusicStream(m);
    }
    for (auto& a : m_ambient) {
        if (a.frameCount > 0) UnloadMusicStream(a);
    }
    if (IsAudioDeviceReady()) CloseAudioDevice();
    m_initialized = false;
}

void SoundGenerator::update(float dt, const AudioSettings& settings, BiomeType currentBiome, bool inCave,
                            bool inCombat, bool inBossFight, float timeOfDay) {
    if (!m_initialized) return;
    SetMasterVolume(std::clamp(settings.masterVolume, 0.0f, 1.0f));

    int desiredMusic = static_cast<int>(MusicTrack::ExploreDay);
    if (inBossFight) desiredMusic = static_cast<int>(MusicTrack::BossFight);
    else if (inCombat) desiredMusic = static_cast<int>(MusicTrack::Combat);
    else if (timeOfDay < 0.30f || timeOfDay > 0.72f) desiredMusic = static_cast<int>(MusicTrack::MenuDawn);

    if (desiredMusic != m_activeMusic) {
        if (m_activeMusic >= 0 && m_music[m_activeMusic].frameCount > 0) {
            StopMusicStream(m_music[m_activeMusic]);
        }
        m_activeMusic = desiredMusic;
        if (m_music[m_activeMusic].frameCount > 0) {
            PlayMusicStream(m_music[m_activeMusic]);
        }
    }
    if (m_activeMusic >= 0 && m_music[m_activeMusic].frameCount > 0) {
        SetMusicVolume(m_music[m_activeMusic], settings.musicVolume * 0.55f);
        UpdateMusicStream(m_music[m_activeMusic]);
    }

    int desiredAmbient = static_cast<int>(AmbientTrack::Ocean);
    if (inCave) desiredAmbient = static_cast<int>(AmbientTrack::CaveDrip);
    else if (currentBiome == BiomeType::SnowBiome) desiredAmbient = static_cast<int>(AmbientTrack::SnowWind);
    else if (currentBiome == BiomeType::WrithingSwamp) desiredAmbient = static_cast<int>(AmbientTrack::Swamp);

    if (desiredAmbient != m_activeAmbient) {
        if (m_activeAmbient >= 0 && m_ambient[m_activeAmbient].frameCount > 0) {
            StopMusicStream(m_ambient[m_activeAmbient]);
        }
        m_activeAmbient = desiredAmbient;
        if (m_ambient[m_activeAmbient].frameCount > 0) {
            PlayMusicStream(m_ambient[m_activeAmbient]);
        }
    }
    if (m_activeAmbient >= 0 && m_ambient[m_activeAmbient].frameCount > 0) {
        SetMusicVolume(m_ambient[m_activeAmbient], settings.ambientVolume * 0.45f);
        UpdateMusicStream(m_ambient[m_activeAmbient]);
    }

    m_ambientDistantRoarTimer -= dt;
    if (m_ambientDistantRoarTimer <= 0.0f) {
        m_ambientDistantRoarTimer = 22.0f + static_cast<float>(std::rand() % 20);
        if (!inCave && settings.ambientVolume > 0.05f && settings.dinoVolume > 0.05f) {
            auto& s = m_sfx[static_cast<size_t>(SfxType::DinoRoarLarge)];
            SetSoundVolume(s, settings.ambientVolume * 0.25f);
            SetSoundPitch(s, 0.72f + static_cast<float>(std::rand() % 25) * 0.01f);
            PlaySound(s);
        }
    }
}

void SoundGenerator::playSfx(SfxType type, const AudioSettings& settings, float pitchScale) {
    if (!m_initialized) return;
    size_t idx = static_cast<size_t>(type);
    if (idx >= m_sfx.size() || m_sfx[idx].frameCount == 0) return;
    float vol = settings.sfxVolume;
    if (type == SfxType::UiClick || type == SfxType::UiAlert) vol = settings.uiVolume;
    else if (type == SfxType::DinoRoarLarge || type == SfxType::DinoChirpSmall || type == SfxType::DinoSonar) vol = settings.dinoVolume;
    SetSoundVolume(m_sfx[idx], std::clamp(vol, 0.0f, 1.0f));
    SetSoundPitch(m_sfx[idx], std::clamp(pitchScale, 0.4f, 2.2f));
    PlaySound(m_sfx[idx]);
}

void SoundGenerator::playDinoVocal(float scale, bool aggressive, const AudioSettings& settings) {
    if (!m_initialized) return;
    SfxType t = (scale < 0.85f && !aggressive) ? SfxType::DinoChirpSmall : SfxType::DinoRoarLarge;
    float pitch = std::clamp(1.45f - scale * 0.28f, 0.55f, 1.85f);
    playSfx(t, settings, pitch);
}

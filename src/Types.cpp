#include "Types.hpp"
#include <algorithm>
#include <cmath>

void HostSettings::applyPreset(DifficultyPreset p) {
    preset = p;
    if (p == DifficultyPreset::Easy) {
        difficultyOffset = 0.2f;
        xpMultiplier = 2.0f;
        tamingSpeed = 4.0f;
        harvestAmount = 3.0f;
        dinoCount = 0.85f;
        playerFoodDrain = 0.7f;
        playerWaterDrain = 0.7f;
        playerStaminaDrain = 0.75f;
        eggHatchSpeed = 8.0f;
        babyMatureSpeed = 8.0f;
        matingInterval = 2.0f;
        dayCycleSpeed = 1.0f;
        dayTimeSpeed = 0.8f;
        nightTimeSpeed = 1.5f;
        singleplayerSettings = true;
    } else if (p == DifficultyPreset::Medium) {
        difficultyOffset = 0.5f;
        xpMultiplier = 1.5f;
        tamingSpeed = 2.5f;
        harvestAmount = 2.0f;
        dinoCount = 1.0f;
        playerFoodDrain = 0.9f;
        playerWaterDrain = 0.9f;
        playerStaminaDrain = 0.9f;
        eggHatchSpeed = 5.0f;
        babyMatureSpeed = 5.0f;
        matingInterval = 1.5f;
        dayCycleSpeed = 1.0f;
        dayTimeSpeed = 1.0f;
        nightTimeSpeed = 1.3f;
        singleplayerSettings = true;
    } else if (p == DifficultyPreset::HardOfficial) {
        difficultyOffset = 1.0f;
        xpMultiplier = 1.0f;
        tamingSpeed = 1.0f;
        harvestAmount = 1.0f;
        dinoCount = 1.0f;
        playerFoodDrain = 1.0f;
        playerWaterDrain = 1.0f;
        playerStaminaDrain = 1.0f;
        eggHatchSpeed = 1.0f;
        babyMatureSpeed = 1.0f;
        matingInterval = 1.0f;
        dayCycleSpeed = 1.0f;
        dayTimeSpeed = 1.0f;
        nightTimeSpeed = 1.0f;
        singleplayerSettings = false;
    }
}

int HostSettings::getMaxWildDinoLevel() const {
    return std::max(30, static_cast<int>(std::round(difficultyOffset * 150.0f)));
}

int HostSettings::getMaxWildTekLevel() const {
    return std::max(36, static_cast<int>(std::round(getMaxWildDinoLevel() * 1.2f)));
}

void PlayerStats::recalcCaps() {
    maxHealth = 100.0f + ptsHealth * 10.0f;
    maxStamina = 100.0f + ptsStamina * 10.0f;
    maxOxygen = 100.0f + ptsOxygen * 20.0f;
    maxFood = 100.0f + ptsFood * 10.0f;
    maxWater = 100.0f + ptsWater * 10.0f;
    maxWeight = 100.0f + ptsWeight * 10.0f;
    meleeMult = 1.0f + ptsMelee * 0.05f;
    speedMult = 1.0f + ptsSpeed * 0.015f;
    fortitude = ptsFortitude * 2.0f;
    craftingSkill = 1.0f + ptsCrafting * 0.10f;
    maxTorpor = 200.0f + fortitude * 2.0f;
    health = std::min(health, maxHealth);
    stamina = std::min(stamina, maxStamina);
    oxygen = std::min(oxygen, maxOxygen);
    food = std::min(food, maxFood);
    water = std::min(water, maxWater);
    xpToNext = 80.0f + std::pow(static_cast<float>(level), 1.65f) * 32.0f;
}

Color getQualityColor(ItemQuality q) {
    switch (q) {
        case ItemQuality::Primitive: return {175, 180, 185, 255};
        case ItemQuality::Ramshackle: return {72, 210, 96, 255};
        case ItemQuality::Apprentice: return {76, 152, 255, 255};
        case ItemQuality::Journeyman: return {182, 92, 255, 255};
        case ItemQuality::Mastercraft: return {245, 210, 66, 255};
        case ItemQuality::Ascendant: return {64, 240, 245, 255};
    }
    return WHITE;
}

std::string getQualityName(ItemQuality q) {
    switch (q) {
        case ItemQuality::Primitive: return "Primitive";
        case ItemQuality::Ramshackle: return "Ramshackle";
        case ItemQuality::Apprentice: return "Apprentice";
        case ItemQuality::Journeyman: return "Journeyman";
        case ItemQuality::Mastercraft: return "Mastercraft";
        case ItemQuality::Ascendant: return "Ascendant";
    }
    return "Primitive";
}

std::string getBiomeName(BiomeType b) {
    switch (b) {
        case BiomeType::Ocean: return "Biển Nông";
        case BiomeType::DeepOcean: return "Đại Dương Sâu";
        case BiomeType::SouthBeach: return "Bờ Biển Nhiệt Đới";
        case BiomeType::Jungle: return "Rừng Rậm Nhiệt Đới";
        case BiomeType::RedwoodForest: return "Rừng Hồng Sam";
        case BiomeType::WrithingSwamp: return "Đầm Lầy Quằn Quại";
        case BiomeType::EasternPlains: return "Đồng Bằng Phía Đông";
        case BiomeType::MountainFoot: return "Chân Núi Tài Nguyên";
        case BiomeType::Volcano: return "Núi Lửa Trung Tâm";
        case BiomeType::SnowBiome: return "Vùng Tuyết Phía Bắc";
        case BiomeType::HerbivoreIsland: return "Đảo Ăn Cỏ";
        case BiomeType::CarnoIsland: return "Đảo Tử Thần";
        case BiomeType::HiddenLake: return "Thung Lũng Hồ Ẩn";
        case BiomeType::CaveInterior: return "Hang Động Cổ Vật";
        case BiomeType::TekCave: return "Tek Cave";
        default: return "The Island";
    }
}

std::string getKibbleName(KibbleTier k) {
    switch (k) {
        case KibbleTier::Basic: return "Basic Kibble";
        case KibbleTier::Simple: return "Simple Kibble";
        case KibbleTier::Regular: return "Regular Kibble";
        case KibbleTier::Superior: return "Superior Kibble";
        case KibbleTier::Exceptional: return "Exceptional Kibble";
        case KibbleTier::Extraordinary: return "Extraordinary Kibble";
        default: return "None";
    }
}

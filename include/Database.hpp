#pragma once

#include "Types.hpp"
#include <array>
#include <string>
#include <vector>

struct ItemInfo {
    ItemId id = ItemId::None;
    std::string name;
    std::string desc;
    ItemCategory category = ItemCategory::Resource;
    float weight = 0.5f;
    int maxStack = 100;
    float spoilSeconds = 0.0f;
    ItemId spoilInto = ItemId::None;
    float foodRestore = 0.0f;
    float waterRestore = 0.0f;
    float hpRestore = 0.0f;
    float stamRestore = 0.0f;
    float torporDelta = 0.0f;
    float damage = 0.0f;
    float torporDamage = 0.0f;
    float toolPower = 1.0f;
    float armorValue = 0.0f;
    ArmorSlot armorSlot = ArmorSlot::None;
    ArmorMaterial armorMaterial = ArmorMaterial::None;
    float hypoInsulation = 0.0f;
    float hyperInsulation = 0.0f;
    BlockType placesBlock = BlockType::Air;
    DinoSpeciesId saddleSpecies = DinoSpeciesId::COUNT;
    KibbleTier kibbleTier = KibbleTier::None;
    int iconIndex = 0;
    Color iconColor = WHITE;
};

struct RecipeIngredient {
    ItemId item = ItemId::None;
    int count = 1;
};

struct CraftingRecipe {
    int id = 0;
    ItemId output = ItemId::None;
    int outputCount = 1;
    CraftingStation station = CraftingStation::Inventory;
    EngramTier tier = EngramTier::Thatch;
    int unlockLevel = 1;
    int epCost = 0;
    float craftTime = 1.0f;
    bool requiresBossUnlock = false;
    std::vector<RecipeIngredient> ingredients;
};

struct DinoSpeciesInfo {
    DinoSpeciesId id = DinoSpeciesId::Dodo;
    std::string name;
    std::string title;
    std::string dossier;
    DinoArchetype archetype = DinoArchetype::SmallBiped;
    DinoDiet diet = DinoDiet::Herbivore;
    TameMethod tameMethod = TameMethod::Knockout;
    KibbleTier kibble = KibbleTier::Basic;
    ItemId preferredFood = ItemId::Mejoberry;
    ItemId saddleItem = ItemId::None;
    int saddleLevel = 0;
    bool rideable = false;
    bool flyer = false;
    bool swimmer = false;
    bool amphibious = false;
    bool shoulderPet = false;
    bool climber = false;
    bool bolaAble = false;
    bool alpha = false;
    bool tek = false;
    bool boss = false;
    bool aggressive = false;
    bool packBonus = false;
    bool thief = false;
    bool ambusher = false;
    bool platformSaddle = false;
    float baseScale = 1.0f;
    float baseHP = 100.0f;
    float baseStamina = 100.0f;
    float baseWeight = 150.0f;
    float baseDamage = 15.0f;
    float baseTorpor = 120.0f;
    float walkSpeed = 4.0f;
    float sprintSpeed = 8.0f;
    float tameAffinity = 150.0f;
    std::string lmbDesc = "Tấn công cơ bản";
    std::string rmbDesc = "Kỹ năng phụ";
    std::string cDesc = "Kỹ năng đặc biệt";
    ItemId trophyDrop = ItemId::None;
    Color bodyColor = {120, 150, 90, 255};
    Color secondaryColor = {85, 110, 65, 255};
    Color accentColor = {210, 175, 80, 255};
    uint32_t biomeMask = 0;
};

struct BossTributeRequirement {
    DinoSpeciesId boss = DinoSpeciesId::BroodmotherLysrix;
    BossDifficulty difficulty = BossDifficulty::Gamma;
    int minPlayerLevel = 30;
    int elementReward = 10;
    std::vector<ItemId> requiredArtifacts;
    std::vector<RecipeIngredient> requiredTrophies;
};

class Database {
public:
    static Database& instance();

    void init();

    const ItemInfo& getItem(ItemId id) const;
    const std::vector<CraftingRecipe>& getRecipes() const { return m_recipes; }
    const CraftingRecipe* findRecipeByOutput(ItemId out) const;
    const DinoSpeciesInfo& getDino(DinoSpeciesId id) const;

    const std::vector<SpawnRegion>& getSpawnRegions() const { return m_spawnRegions; }
    const std::vector<ArtifactCaveInfo>& getCaves() const { return m_caves; }
    const std::vector<MountainInfo>& getMountains() const { return m_mountains; }
    const std::vector<ObeliskInfo>& getObelisks() const { return m_obelisks; }
    const std::vector<ExplorerNoteInfo>& getExplorerNotes() const { return m_notes; }
    const std::vector<BossTributeRequirement>& getBossTributes() const { return m_bossTributes; }

    float getDinoWeightReduction(DinoSpeciesId species, ItemId item) const;
    std::vector<DinoSpeciesId> getBiomesSpeciesList(BiomeType biome, bool caveZone) const;

private:
    Database() = default;
    void initItems();
    void initRecipes();
    void initDinos();
    void initWorldFeatures();

    bool m_initialized = false;
    std::array<ItemInfo, static_cast<size_t>(ItemId::COUNT)> m_items{};
    std::vector<CraftingRecipe> m_recipes;
    std::array<DinoSpeciesInfo, static_cast<size_t>(DinoSpeciesId::COUNT)> m_dinos{};
    std::vector<SpawnRegion> m_spawnRegions;
    std::vector<ArtifactCaveInfo> m_caves;
    std::vector<MountainInfo> m_mountains;
    std::vector<ObeliskInfo> m_obelisks;
    std::vector<ExplorerNoteInfo> m_notes;
    std::vector<BossTributeRequirement> m_bossTributes;
};

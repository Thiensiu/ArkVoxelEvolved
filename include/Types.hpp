#pragma once

#include <raylib.h>
#include <array>
#include <cstdint>
#include <string>
#include <vector>

constexpr int WORLD_SIZE_X = 1024;
constexpr int WORLD_SIZE_Z = 1024;
constexpr int WORLD_HEIGHT = 192;
constexpr int SUBCHUNK_SIZE = 16;
constexpr int SUBCHUNKS_Y = WORLD_HEIGHT / SUBCHUNK_SIZE;
constexpr int CHUNKS_X = WORLD_SIZE_X / SUBCHUNK_SIZE;
constexpr int CHUNKS_Z = WORLD_SIZE_Z / SUBCHUNK_SIZE;
constexpr int SEA_LEVEL = 48;
constexpr int MAX_BASE_PLAYER_LEVEL = 105;
constexpr int MAX_ASCENDED_PLAYER_LEVEL = 135;

enum class GameScreen {
    MainMenu,
    HostSettings,
    Options,
    HowToPlay,
    CharacterCreator,
    SpawnSelect,
    LoadingWorld,
    Playing,
    Paused,
    InventoryUI,
    WorldMapUI,
    DeathRespawn,
    ObeliskUI,
    AscensionVictory
};

enum class BlockType : uint8_t {
    Air = 0,
    Bedrock,
    Water,
    SwampWater,
    Lava,
    Sand,
    Dirt,
    Grass,
    JungleGrass,
    RedwoodGrass,
    Mud,
    Snow,
    Ice,
    Stone,
    Limestone,
    Basalt,
    VolcanicRock,
    CaveStone,
    CaveCrystalWall,
    ToxicGas,
    WoodLog,
    RedwoodTrunk,
    MangroveLog,
    Leaves,
    RedwoodLeaves,
    PineLeaves,
    SnowLeaves,
    MangroveLeaves,
    TallGrass,
    FlowerRed,
    FlowerYellow,
    BerryBush,
    CoralRed,
    CoralBlue,
    Kelp,
    MetalOre,
    RichMetalOre,
    CrystalOre,
    ObsidianOre,
    OilRock,
    SilicaPearl,
    ThatchFloor,
    ThatchWall,
    WoodFloor,
    WoodWall,
    StoneFloor,
    StoneWall,
    MetalFloor,
    MetalWall,
    TekFloor,
    TekWall,
    GreenhouseGlass,
    TreePlatform,
    DoorFrame,
    DoorClosed,
    DoorOpen,
    TorchBlock,
    CampfireBlock,
    MortarBlock,
    SmithyBlock,
    ForgeBlock,
    FabricatorBlock,
    CookingPotBlock,
    IndustrialCookerBlock,
    GeneratorBlock,
    CableBlock,
    OutletBlock,
    FridgeBlock,
    AirConBlock,
    LampBlock,
    TurretBlock,
    PreservingBinBlock,
    CompostBinBlock,
    FeedingTroughBlock,
    CropPlotSmall,
    CropPlotMed,
    CropPlotLarge,
    PlantSpeciesX,
    PipeIntake,
    PipeStraight,
    PipeTap,
    WaterReservoir,
    SleepingBagBlock,
    SimpleBedBlock,
    BunkBedBlock,
    CryofridgeBlock,
    CloningChamberBlock,
    TekReplicatorBlock,
    StorageBoxBlock,
    ObeliskGreen,
    ObeliskBlue,
    ObeliskRed,
    ArtifactPedestal,
    ExplorerNoteChest,
    BeaverDamBlock,
    TekTerminal,
    BossPortalPad,
    DeathCacheBlock,
    COUNT
};

enum class BiomeType : uint8_t {
    Ocean = 0,
    DeepOcean,
    SouthBeach,
    Jungle,
    RedwoodForest,
    WrithingSwamp,
    EasternPlains,
    MountainFoot,
    Volcano,
    SnowBiome,
    HerbivoreIsland,
    CarnoIsland,
    HiddenLake,
    CaveInterior,
    TekCave,
    COUNT
};

enum class DifficultyPreset : uint8_t {
    Easy = 0,
    Medium,
    HardOfficial,
    Custom
};

enum class BossDifficulty : uint8_t {
    Gamma = 0,
    Beta,
    Alpha
};

enum class EngramTier : uint8_t {
    Thatch = 0,
    Wood,
    Stone,
    Metal,
    Tek
};

enum class ItemQuality : uint8_t {
    Primitive = 0,
    Ramshackle,
    Apprentice,
    Journeyman,
    Mastercraft,
    Ascendant
};

enum class ItemCategory : uint8_t {
    Resource = 0,
    Consumable,
    Tool,
    Weapon,
    Ammo,
    Armor,
    Saddle,
    Structure,
    Kibble,
    Egg,
    Artifact,
    Trophy,
    Blueprint,
    Cryopod,
    Special
};

enum class CraftingStation : uint8_t {
    Inventory = 0,
    MortarPestle,
    Campfire,
    CookingPot,
    Smithy,
    RefiningForge,
    Fabricator,
    IndustrialCooker,
    TekReplicator,
    CompostBin,
    PreservingBin
};

enum class ArmorSlot : uint8_t {
    None = 0,
    Head,
    Chest,
    Hands,
    Legs,
    Feet,
    Shield
};

enum class ArmorMaterial : uint8_t {
    None = 0,
    Cloth,
    Hide,
    Fur,
    Ghillie,
    Chitin,
    Flak,
    Riot,
    SCUBA,
    Hazard,
    Tek
};

enum class KibbleTier : uint8_t {
    None = 0,
    Basic,
    Simple,
    Regular,
    Superior,
    Exceptional,
    Extraordinary
};

enum class DinoDiet : uint8_t {
    Herbivore = 0,
    Carnivore,
    Piscivore,
    Omnivore,
    Carrion,
    Special
};

enum class TameMethod : uint8_t {
    Knockout = 0,
    Passive,
    Special,
    Untameable
};

enum class DinoArchetype : uint8_t {
    SmallBiped = 0,
    Theropod,
    QuadrupedHeavy,
    Sauropod,
    Flyer,
    Swimmer,
    Squid,
    Insect,
    Spider,
    Serpent,
    Mammal,
    BipedApe,
    BossSpider,
    BossGorilla,
    BossDragon,
    BossOverseer
};

enum class DinoStance : uint8_t {
    Passive = 0,
    Neutral,
    AttackTarget,
    Aggressive,
    PassiveFlee
};

enum class DinoAIState : uint8_t {
    Wander = 0,
    Graze,
    Flee,
    AmbushHidden,
    AmbushTree,
    Stalk,
    Attack,
    StealFlee,
    FollowOwner,
    Unconscious,
    BolaTrapped,
    CryoSick,
    BabyGrowth,
    TurretGuard,
    Dead
};

enum class DinoSpeciesId : uint16_t {
    Dodo = 0,
    Parasaur,
    TekParasaur,
    Triceratops,
    Stegosaurus,
    TekStegosaurus,
    Brontosaurus,
    Ankylosaurus,
    Doedicurus,
    Castoroides,
    Mammoth,
    Therizinosaurus,
    Iguanodon,
    Equus,
    Phiomia,
    DungBeetle,
    Ovis,
    Kairuku,
    Carbonemys,
    Pachyrhinosaurus,
    Pachycephalosaurus,
    Gallimimus,
    Paraceratherium,
    Diplodocus,
    Megaloceros,
    Procoptodon,
    Chalicotherium,
    Moschops,
    Lystrosaurus,
    Pegomastax,
    GiantBee,
    Achatina,
    Dilophosaurus,
    Velociraptor,
    TekRaptor,
    Carnotaurus,
    Allosaurus,
    Tyrannosaurus,
    TekRex,
    Spinosaurus,
    Thylacoleo,
    Yutyrannus,
    Daeodon,
    Baryonyx,
    Megatherium,
    Giganotosaurus,
    Carcharodontosaurus,
    Compsognathus,
    Troodon,
    TerrorBird,
    Direwolf,
    Sabertooth,
    Direbear,
    Hyaenodon,
    Purlovia,
    Kaprosuchus,
    Sarcosuchus,
    Titanoboa,
    Beelzebufo,
    WoollyRhino,
    Pteranodon,
    Argentavis,
    Tapejara,
    Quetzalcoatlus,
    TekQuetzal,
    Pelagornis,
    Ichthyornis,
    Otter,
    Mesopithecus,
    Dimorphodon,
    Microraptor,
    Archaeopteryx,
    Hesperornis,
    Araneo,
    Pulmonoscorpius,
    Arthropluera,
    Onyc,
    Megalania,
    TitanomyrmaDrone,
    TitanomyrmaSoldier,
    Meganeura,
    Leech,
    DiseasedLeech,
    Cnidaria,
    Electrophorus,
    Coelacanth,
    SabertoothSalmon,
    Piranha,
    Ichthyosaurus,
    Megalodon,
    Basilosaurus,
    Plesiosaurus,
    Mosasaurus,
    Tusoteuthis,
    Diplocaulus,
    Eurypterid,
    Ammonite,
    Liopleurodon,
    Trilobite,
    Yeti,
    AlphaRaptor,
    AlphaCarno,
    AlphaRex,
    AlphaMegalodon,
    AlphaMosasaurus,
    AlphaTusoteuthis,
    BroodmotherLysrix,
    Megapithecus,
    Dragon,
    TheOverseer,
    COUNT
};

enum class ItemId : uint16_t {
    None = 0,
    StonePick,
    StoneHatchet,
    MetalPick,
    MetalHatchet,
    TorchItem,
    Spear,
    Pike,
    MetalSword,
    WoodenClub,
    Slingshot,
    Bow,
    Crossbow,
    CompoundBow,
    LongneckRifle,
    FabricatedPistol,
    AssaultRifle,
    PumpShotgun,
    TekRifle,
    Bola,
    Spyglass,
    GrapplingHook,
    Parachute,
    Scissors,
    FishingRod,
    FishBasket,
    Lasso,
    StoneArrow,
    TranqArrow,
    MetalArrow,
    SimpleBullet,
    SimpleRifleAmmo,
    ShotgunShell,
    TranqDart,
    ShockingTranqDart,
    Element,
    ElementDust,
    Thatch,
    Wood,
    Stone,
    Flint,
    Fiber,
    Hide,
    Pelt,
    HumanHair,
    Chitin,
    Keratin,
    MetalOre,
    MetalIngot,
    ScrapMetal,
    Crystal,
    Obsidian,
    Oil,
    SilicaPearls,
    BlackPearls,
    Sparkpowder,
    Gunpowder,
    CementingPaste,
    Polymer,
    OrganicPolymer,
    Electronics,
    Charcoal,
    Gasoline,
    Sap,
    Honey,
    RareFlower,
    RareMushroom,
    BioToxin,
    Sulfur,
    FecesSmall,
    FecesMed,
    FecesLarge,
    FecesMassive,
    FecesHuman,
    Fertilizer,
    Amarberry,
    Azulberry,
    Mejoberry,
    Tintoberry,
    Narcoberry,
    Stimberry,
    Rockarrot,
    Longrass,
    Savoroot,
    Citronal,
    SeedBerry,
    SeedRockarrot,
    SeedLongrass,
    SeedSavoroot,
    SeedCitronal,
    SeedPlantX,
    RawMeat,
    CookedMeat,
    CookedMeatJerky,
    RawPrimeMeat,
    CookedPrimeMeat,
    PrimeMeatJerky,
    RawMutton,
    CookedLambChop,
    RawFishMeat,
    CookedFishMeat,
    RawPrimeFish,
    SpoiledMeat,
    Narcotic,
    Stimulant,
    MedicalBrew,
    EnergyBrew,
    LesserAntidote,
    MindwipeTonic,
    SweetVeggieCake,
    Waterskin,
    WaterJar,
    Canteen,
    KibbleBasic,
    KibbleSimple,
    KibbleRegular,
    KibbleSuperior,
    KibbleExceptional,
    KibbleExtraordinary,
    ClothHat,
    ClothShirt,
    ClothGloves,
    ClothPants,
    ClothBoots,
    HideHat,
    HideShirt,
    HideGloves,
    HidePants,
    HideBoots,
    FurCap,
    FurChest,
    FurGauntlets,
    FurLeggings,
    FurBoots,
    GhillieMask,
    GhillieChest,
    GhillieGauntlets,
    GhillieLeggings,
    GhillieBoots,
    ChitinHelmet,
    ChitinChest,
    ChitinGauntlets,
    ChitinLeggings,
    ChitinBoots,
    FlakHelmet,
    FlakChest,
    FlakGauntlets,
    FlakLeggings,
    FlakBoots,
    RiotHelmet,
    RiotChest,
    RiotGauntlets,
    RiotLeggings,
    RiotBoots,
    ScubaMask,
    ScubaTank,
    ScubaLeggings,
    ScubaFlippers,
    HazardHat,
    HazardSuit,
    HazardGloves,
    HazardPants,
    HazardBoots,
    GasMask,
    TekHelmet,
    TekChestpiece,
    TekGauntlets,
    TekLeggings,
    TekBoots,
    Cryopod,
    FertilizedEgg,
    BlueprintItem,
    ThatchFloorItem,
    ThatchWallItem,
    WoodFloorItem,
    WoodWallItem,
    StoneFloorItem,
    StoneWallItem,
    MetalFloorItem,
    MetalWallItem,
    TekFloorItem,
    TekWallItem,
    GreenhouseGlassItem,
    TreePlatformItem,
    DoorFrameItem,
    DoorItem,
    CampfireItem,
    MortarPestleItem,
    CookingPotItem,
    SmithyItem,
    RefiningForgeItem,
    FabricatorItem,
    IndustrialCookerItem,
    GeneratorItem,
    CableItem,
    OutletItem,
    RefrigeratorItem,
    AirConditionerItem,
    OmniLampItem,
    AutoTurretItem,
    PreservingBinItem,
    CompostBinItem,
    FeedingTroughItem,
    CropPlotSmallItem,
    CropPlotMedItem,
    CropPlotLargeItem,
    PipeIntakeItem,
    PipeStraightItem,
    PipeTapItem,
    WaterReservoirItem,
    SleepingBagItem,
    SimpleBedItem,
    BunkBedItem,
    CryofridgeItem,
    CloningChamberItem,
    TekReplicatorItem,
    StorageBoxItem,
    StandingTorchItem,
    SaddleParasaur,
    SaddleTrike,
    SaddleStego,
    SaddleBronto,
    SaddleAnky,
    SaddleDoedi,
    SaddleCastoroides,
    SaddleMammoth,
    SaddleTheri,
    SaddleIguanodon,
    SaddleEquus,
    SaddleRaptor,
    SaddleCarno,
    SaddleAllo,
    SaddleRex,
    SaddleSpino,
    SaddleThyla,
    SaddleYuty,
    SaddleDaeodon,
    SaddleBaryonyx,
    SaddleMegatherium,
    SaddleGiga,
    SaddleCarchar,
    SaddlePteranodon,
    SaddleArgentavis,
    SaddleTapejara,
    SaddleQuetzal,
    SaddleMegalodon,
    SaddleBasilosaurus,
    SaddlePlesiosaur,
    SaddleMosa,
    SaddleTuso,
    SaddleSarco,
    SaddleSabertooth,
    SaddleDirebear,
    SaddleWoollyRhino,
    SaddleCarbonemys,
    SaddleParacer,
    SaddleUniversal,
    ArtifactHunter,
    ArtifactClever,
    ArtifactMassive,
    ArtifactSkylord,
    ArtifactPack,
    ArtifactImmune,
    ArtifactStrong,
    ArtifactBrute,
    ArtifactCunning,
    ArtifactDevourer,
    TrophyRexArm,
    TrophyMegalodonTooth,
    TrophyArgentTalon,
    TrophySarcoSkin,
    TrophyTitanoboaVenom,
    TrophySpinoSail,
    TrophyTheriClaws,
    TrophyThylaClaw,
    TrophyBasiloBlubber,
    TrophyTusoTentacle,
    TrophyGigaHeart,
    TrophyAlphaRaptorClaw,
    TrophyAlphaCarnoArm,
    TrophyAlphaRexTooth,
    TrophyBroodmother,
    TrophyMegapithecus,
    TrophyDragon,
    TrophyOverseer,
    COUNT
};

struct HostSettings {
    DifficultyPreset preset = DifficultyPreset::HardOfficial;
    bool hardcore = false;
    bool singleplayerSettings = true;
    bool showFloatingDamage = true;
    bool enableCrosshair = true;
    bool allowFlyerCarry = true;
    float difficultyOffset = 1.0f;
    float xpMultiplier = 1.5f;
    float tamingSpeed = 3.0f;
    float harvestAmount = 2.0f;
    float dinoCount = 1.0f;
    float playerFoodDrain = 1.0f;
    float playerWaterDrain = 1.0f;
    float playerStaminaDrain = 1.0f;
    float eggHatchSpeed = 5.0f;
    float babyMatureSpeed = 5.0f;
    float matingInterval = 1.0f;
    float dayCycleSpeed = 1.0f;
    float dayTimeSpeed = 1.0f;
    float nightTimeSpeed = 1.5f;

    void applyPreset(DifficultyPreset p);
    int getMaxWildDinoLevel() const;
    int getMaxWildTekLevel() const;
};

struct GraphicsSettings {
    int width = 1600;
    int height = 900;
    int displayMode = 0;
    int fpsLimit = 144;
    int renderDistance = 10;
    int shadowQuality = 2;
    bool vertexAO = true;
    bool windSway = true;
    bool waterShader = true;
    float fov = 82.0f;
    float cameraShake = 0.65f;
};

struct AudioSettings {
    float masterVolume = 0.85f;
    float sfxVolume = 0.85f;
    float musicVolume = 0.55f;
    float ambientVolume = 0.70f;
    float dinoVolume = 0.80f;
    float uiVolume = 0.75f;
};

struct InventoryItem {
    ItemId id = ItemId::None;
    int count = 0;
    ItemQuality quality = ItemQuality::Primitive;
    float durability = 100.0f;
    float maxDurability = 100.0f;
    float spoilTimer = 0.0f;
    float maxSpoilTime = 0.0f;
    float statBonus = 1.0f;
    bool isBlueprint = false;
    int cryoIndex = -1;
    DinoSpeciesId eggSpecies = DinoSpeciesId::Dodo;
    int eggLevel = 1;
    float eggIncubation = 0.0f;

    bool empty() const { return id == ItemId::None || count <= 0; }
};

struct PlayerStats {
    std::string name = "Người Sống Sót";
    int level = 1;
    int maxLevelCap = MAX_BASE_PLAYER_LEVEL;
    float xp = 0.0f;
    float xpToNext = 100.0f;
    int statPoints = 0;
    int engramPoints = 24;
    int ascensionLevel = 0;

    float health = 100.0f;
    float maxHealth = 100.0f;
    float stamina = 100.0f;
    float maxStamina = 100.0f;
    float oxygen = 100.0f;
    float maxOxygen = 100.0f;
    float food = 100.0f;
    float maxFood = 100.0f;
    float water = 100.0f;
    float maxWater = 100.0f;
    float weight = 0.0f;
    float maxWeight = 100.0f;
    float meleeMult = 1.0f;
    float speedMult = 1.0f;
    float fortitude = 0.0f;
    float craftingSkill = 1.0f;
    float torpor = 0.0f;
    float maxTorpor = 200.0f;

    int ptsHealth = 0;
    int ptsStamina = 0;
    int ptsOxygen = 0;
    int ptsFood = 0;
    int ptsWater = 0;
    int ptsWeight = 0;
    int ptsMelee = 0;
    int ptsSpeed = 0;
    int ptsFortitude = 0;
    int ptsCrafting = 0;

    float bodyHeight = 1.0f;
    float headScale = 1.0f;
    float armScale = 1.0f;
    float torsoWidth = 1.0f;
    Color skinColor = {216, 168, 134, 255};
    Color hairColor = {48, 34, 24, 255};
    float hairLength = 0.25f;
    float beardLength = 0.10f;

    float xpBoostTimer = 0.0f;
    bool swampFever = false;
    int attachedLeeches = 0;
    float gnashedTimer = 0.0f;
    float diloBlindTimer = 0.0f;
    float shockedTimer = 0.0f;
    float cryoCooldownTimer = 0.0f;
    float defecateTimer = 240.0f;
    float staminaExhaustedTimer = 0.0f;
    float ambientTemp = 26.0f;
    float hypoInsulation = 0.0f;
    float hyperInsulation = 0.0f;

    bool isInjured() const { return health < maxHealth * 0.25f; }
    bool isUnconscious() const { return torpor >= 50.0f; }
    bool isEncumberedSlow() const { return weight >= maxWeight * 0.85f; }
    bool isEncumberedImmobilized() const { return weight > maxWeight; }
    void recalcCaps();
};

struct SpawnRegion {
    int id = 0;
    std::string name;
    std::string subtitle;
    int difficulty = 0;
    float worldX = 512.0f;
    float worldZ = 512.0f;
    float mapLat = 50.0f;
    float mapLon = 50.0f;
};

struct ArtifactCaveInfo {
    int id = 0;
    std::string name;
    std::string artifactName;
    ItemId artifactItem = ItemId::ArtifactHunter;
    int entranceX = 0;
    int entranceY = 50;
    int entranceZ = 0;
    int artifactX = 0;
    int artifactY = 30;
    int artifactZ = 0;
    float radius = 28.0f;
    bool hasLava = false;
    bool hasToxicGas = false;
    bool isFreezing = false;
    bool isUnderwater = false;
    bool isNarrowCrouch = false;
    bool isTekCave = false;
    float mapLat = 50.0f;
    float mapLon = 50.0f;
};

struct ObeliskInfo {
    int id = 0;
    std::string name;
    std::string bossName;
    DinoSpeciesId bossSpecies = DinoSpeciesId::BroodmotherLysrix;
    int x = 0;
    int y = 60;
    int z = 0;
    Color beamColor = GREEN;
    float mapLat = 50.0f;
    float mapLon = 50.0f;
};

struct MountainInfo {
    std::string name;
    int x = 0;
    int z = 0;
    int peakHeight = 140;
    int radius = 70;
    bool isVolcano = false;
    bool isSnow = false;
};

struct ExplorerNoteInfo {
    int id = 0;
    std::string author;
    std::string title;
    std::string text;
    DinoSpeciesId relatedDino = DinoSpeciesId::Dodo;
    int x = 0;
    int y = 55;
    int z = 0;
    bool discovered = false;
};

struct FloatingDamageText {
    Vector3 pos{};
    std::string text;
    Color color = WHITE;
    float timer = 1.2f;
    float maxTimer = 1.2f;
    bool isTorpor = false;
};

struct MapPin {
    int id = 0;
    std::string label;
    float lat = 50.0f;
    float lon = 50.0f;
    Color color = RED;
};

struct DeathCache {
    int id = 0;
    Vector3 pos{};
    float remainingSeconds = 1800.0f;
    std::vector<InventoryItem> items;
};

struct BedPoint {
    int id = 0;
    std::string name;
    int bx = 0;
    int by = 0;
    int bz = 0;
    bool isSleepingBag = false;
    bool isBunkBed = false;
    float cooldownTimer = 0.0f;
};

struct SupplyDrop {
    int id = 0;
    int tier = 0;
    Vector3 pos{};
    float targetY = 55.0f;
    float lifetime = 300.0f;
    bool landed = false;
    std::vector<InventoryItem> loot;
};

struct PlacedStructureData {
    int bx = 0;
    int by = 0;
    int bz = 0;
    BlockType type = BlockType::Air;
    float health = 500.0f;
    float maxHealth = 500.0f;
    bool powered = false;
    bool irrigated = false;
    bool active = false;
    float timer = 0.0f;
    float fuelTimer = 0.0f;
    int growthStage = 0;
    float growthProgress = 0.0f;
    float fertilizer = 0.0f;
    float waterAmount = 0.0f;
    ItemId cropSeed = ItemId::None;
    std::vector<InventoryItem> storage;
    std::string customLabel;
};

struct CryoStoredDino {
    DinoSpeciesId species = DinoSpeciesId::Dodo;
    std::string name;
    int level = 1;
    int baseWildLevel = 1;
    bool female = false;
    float health = 100.0f;
    float maxHealth = 100.0f;
    float stamina = 100.0f;
    float maxStamina = 100.0f;
    float food = 500.0f;
    float maxFood = 500.0f;
    float weight = 150.0f;
    float meleeMult = 1.0f;
    float speedMult = 1.0f;
    float imprintBonus = 0.0f;
    int mutations = 0;
    Color bodyColor = GREEN;
    Color accentColor = YELLOW;
    ItemId saddleItem = ItemId::None;
    std::vector<InventoryItem> inventory;
};

struct BreedingEgg {
    int id = 0;
    DinoSpeciesId species = DinoSpeciesId::Dodo;
    Vector3 pos{};
    int baseLevel = 10;
    float incubationProgress = 0.0f;
    float eggHealth = 100.0f;
    float idealTempMin = 24.0f;
    float idealTempMax = 32.0f;
    bool parentFemale = false;
    int mutations = 0;
    Color bodyColor = GREEN;
    Color accentColor = YELLOW;
};

struct StatusToast {
    std::string message;
    Color color = WHITE;
    float timer = 4.0f;
};

inline bool isBlockSolid(BlockType b) {
    return b != BlockType::Air && b != BlockType::Water && b != BlockType::SwampWater &&
           b != BlockType::Lava && b != BlockType::ToxicGas && b != BlockType::TallGrass &&
           b != BlockType::FlowerRed && b != BlockType::FlowerYellow && b != BlockType::BerryBush &&
           b != BlockType::CoralRed && b != BlockType::CoralBlue && b != BlockType::Kelp &&
           b != BlockType::DoorOpen && b != BlockType::TorchBlock;
}

inline bool isBlockFluid(BlockType b) {
    return b == BlockType::Water || b == BlockType::SwampWater || b == BlockType::Lava;
}

inline bool isBlockTransparent(BlockType b) {
    return b == BlockType::Air || b == BlockType::Water || b == BlockType::SwampWater ||
           b == BlockType::ToxicGas || b == BlockType::GreenhouseGlass ||
           b == BlockType::TallGrass || b == BlockType::FlowerRed || b == BlockType::FlowerYellow ||
           b == BlockType::BerryBush || b == BlockType::CoralRed || b == BlockType::CoralBlue ||
           b == BlockType::Kelp || b == BlockType::Leaves || b == BlockType::RedwoodLeaves ||
           b == BlockType::PineLeaves || b == BlockType::SnowLeaves || b == BlockType::MangroveLeaves ||
           b == BlockType::DoorOpen || b == BlockType::TorchBlock;
}

inline bool isBlockCrossMesh(BlockType b) {
    return b == BlockType::TallGrass || b == BlockType::FlowerRed || b == BlockType::FlowerYellow ||
           b == BlockType::BerryBush || b == BlockType::CoralRed || b == BlockType::CoralBlue ||
           b == BlockType::Kelp;
}

inline bool isBlockEmissive(BlockType b) {
    return b == BlockType::Lava || b == BlockType::TorchBlock || b == BlockType::CampfireBlock ||
           b == BlockType::ForgeBlock || b == BlockType::LampBlock || b == BlockType::TekFloor ||
           b == BlockType::TekWall || b == BlockType::TekTerminal || b == BlockType::TekReplicatorBlock ||
           b == BlockType::CloningChamberBlock || b == BlockType::CryofridgeBlock ||
           b == BlockType::ObeliskGreen || b == BlockType::ObeliskBlue || b == BlockType::ObeliskRed ||
           b == BlockType::ArtifactPedestal || b == BlockType::ExplorerNoteChest ||
           b == BlockType::CrystalOre || b == BlockType::CaveCrystalWall ||
           b == BlockType::SilicaPearl || b == BlockType::DeathCacheBlock ||
           b == BlockType::BossPortalPad;
}

inline float worldToLat(float z) {
    return 10.0f + (z / static_cast<float>(WORLD_SIZE_Z)) * 80.0f;
}

inline float worldToLon(float x) {
    return 10.0f + (x / static_cast<float>(WORLD_SIZE_X)) * 80.0f;
}

Color getQualityColor(ItemQuality q);
std::string getQualityName(ItemQuality q);
std::string getBiomeName(BiomeType b);
std::string getKibbleName(KibbleTier k);

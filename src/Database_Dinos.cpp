#include "Database.hpp"
#include <algorithm>

const DinoSpeciesInfo& Database::getDino(DinoSpeciesId id) const {
    size_t idx = static_cast<size_t>(id);
    if (idx >= m_dinos.size()) return m_dinos[0];
    return m_dinos[idx];
}

static uint32_t bm(BiomeType b) {
    return 1u << static_cast<uint32_t>(b);
}

void Database::initDinos() {
    auto reg = [&](DinoSpeciesId id, const std::string& name, const std::string& title,
                   DinoArchetype arch, DinoDiet diet, TameMethod tame, KibbleTier kibble,
                   ItemId prefFood, ItemId saddle, int saddleLvl, float scale,
                   float hp, float stam, float weight, float dmg, float torp,
                   float walk, float sprint, float aff,
                   Color col1, Color col2, Color acc, uint32_t biomes) -> DinoSpeciesInfo& {
        auto& d = m_dinos[static_cast<size_t>(id)];
        d = DinoSpeciesInfo{};
        d.id = id;
        d.name = name;
        d.title = title;
        d.archetype = arch;
        d.diet = diet;
        d.tameMethod = tame;
        d.kibble = kibble;
        d.preferredFood = prefFood;
        d.saddleItem = saddle;
        d.saddleLevel = saddleLvl;
        d.rideable = (saddle != ItemId::None);
        d.baseScale = scale;
        d.baseHP = hp;
        d.baseStamina = stam;
        d.baseWeight = weight;
        d.baseDamage = dmg;
        d.baseTorpor = torp;
        d.walkSpeed = walk;
        d.sprintSpeed = sprint;
        d.tameAffinity = aff;
        d.bodyColor = col1;
        d.secondaryColor = col2;
        d.accentColor = acc;
        d.biomeMask = biomes;
        return d;
    };

    const uint32_t bBeach = bm(BiomeType::SouthBeach) | bm(BiomeType::HerbivoreIsland);
    const uint32_t bJungle = bm(BiomeType::Jungle) | bm(BiomeType::EasternPlains) | bm(BiomeType::HiddenLake);
    const uint32_t bRedwood = bm(BiomeType::RedwoodForest);
    const uint32_t bSwamp = bm(BiomeType::WrithingSwamp);
    const uint32_t bSnow = bm(BiomeType::SnowBiome);
    const uint32_t bMountain = bm(BiomeType::MountainFoot) | bm(BiomeType::Volcano) | bm(BiomeType::CarnoIsland);
    const uint32_t bCarno = bm(BiomeType::CarnoIsland);
    const uint32_t bOcean = bm(BiomeType::Ocean) | bm(BiomeType::DeepOcean);
    const uint32_t bCave = bm(BiomeType::CaveInterior);

    {
        auto& d = reg(DinoSpeciesId::Dodo, "Dodo", "Chim Dodo", DinoArchetype::SmallBiped, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Basic, ItemId::Mejoberry, ItemId::None, 0,
                      0.48f, 40.0f, 100.0f, 50.0f, 5.0f, 30.0f, 2.5f, 4.0f, 60.0f,
                      {145, 130, 110, 255}, {210, 195, 175, 255}, {225, 175, 65, 255}, bBeach | bJungle);
        d.bolaAble = true;
        d.lmbDesc = "Mổ nhẹ"; d.rmbDesc = "Đẻ trứng Basic Kibble nhanh"; d.cDesc = "Bế lên tay";
    }
    {
        auto& d = reg(DinoSpeciesId::Parasaur, "Parasaur", "Thú Ăn Cỏ Cảnh Giới", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Basic, ItemId::Mejoberry, ItemId::SaddleParasaur, 9,
                      1.15f, 200.0f, 300.0f, 480.0f, 12.0f, 150.0f, 5.0f, 11.5f, 140.0f,
                      {88, 138, 86, 255}, {175, 195, 95, 255}, {225, 145, 65, 255}, bBeach | bJungle);
        d.bolaAble = true;
        d.lmbDesc = "Cắn & hái quả mọng"; d.rmbDesc = "Sonar Radar quét kẻ địch ẩn nấp"; d.cDesc = "Gầm xua đuổi thú săn mồi nhỏ";
    }
    {
        auto& d = reg(DinoSpeciesId::TekParasaur, "Tek Parasaur", "Parasaur Cơ Khí Tek", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Basic, ItemId::Mejoberry, ItemId::SaddleParasaur, 9,
                      1.15f, 220.0f, 300.0f, 480.0f, 14.0f, 165.0f, 5.2f, 12.0f, 150.0f,
                      {95, 125, 145, 255}, {45, 58, 72, 255}, {75, 235, 255, 255}, bBeach | bJungle);
        d.tek = true; d.bolaAble = true;
        d.lmbDesc = "Cắn & hái quả mọng"; d.rmbDesc = "Sonar Radar quét kẻ địch"; d.cDesc = "Gầm xua đuổi thú nhỏ";
    }
    {
        auto& d = reg(DinoSpeciesId::Triceratops, "Triceratops", "Chiến Giáp Ba Sừng", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Simple, ItemId::Mejoberry, ItemId::SaddleTrike, 16,
                      1.35f, 375.0f, 180.0f, 365.0f, 32.0f, 250.0f, 4.5f, 9.8f, 240.0f,
                      {145, 118, 75, 255}, {110, 86, 52, 255}, {235, 225, 195, 255}, bBeach | bJungle | bm(BiomeType::HerbivoreIsland));
        d.lmbDesc = "Húc sừng hái quả & rơm"; d.rmbDesc = "Giữ để gồng Húc Tông gây choáng"; d.cDesc = "Khiên đầu giảm 85% sát thương + Rivalry Buff";
    }
    {
        auto& d = reg(DinoSpeciesId::Stegosaurus, "Stegosaurus", "Khủng Long Gai Lưng", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::Mejoberry, ItemId::SaddleStego, 26,
                      1.55f, 650.0f, 300.0f, 500.0f, 42.0f, 500.0f, 4.2f, 7.2f, 340.0f,
                      {105, 128, 75, 255}, {165, 145, 85, 255}, {205, 115, 55, 255}, bJungle | bm(BiomeType::HerbivoreIsland) | bMountain);
        d.lmbDesc = "Quật đuôi thu hoạch theo chế độ gai"; d.rmbDesc = "Đâm xuyên giữ chân kẻ địch"; d.cDesc = "Chuyển 3 Chế Độ Gai (Hardened / Heavy / Sharpened)";
    }
    {
        auto& d = reg(DinoSpeciesId::TekStegosaurus, "Tek Stegosaurus", "Stegosaurus Cơ Khí Tek", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::Mejoberry, ItemId::SaddleStego, 26,
                      1.55f, 700.0f, 300.0f, 520.0f, 45.0f, 540.0f, 4.3f, 7.5f, 350.0f,
                      {110, 130, 150, 255}, {48, 60, 75, 255}, {64, 225, 255, 255}, bJungle | bMountain);
        d.tek = true;
        d.lmbDesc = "Quật đuôi"; d.rmbDesc = "Đâm xuyên giữ chân"; d.cDesc = "Đổi 3 Chế Độ Gai Tek";
    }
    {
        auto& d = reg(DinoSpeciesId::Brontosaurus, "Brontosaurus", "Gã Khổng Lồ Cổ Dài", DinoArchetype::Sauropod, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Exceptional, ItemId::Mejoberry, ItemId::SaddleBronto, 82,
                      3.20f, 2070.0f, 240.0f, 1600.0f, 60.0f, 1900.0f, 4.0f, 6.2f, 560.0f,
                      {118, 128, 112, 255}, {88, 96, 84, 255}, {165, 175, 145, 255}, bJungle | bm(BiomeType::HerbivoreIsland));
        d.platformSaddle = true;
        d.lmbDesc = "Quét đuôi 180 độ thu hàng trăm quả/rơm"; d.rmbDesc = "Giậm chấn động"; d.cDesc = "Hỗ trợ Platform Saddle xây nhà di động";
    }
    {
        auto& d = reg(DinoSpeciesId::Ankylosaurus, "Ankylosaurus", "Thợ Mỏ Đuôi Chùy", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::Mejoberry, ItemId::SaddleAnky, 36,
                      1.25f, 700.0f, 175.0f, 250.0f, 50.0f, 420.0f, 4.0f, 6.8f, 340.0f,
                      {145, 92, 62, 255}, {92, 72, 58, 255}, {215, 185, 110, 255}, bMountain | bm(BiomeType::HerbivoreIsland));
        d.lmbDesc = "Vung chùy đuôi đập vỡ quặng Metal/Crystal/Obsidian"; d.rmbDesc = "Cắn hái quả mọng"; d.cDesc = "Giảm 85% trọng lượng quặng Metal thô";
    }
    {
        auto& d = reg(DinoSpeciesId::Doedicurus, "Doedicurus", "Thợ Đập Đá Cuộn Tròn", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::Mejoberry, ItemId::SaddleDoedi, 34,
                      1.15f, 850.0f, 300.0f, 250.0f, 32.0f, 800.0f, 3.8f, 13.5f, 340.0f,
                      {138, 128, 115, 255}, {98, 92, 82, 255}, {175, 165, 145, 255}, bMountain | bRedwood);
        d.lmbDesc = "Đập đá thu hoạch lượng Stone khổng lồ"; d.rmbDesc = "Cuộn tròn lăn tốc độ cao"; d.cDesc = "Tự cuộn giảm 90% sát thương dưới 33% HP & -75% nặng Stone";
    }
    {
        auto& d = reg(DinoSpeciesId::Castoroides, "Castoroides", "Hải Ly Khổng Lồ", DinoArchetype::Mammal, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::Mejoberry, ItemId::SaddleCastoroides, 61,
                      0.95f, 450.0f, 200.0f, 300.0f, 28.0f, 350.0f, 4.8f, 8.2f, 360.0f,
                      {122, 82, 48, 255}, {88, 56, 32, 255}, {235, 175, 105, 255}, bm(BiomeType::HiddenLake) | bJungle);
        d.amphibious = true; d.bolaAble = true;
        d.lmbDesc = "Chặt gỗ siêu tốc (-50% nặng Wood/Stone/Thatch/Fiber)"; d.rmbDesc = "Bơi nhanh dưới hồ"; d.cDesc = "Yên cưỡi kiêm Bàn Rèn (Smithy) di động";
    }
    {
        auto& d = reg(DinoSpeciesId::Mammoth, "Mammoth", "Voi Ma Mút Khổng Lồ", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::Mejoberry, ItemId::SaddleMammoth, 31,
                      2.05f, 850.0f, 330.0f, 500.0f, 48.0f, 550.0f, 4.5f, 8.2f, 380.0f,
                      {96, 66, 44, 255}, {64, 44, 30, 255}, {238, 232, 212, 255}, bSnow);
        d.lmbDesc = "Quật ngà thu hoạch Gỗ (-75% nặng Wood)"; d.rmbDesc = "Giậm chân hất tung kẻ địch"; d.cDesc = "Tiếng rống vòi giảm 25% sát thương địch xung quanh";
    }
    {
        auto& d = reg(DinoSpeciesId::Therizinosaurus, "Therizinosaurus", "Ác Quỷ Móng Vuốt", DinoArchetype::Theropod, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Exceptional, ItemId::Mejoberry, ItemId::SaddleTheri, 69,
                      1.85f, 870.0f, 300.0f, 365.0f, 52.0f, 925.0f, 5.8f, 10.5f, 520.0f,
                      {82, 105, 62, 255}, {145, 72, 55, 255}, {235, 228, 195, 255}, bJungle | bRedwood | bMountain);
        d.aggressive = true; d.trophyDrop = ItemId::TrophyTheriClaws;
        d.lmbDesc = "Cào mạnh xuyên giáp (Gỗ/Thịt/Da)"; d.rmbDesc = "Cào nhẹ hái Fiber/Quả mọng/Hoa hiếm"; d.cDesc = "Cắn; tự ăn Sweet Veggie Cake hồi 10% máu";
    }
    {
        auto& d = reg(DinoSpeciesId::Iguanodon, "Iguanodon", "Ngựa Xanh Độc Mã", DinoArchetype::SmallBiped, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Simple, ItemId::Mejoberry, ItemId::SaddleIguanodon, 30,
                      1.10f, 250.0f, 200.0f, 375.0f, 25.0f, 210.0f, 5.5f, 12.0f, 210.0f,
                      {96, 148, 72, 255}, {175, 195, 85, 255}, {215, 195, 135, 255}, bJungle | bBeach);
        d.bolaAble = true;
        d.lmbDesc = "Đâm ngón cái & hái quả"; d.rmbDesc = "Biến quả mọng trong túi thành Hạt Giống"; d.cDesc = "Chuyển 2 chân / 4 chân (chạy không tốn Stamina)";
    }
    {
        auto& d = reg(DinoSpeciesId::Equus, "Equus", "Ngựa Hoang Tiền Sử", DinoArchetype::Mammal, DinoDiet::Herbivore,
                      TameMethod::Passive, KibbleTier::Simple, ItemId::Rockarrot, ItemId::SaddleEquus, 20,
                      1.15f, 240.0f, 560.0f, 350.0f, 9.0f, 220.0f, 6.2f, 14.5f, 220.0f,
                      {185, 165, 135, 255}, {65, 58, 52, 255}, {235, 230, 220, 255}, bJungle | bm(BiomeType::EasternPlains));
        d.bolaAble = true;
        d.lmbDesc = "Đá trước / Lasso kéo thú ngất"; d.rmbDesc = "Đá hậu gây lượng Torpor cực lớn"; d.cDesc = "Yên cưỡi kiêm Cối Giã (Mortar & Pestle)";
    }
    {
        auto& d = reg(DinoSpeciesId::Phiomia, "Phiomia", "Lợn Rừng Sản Xuất Phân", DinoArchetype::Mammal, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Basic, ItemId::Mejoberry, ItemId::SaddleUniversal, 5,
                      1.05f, 300.0f, 300.0f, 200.0f, 10.0f, 240.0f, 4.5f, 10.0f, 180.0f,
                      {155, 125, 105, 255}, {115, 88, 72, 255}, {210, 195, 170, 255}, bBeach | bJungle);
        d.lmbDesc = "Húc lấy Gỗ & Thatch"; d.rmbDesc = "Ăn Stimberry xả phân liên tục"; d.cDesc = "Bỏ chạy khi bị đánh";
    }
    {
        auto& d = reg(DinoSpeciesId::DungBeetle, "Dung Beetle", "Bọ Hung Tạo Dầu & Phân", DinoArchetype::Insect, DinoDiet::Special,
                      TameMethod::Passive, KibbleTier::None, ItemId::FecesMed, ItemId::None, 0,
                      0.55f, 200.0f, 100.0f, 50.0f, 5.0f, 120.0f, 2.2f, 3.0f, 120.0f,
                      {45, 58, 72, 255}, {85, 110, 125, 255}, {145, 195, 120, 255}, bCave);
        d.lmbDesc = "Tự động chuyển Phân thành Fertilizer + Oil"; d.rmbDesc = "Nhấc lên vai"; d.cDesc = "Bật Wandering để sản xuất";
    }
    {
        auto& d = reg(DinoSpeciesId::Ovis, "Ovis", "Cừu Hoang Thịt Mutton", DinoArchetype::Mammal, DinoDiet::Herbivore,
                      TameMethod::Passive, KibbleTier::None, ItemId::SweetVeggieCake, ItemId::None, 0,
                      0.82f, 100.0f, 100.0f, 90.0f, 5.0f, 80.0f, 4.0f, 7.5f, 120.0f,
                      {235, 228, 215, 255}, {92, 82, 72, 255}, {195, 175, 145, 255}, bSnow | bMountain | bm(BiomeType::EasternPlains));
        d.bolaAble = true;
        d.lmbDesc = "Dùng Kéo cắt lông Wool"; d.rmbDesc = "Rơi Raw Mutton khi hạ gục"; d.cDesc = "Thuần hóa bằng Sweet Veggie Cake";
    }
    {
        auto& d = reg(DinoSpeciesId::Kairuku, "Kairuku", "Chim Cánh Cụt Kairuku", DinoArchetype::SmallBiped, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Basic, ItemId::RawMeat, ItemId::None, 0,
                      0.65f, 95.0f, 100.0f, 70.0f, 8.0f, 65.0f, 3.0f, 6.0f, 110.0f,
                      {48, 52, 62, 255}, {238, 238, 245, 255}, {235, 165, 55, 255}, bSnow);
        d.amphibious = true; d.bolaAble = true;
        d.lmbDesc = "Tăng nhẹ sưởi ấm xung quanh"; d.rmbDesc = "Nguồn Organic Polymer chính"; d.cDesc = "Bơi nhanh dưới nước băng";
    }
    {
        auto& d = reg(DinoSpeciesId::Carbonemys, "Carbonemys", "Rùa Khổng Lồ Đỡ Đòn", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::Mejoberry, ItemId::SaddleCarbonemys, 10,
                      1.15f, 700.0f, 200.0f, 250.0f, 13.0f, 275.0f, 2.5f, 4.2f, 210.0f,
                      {78, 105, 65, 255}, {125, 115, 85, 255}, {165, 145, 95, 255}, bBeach | bSwamp);
        d.amphibious = true;
        d.lmbDesc = "Cắn hái quả"; d.rmbDesc = "Mai rùa giảm 80% sát thương nhận vào"; d.cDesc = "Bơi bền bỉ dưới nước";
    }
    reg(DinoSpeciesId::Pachyrhinosaurus, "Pachyrhinosaurus", "Thú Sừng Phun Khói", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
        TameMethod::Knockout, KibbleTier::Simple, ItemId::Mejoberry, ItemId::SaddleUniversal, 14,
        1.25f, 375.0f, 200.0f, 365.0f, 28.0f, 260.0f, 4.4f, 8.8f, 220.0f,
        {135, 118, 82, 255}, {92, 78, 52, 255}, {215, 145, 65, 255}, bJungle | bMountain);
    reg(DinoSpeciesId::Pachycephalosaurus, "Pachy", "Đầu Sắt Húc Ngất", DinoArchetype::SmallBiped, DinoDiet::Herbivore,
        TameMethod::Knockout, KibbleTier::Simple, ItemId::Mejoberry, ItemId::SaddleUniversal, 14,
        0.95f, 175.0f, 150.0f, 150.0f, 10.0f, 160.0f, 5.2f, 11.2f, 175.0f,
        {165, 135, 95, 255}, {115, 92, 62, 255}, {225, 85, 55, 255}, bJungle | bMountain).bolaAble = true;
    reg(DinoSpeciesId::Gallimimus, "Gallimimus", "Đà Điểu Siêu Tốc", DinoArchetype::SmallBiped, DinoDiet::Herbivore,
        TameMethod::Knockout, KibbleTier::Simple, ItemId::Mejoberry, ItemId::SaddleUniversal, 29,
        1.20f, 150.0f, 300.0f, 230.0f, 8.0f, 420.0f, 7.5f, 18.5f, 210.0f,
        {175, 142, 92, 255}, {135, 105, 65, 255}, {215, 185, 110, 255}, bJungle | bBeach).bolaAble = true;
    {
        auto& d = reg(DinoSpeciesId::Paraceratherium, "Paraceratherium", "Quái Thú Không Sừng", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::Mejoberry, ItemId::SaddleParacer, 50,
                      2.40f, 1140.0f, 300.0f, 850.0f, 45.0f, 1300.0f, 4.5f, 8.0f, 420.0f,
                      {128, 118, 108, 255}, {95, 86, 78, 255}, {185, 165, 135, 255}, bSwamp | bRedwood);
        d.platformSaddle = true;
    }
    reg(DinoSpeciesId::Diplodocus, "Diplodocus", "Xe Buýt Khủng Long", DinoArchetype::Sauropod, DinoDiet::Herbivore,
        TameMethod::Passive, KibbleTier::Regular, ItemId::Mejoberry, ItemId::SaddleUniversal, 32,
        2.75f, 1700.0f, 550.0f, 800.0f, 0.0f, 3000.0f, 5.2f, 9.0f, 400.0f,
        {115, 138, 105, 255}, {82, 102, 74, 255}, {185, 205, 135, 255}, bJungle | bRedwood);
    reg(DinoSpeciesId::Megaloceros, "Megaloceros", "Hươu Sừng Tấm Tốc Độ", DinoArchetype::Mammal, DinoDiet::Herbivore,
        TameMethod::Knockout, KibbleTier::Simple, ItemId::Mejoberry, ItemId::SaddleUniversal, 30,
        1.15f, 300.0f, 280.0f, 220.0f, 30.0f, 175.0f, 6.0f, 13.5f, 220.0f,
        {145, 102, 68, 255}, {225, 215, 195, 255}, {215, 195, 155, 255}, bSnow | bRedwood).bolaAble = true;
    reg(DinoSpeciesId::Procoptodon, "Procoptodon", "Kangaroo Khổng Lồ", DinoArchetype::SmallBiped, DinoDiet::Herbivore,
        TameMethod::Knockout, KibbleTier::None, ItemId::RareMushroom, ItemId::SaddleUniversal, 23,
        1.25f, 400.0f, 350.0f, 450.0f, 20.0f, 350.0f, 6.0f, 14.0f, 280.0f,
        {145, 108, 76, 255}, {210, 185, 150, 255}, {195, 155, 105, 255}, bMountain | bRedwood).bolaAble = true;
    reg(DinoSpeciesId::Chalicotherium, "Chalicotherium", "Quái Thú Ném Đá", DinoArchetype::Mammal, DinoDiet::Herbivore,
        TameMethod::Passive, KibbleTier::None, ItemId::Stimberry, ItemId::SaddleUniversal, 42,
        1.45f, 600.0f, 250.0f, 400.0f, 36.0f, 500.0f, 4.8f, 9.5f, 340.0f,
        {125, 92, 68, 255}, {88, 62, 45, 255}, {195, 165, 125, 255}, bSnow | bMountain).aggressive = true;
    reg(DinoSpeciesId::Moschops, "Moschops", "Thằn Lằn Đa Năng", DinoArchetype::QuadrupedHeavy, DinoDiet::Omnivore,
        TameMethod::Passive, KibbleTier::None, ItemId::Tintoberry, ItemId::None, 0,
        0.95f, 375.0f, 300.0f, 200.0f, 32.0f, 300.0f, 4.0f, 7.5f, 180.0f,
        {155, 138, 82, 255}, {108, 92, 52, 255}, {215, 175, 75, 255}, bBeach | bJungle).rideable = true;
    reg(DinoSpeciesId::Lystrosaurus, "Lystrosaurus", "Thú Cưng Ban Phúc XP", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
        TameMethod::Passive, KibbleTier::None, ItemId::Mejoberry, ItemId::None, 0,
        0.55f, 90.0f, 100.0f, 90.0f, 6.0f, 100.0f, 3.0f, 5.0f, 100.0f,
        {145, 118, 82, 255}, {95, 78, 52, 255}, {215, 195, 125, 255}, bBeach | bJungle);
    {
        auto& d = reg(DinoSpeciesId::Pegomastax, "Pegomastax", "Đạo Chích Ô Phím 0", DinoArchetype::SmallBiped, DinoDiet::Herbivore,
                      TameMethod::Passive, KibbleTier::None, ItemId::Mejoberry, ItemId::None, 0,
                      0.52f, 120.0f, 100.0f, 60.0f, 10.0f, 30.0f, 5.5f, 11.5f, 110.0f,
                      {125, 92, 68, 255}, {82, 58, 42, 255}, {205, 85, 65, 255}, bJungle | bRedwood);
        d.thief = true; d.bolaAble = true;
        d.lmbDesc = "Cướp vật phẩm tại ô phím 0 rồi bỏ chạy"; d.rmbDesc = "Thuần hóa bị động bằng quả ở ô 0"; d.cDesc = "Đặt lên vai";
    }
    reg(DinoSpeciesId::GiantBee, "Giant Bee", "Ong Chúa Mật Ngọt", DinoArchetype::Insect, DinoDiet::Herbivore,
        TameMethod::Passive, KibbleTier::None, ItemId::RareFlower, ItemId::None, 0,
        0.75f, 200.0f, 100.0f, 50.0f, 15.0f, 100.0f, 5.0f, 9.0f, 180.0f,
        {235, 185, 45, 255}, {42, 36, 28, 255}, {255, 235, 150, 255}, bRedwood | bJungle).flyer = true;
    reg(DinoSpeciesId::Achatina, "Achatina", "Ốc Sên Nhựa Cây & Xi Măng", DinoArchetype::Insect, DinoDiet::Herbivore,
        TameMethod::Passive, KibbleTier::None, ItemId::SweetVeggieCake, ItemId::None, 0,
        0.55f, 75.0f, 100.0f, 150.0f, 0.0f, 50.0f, 1.5f, 2.0f, 160.0f,
        {175, 145, 105, 255}, {125, 95, 65, 255}, {215, 195, 155, 255}, bSwamp);

    {
        auto& d = reg(DinoSpeciesId::Dilophosaurus, "Dilophosaurus", "Khủng Long Phun Độc", DinoArchetype::SmallBiped, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Basic, ItemId::RawPrimeMeat, ItemId::None, 0,
                      0.78f, 130.0f, 100.0f, 45.0f, 10.0f, 75.0f, 4.8f, 9.0f, 140.0f,
                      {82, 135, 72, 255}, {45, 78, 42, 255}, {245, 105, 45, 255}, bBeach | bJungle);
        d.aggressive = true; d.bolaAble = true;
        d.lmbDesc = "Cắn nhanh"; d.rmbDesc = "Phun nọc làm mù xanh & chậm 50%"; d.cDesc = "Phùng mang hù dọa";
    }
    {
        auto& d = reg(DinoSpeciesId::Velociraptor, "Velociraptor", "Thợ Săn Nhanh Nhẹn", DinoArchetype::Theropod, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Simple, ItemId::RawMutton, ItemId::SaddleRaptor, 18,
                      1.10f, 200.0f, 150.0f, 140.0f, 15.0f, 180.0f, 6.5f, 14.5f, 210.0f,
                      {145, 82, 58, 255}, {88, 48, 34, 255}, {235, 185, 75, 255}, bJungle | bMountain | bCarno);
        d.aggressive = true; d.packBonus = true; d.bolaAble = true;
        d.lmbDesc = "Cắn liên hoàn tốc độ cao"; d.rmbDesc = "Nhảy vồ ghìm chặt mục tiêu nhỏ"; d.cDesc = "Hú Pack Leader tăng tốc đánh cả đàn";
    }
    {
        auto& d = reg(DinoSpeciesId::TekRaptor, "Tek Raptor", "Raptor Cơ Khí Tek", DinoArchetype::Theropod, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Simple, ItemId::RawMutton, ItemId::SaddleRaptor, 18,
                      1.10f, 220.0f, 165.0f, 150.0f, 17.0f, 200.0f, 6.8f, 15.0f, 230.0f,
                      {85, 110, 135, 255}, {42, 54, 68, 255}, {75, 235, 255, 255}, bJungle | bMountain | bCarno);
        d.tek = true; d.aggressive = true; d.packBonus = true; d.bolaAble = true;
    }
    {
        auto& d = reg(DinoSpeciesId::Carnotaurus, "Carnotaurus", "Bò Sát Có Sừng Hung Hãn", DinoArchetype::Theropod, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::RawMutton, ItemId::SaddleCarno, 46,
                      1.55f, 420.0f, 300.0f, 300.0f, 35.0f, 350.0f, 5.8f, 12.2f, 320.0f,
                      {165, 62, 48, 255}, {108, 38, 30, 255}, {235, 185, 95, 255}, bMountain | bCarno | bJungle);
        d.aggressive = true;
        d.lmbDesc = "Cắn mạnh"; d.rmbDesc = "Húc đầu đẩy lùi & gây Chảy máu (Bleed)"; d.cDesc = "Gầm khiêu chiến";
    }
    {
        auto& d = reg(DinoSpeciesId::Allosaurus, "Allosaurus", "Sói Chúa Tiền Sử Theo Bầy", DinoArchetype::Theropod, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::RawMutton, ItemId::SaddleAllo, 67,
                      1.85f, 630.0f, 250.0f, 380.0f, 35.0f, 1000.0f, 6.0f, 13.0f, 420.0f,
                      {72, 105, 135, 255}, {44, 65, 88, 255}, {235, 95, 55, 255}, bMountain | bSnow | bRedwood);
        d.aggressive = true; d.packBonus = true;
        d.lmbDesc = "Cắn xé"; d.rmbDesc = "Đầu đàn Alpha tung đòn Chảy máu sâu 5% HP & làm chậm"; d.cDesc = "Hào quang đỏ Alpha Pack Leader (từ 3 con)";
    }
    {
        auto& d = reg(DinoSpeciesId::Tyrannosaurus, "Tyrannosaurus Rex", "Bạo Chúa T-Rex", DinoArchetype::Theropod, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Exceptional, ItemId::RawMutton, ItemId::SaddleRex, 74,
                      2.35f, 1100.0f, 420.0f, 500.0f, 62.0f, 1550.0f, 5.5f, 11.8f, 580.0f,
                      {112, 84, 58, 255}, {78, 56, 38, 255}, {225, 135, 55, 255}, bMountain | bCarno | bSnow);
        d.aggressive = true; d.trophyDrop = ItemId::TrophyRexArm;
        d.lmbDesc = "Cú cắn uy lực lớn đánh Boss"; d.rmbDesc = "Tiếng Gầm Uy Hiếp làm choáng & hoảng loạn thú nhỏ"; d.cDesc = "Duyệt binh đội hình";
    }
    {
        auto& d = reg(DinoSpeciesId::TekRex, "Tek Rex", "Bạo Chúa Cơ Khí Tek (Lv.180)", DinoArchetype::Theropod, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Exceptional, ItemId::RawMutton, ItemId::SaddleRex, 74,
                      2.40f, 1220.0f, 450.0f, 540.0f, 68.0f, 1650.0f, 5.7f, 12.2f, 600.0f,
                      {92, 118, 145, 255}, {44, 56, 72, 255}, {70, 235, 255, 255}, bMountain | bCarno);
        d.tek = true; d.aggressive = true; d.trophyDrop = ItemId::TrophyRexArm;
        d.lmbDesc = "Cắn Tek"; d.rmbDesc = "Gầm uy hiếp"; d.cDesc = "Cấp hoang dã tới Lv.180, rơi Element Dust";
    }
    {
        auto& d = reg(DinoSpeciesId::Spinosaurus, "Spinosaurus", "Thủy Quái Buồm Lưng", DinoArchetype::Theropod, DinoDiet::Piscivore,
                      TameMethod::Knockout, KibbleTier::Exceptional, ItemId::RawPrimeFish, ItemId::SaddleSpino, 71,
                      2.25f, 700.0f, 350.0f, 350.0f, 50.0f, 850.0f, 6.2f, 13.5f, 520.0f,
                      {72, 125, 118, 255}, {45, 78, 72, 255}, {235, 105, 55, 255}, bSwamp | bJungle);
        d.amphibious = true; d.aggressive = true; d.trophyDrop = ItemId::TrophySpinoSail;
        d.lmbDesc = "Cắn (4 chân) / Vả hai móng vuốt cực nhanh (2 chân)"; d.rmbDesc = "Chuyển Tư Thế 4 Chân <-> 2 Chân"; d.cDesc = "Hydrated Buff (+20% tốc, +25% công, hồi máu) khi chạm nước";
    }
    {
        auto& d = reg(DinoSpeciesId::Thylacoleo, "Thylacoleo", "Sư Tử Túi Leo Cây", DinoArchetype::Mammal, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Extraordinary, ItemId::CookedLambChop, ItemId::SaddleThyla, 51,
                      1.25f, 700.0f, 400.0f, 400.0f, 40.0f, 700.0f, 6.0f, 13.8f, 420.0f,
                      {165, 118, 78, 255}, {108, 76, 48, 255}, {225, 195, 155, 255}, bRedwood);
        d.climber = true; d.ambusher = true; d.aggressive = true; d.trophyDrop = ItemId::TrophyThylaClaw;
        d.lmbDesc = "Cào vuốt & bám leo thẳng đứng vách đá/cây"; d.rmbDesc = "Cắn gây Chảy Máu theo % máu tối đa"; d.cDesc = "Nhảy vồ hất ngã người cưỡi từ thân cây Hồng Sam";
    }
    {
        auto& d = reg(DinoSpeciesId::Yutyrannus, "Yutyrannus", "Chỉ Huy Chiến Trường Tuyết", DinoArchetype::Theropod, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Extraordinary, ItemId::RawMutton, ItemId::SaddleYuty, 80,
                      2.05f, 1100.0f, 420.0f, 500.0f, 55.0f, 1550.0f, 5.8f, 12.2f, 560.0f,
                      {215, 215, 225, 255}, {135, 128, 125, 255}, {245, 165, 55, 255}, bSnow);
        d.aggressive = true; d.trophyDrop = ItemId::TrophyRexArm;
        d.lmbDesc = "Cắn mạnh"; d.rmbDesc = "Courage Roar (+25% công & +20% thủ đồng minh)"; d.cDesc = "Fear Roar làm kẻ địch hoảng loạn bỏ chạy 20s";
    }
    {
        auto& d = reg(DinoSpeciesId::Daeodon, "Daeodon", "Lợn Chiến Hồi Máu", DinoArchetype::Mammal, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::RawMutton, ItemId::SaddleDaeodon, 59,
                      1.25f, 900.0f, 300.0f, 400.0f, 29.0f, 800.0f, 5.5f, 11.8f, 360.0f,
                      {122, 92, 72, 255}, {78, 56, 42, 255}, {110, 235, 110, 255}, bSnow);
        d.aggressive = true;
        d.lmbDesc = "Húc & cắn"; d.rmbDesc = "Hồi máu vùng tiêu hao Food"; d.cDesc = "Bật/Tắt Passive Healing phát hào quang xanh lá";
    }
    {
        auto& d = reg(DinoSpeciesId::Baryonyx, "Baryonyx", "Sát Thủ Hang Động & Sông Ngòi", DinoArchetype::Theropod, DinoDiet::Piscivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::RawPrimeFish, ItemId::SaddleBaryonyx, 49,
                      1.35f, 440.0f, 325.0f, 325.0f, 35.0f, 400.0f, 5.8f, 12.8f, 340.0f,
                      {78, 128, 108, 255}, {48, 82, 68, 255}, {165, 225, 185, 255}, bSwamp | bJungle);
        d.amphibious = true; d.aggressive = true;
        d.lmbDesc = "Cắn & ăn thịt cá hồi máu tức thì"; d.rmbDesc = "Dưới nước quật đuôi xoay làm CHOÁNG CỨNG mọi mục tiêu"; d.cDesc = "Lặn không cần Oxy";
    }
    {
        auto& d = reg(DinoSpeciesId::Megatherium, "Megatherium", "Lười Khổng Lồ Diệt Nhện", DinoArchetype::Mammal, DinoDiet::Omnivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::Honey, ItemId::SaddleMegatherium, 52,
                      1.65f, 740.0f, 400.0f, 725.0f, 32.0f, 1000.0f, 4.8f, 9.6f, 400.0f,
                      {125, 92, 64, 255}, {82, 58, 38, 255}, {215, 185, 135, 255}, bRedwood | bSnow);
        d.lmbDesc = "Đập vuốt (+250% công & +75% kháng khi hạ côn trùng/nhện!)"; d.rmbDesc = "Vả quét 2 tay thu nhiều Chitin"; d.cDesc = "Ngồi thư giãn";
    }
    {
        auto& d = reg(DinoSpeciesId::Giganotosaurus, "Giganotosaurus", "Ác Thần Giganotosaurus", DinoArchetype::Theropod, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Extraordinary, ItemId::RawMutton, ItemId::SaddleGiga, 96,
                      3.40f, 80000.0f, 400.0f, 700.0f, 500.0f, 10000.0f, 6.8f, 14.5f, 1600.0f,
                      {96, 82, 74, 255}, {58, 48, 42, 255}, {245, 55, 45, 255}, bMountain);
        d.aggressive = true; d.trophyDrop = ItemId::TrophyGigaHeart;
        d.lmbDesc = "Cú ngoạm khủng khiếp kèm Chảy Máu"; d.rmbDesc = "Tiếng gầm chấn động"; d.cDesc = "Thanh Nộ (Rage) đầy sẽ hất tung chủ nhân & tấn công tất cả!";
    }
    {
        auto& d = reg(DinoSpeciesId::Carcharodontosaurus, "Carcharodontosaurus", "Cá Mập Răng Cưa Cuồng Huyết", DinoArchetype::Theropod, DinoDiet::Carnivore,
                      TameMethod::Special, KibbleTier::Extraordinary, ItemId::RawMutton, ItemId::SaddleCarchar, 96,
                      3.30f, 70000.0f, 450.0f, 750.0f, 211.0f, 10000.0f, 7.0f, 15.2f, 1500.0f,
                      {125, 68, 56, 255}, {76, 38, 32, 255}, {235, 110, 65, 255}, bMountain);
        d.aggressive = true; d.trophyDrop = ItemId::TrophyGigaHeart;
        d.lmbDesc = "Cắn tích lũy Bloodrage tăng sát thương & tốc độ mỗi mạng hạ gục"; d.rmbDesc = "Quật đuôi hất lùi"; d.cDesc = "Gầm Bloodrage tăng tốc đồng minh";
    }
    reg(DinoSpeciesId::Compsognathus, "Compsognathus", "Compy Tí Hon Theo Bầy", DinoArchetype::SmallBiped, DinoDiet::Carnivore,
        TameMethod::Knockout, KibbleTier::None, ItemId::RawPrimeMeat, ItemId::None, 0,
        0.42f, 50.0f, 100.0f, 25.0f, 4.0f, 25.0f, 5.0f, 9.5f, 100.0f,
        {88, 128, 72, 255}, {58, 86, 46, 255}, {215, 195, 95, 255}, bJungle | bBeach).packBonus = true;
    {
        auto& d = reg(DinoSpeciesId::Troodon, "Troodon", "Ác Quỷ Bóng Đêm Troodon", DinoArchetype::SmallBiped, DinoDiet::Carnivore,
                      TameMethod::Special, KibbleTier::None, ItemId::RawMeat, ItemId::None, 0,
                      0.75f, 200.0f, 150.0f, 140.0f, 9.0f, 150.0f, 6.2f, 12.8f, 300.0f,
                      {105, 82, 65, 255}, {58, 44, 34, 255}, {255, 195, 55, 255}, bJungle | bRedwood);
        d.aggressive = true; d.bolaAble = true; d.packBonus = true;
        d.lmbDesc = "Cắn tiêm độc làm ngất Torpor cực mạnh"; d.rmbDesc = "Mắt sáng rực ban đêm"; d.cDesc = "Thuần hóa bằng cách hiến tế thú thuần hóa vào ban đêm";
    }
    reg(DinoSpeciesId::TerrorBird, "Terror Bird", "Chim Kinh Hoàng Lướt Gió", DinoArchetype::SmallBiped, DinoDiet::Carnivore,
        TameMethod::Knockout, KibbleTier::Regular, ItemId::RawMutton, ItemId::SaddleUniversal, 33,
        1.15f, 270.0f, 160.0f, 120.0f, 18.0f, 300.0f, 6.2f, 13.5f, 260.0f,
        {165, 115, 65, 255}, {92, 62, 34, 255}, {225, 85, 55, 255}, bRedwood | bMountain).aggressive = true;
    {
        auto& d = reg(DinoSpeciesId::Direwolf, "Direwolf", "Sói Tuyết Theo Bầy", DinoArchetype::Mammal, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::RawMutton, ItemId::None, 0,
                      1.15f, 330.0f, 260.0f, 170.0f, 33.0f, 450.0f, 6.4f, 14.0f, 260.0f,
                      {195, 195, 205, 255}, {125, 125, 135, 255}, {235, 185, 75, 255}, bSnow | bCave);
        d.rideable = true; d.aggressive = true; d.packBonus = true; d.bolaAble = true;
        d.lmbDesc = "Cắn nhanh (không cần Yên vẫn cưỡi được)"; d.rmbDesc = "Đánh hơi phát hiện thú yếu & Hộp Ghi chú"; d.cDesc = "Hú Pack Leader tăng sát thương cả bầy";
    }
    {
        auto& d = reg(DinoSpeciesId::Sabertooth, "Sabertooth", "Hổ Răng Kiếm", DinoArchetype::Mammal, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::RawMutton, ItemId::SaddleSabertooth, 37,
                      1.15f, 250.0f, 200.0f, 200.0f, 29.0f, 500.0f, 6.2f, 13.5f, 250.0f,
                      {195, 145, 82, 255}, {135, 92, 48, 255}, {245, 240, 225, 255}, bMountain | bSnow | bCarno);
        d.aggressive = true; d.bolaAble = true;
        d.lmbDesc = "Cắn thu hoạch nhiều Hide/Chitin/Keratin"; d.rmbDesc = "Nhảy vọt xa vượt địa hình"; d.cDesc = "Gầm cảnh báo";
    }
    {
        auto& d = reg(DinoSpeciesId::Direbear, "Direbear", "Gấu Khổng Lồ Đua Tốc Độ", DinoArchetype::Mammal, DinoDiet::Omnivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::Honey, ItemId::SaddleDirebear, 45,
                      1.40f, 400.0f, 500.0f, 650.0f, 50.0f, 1000.0f, 5.2f, 16.5f, 340.0f,
                      {110, 72, 46, 255}, {72, 46, 28, 255}, {225, 185, 125, 255}, bRedwood);
        d.lmbDesc = "Cắn & hái Fiber/Mật ong"; d.rmbDesc = "Vả gấu sát thương cực cao"; d.cDesc = "Chạy nước rút càng lâu càng nhanh!";
    }
    reg(DinoSpeciesId::Hyaenodon, "Hyaenodon", "Linh Cẩu Hồi Máu Khi Ăn Xác", DinoArchetype::Mammal, DinoDiet::Carnivore,
        TameMethod::Passive, KibbleTier::None, ItemId::RawPrimeMeat, ItemId::None, 0,
        0.92f, 175.0f, 260.0f, 170.0f, 16.0f, 450.0f, 6.0f, 12.5f, 220.0f,
        {145, 118, 86, 255}, {72, 56, 40, 255}, {215, 175, 115, 255}, bMountain).packBonus = true;
    {
        auto& d = reg(DinoSpeciesId::Purlovia, "Purlovia", "Quái Thú Độn Thổ Phục Kích", DinoArchetype::Mammal, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::RawMutton, ItemId::None, 0,
                      1.15f, 275.0f, 260.0f, 400.0f, 32.0f, 500.0f, 5.2f, 11.5f, 280.0f,
                      {128, 102, 76, 255}, {82, 62, 46, 255}, {235, 195, 135, 255}, bRedwood | bSnow | bCave);
        d.ambusher = true; d.aggressive = true;
        d.lmbDesc = "Vồ từ dưới đất hất ngã & làm choáng người cưỡi"; d.rmbDesc = "Đào hố ẩn mình"; d.cDesc = "Cất giấu đồ dưới lòng đất";
    }
    {
        auto& d = reg(DinoSpeciesId::Kaprosuchus, "Kaprosuchus", "Cá Sấu Đầm Lầy Nhảy Vồ", DinoArchetype::QuadrupedHeavy, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::RawMutton, ItemId::None, 0,
                      1.05f, 200.0f, 350.0f, 140.0f, 25.0f, 200.0f, 6.0f, 12.5f, 260.0f,
                      {82, 105, 58, 255}, {52, 68, 36, 255}, {215, 185, 85, 255}, bSwamp);
        d.amphibious = true; d.aggressive = true; d.bolaAble = true;
        d.lmbDesc = "Cắn"; d.rmbDesc = "Ngoạm phi thân hất người chơi khỏi thú cưỡi"; d.cDesc = "Bơi lặn nhanh";
    }
    {
        auto& d = reg(DinoSpeciesId::Sarcosuchus, "Sarcosuchus", "Cá Sấu Khổng Lồ Đầm Lầy", DinoArchetype::QuadrupedHeavy, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::RawMutton, ItemId::SaddleSarco, 35,
                      1.65f, 400.0f, 450.0f, 300.0f, 35.0f, 400.0f, 4.5f, 14.5f, 320.0f,
                      {68, 98, 56, 255}, {44, 64, 36, 255}, {175, 195, 105, 255}, bSwamp);
        d.amphibious = true; d.aggressive = true; d.trophyDrop = ItemId::TrophySarcoSkin;
        d.lmbDesc = "Cắn xoay người Death Roll"; d.rmbDesc = "Phóng lướt siêu tốc trong nước"; d.cDesc = "Rình dưới mặt nước";
    }
    {
        auto& d = reg(DinoSpeciesId::Titanoboa, "Titanoboa", "Trăn Khổng Lồ Đầm Lầy", DinoArchetype::Serpent, DinoDiet::Carnivore,
                      TameMethod::Special, KibbleTier::None, ItemId::FertilizedEgg, ItemId::None, 0,
                      1.50f, 170.0f, 150.0f, 150.0f, 30.0f, 175.0f, 5.0f, 8.5f, 300.0f,
                      {88, 118, 62, 255}, {54, 74, 38, 255}, {235, 195, 65, 255}, bSwamp | bCave);
        d.aggressive = true; d.trophyDrop = ItemId::TrophyTitanoboaVenom;
        d.lmbDesc = "Cắn tiêm nọc gây Torpor cực nhanh"; d.rmbDesc = "Miễn nhiễm gây mê bằng tên/phi tiêu"; d.cDesc = "Thuần hóa bằng Trứng Thụ Tinh (Fertilized Egg)";
    }
    {
        auto& d = reg(DinoSpeciesId::Beelzebufo, "Beelzebufo", "Ếch Quỷ Tạo Xi Măng", DinoArchetype::QuadrupedHeavy, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::RawMutton, ItemId::SaddleUniversal, 40,
                      1.00f, 220.0f, 190.0f, 160.0f, 12.0f, 200.0f, 5.5f, 13.0f, 250.0f,
                      {85, 135, 72, 255}, {145, 165, 65, 255}, {235, 165, 55, 255}, bSwamp);
        d.amphibious = true;
        d.lmbDesc = "Quất lưỡi liếm xác côn trùng tạo trực tiếp Cementing Paste!"; d.rmbDesc = "Quất lưỡi gây Torpor"; d.cDesc = "Nhảy cao vượt đầm lầy";
    }
    reg(DinoSpeciesId::WoollyRhino, "Woolly Rhino", "Tê Giác Lông Mượt", DinoArchetype::QuadrupedHeavy, DinoDiet::Herbivore,
        TameMethod::Knockout, KibbleTier::Superior, ItemId::Rockarrot, ItemId::SaddleWoollyRhino, 53,
        1.50f, 500.0f, 120.0f, 750.0f, 40.0f, 600.0f, 4.8f, 15.5f, 380.0f,
        {135, 102, 72, 255}, {88, 65, 45, 255}, {235, 228, 210, 255}, bSnow);

    {
        auto& d = reg(DinoSpeciesId::Pteranodon, "Pteranodon", "Thằn Lằn Bay Cơ Động", DinoArchetype::Flyer, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Regular, ItemId::RawMutton, ItemId::SaddlePteranodon, 38,
                      1.10f, 210.0f, 150.0f, 120.0f, 18.0f, 120.0f, 6.0f, 19.5f, 220.0f,
                      {145, 155, 105, 255}, {92, 98, 65, 255}, {225, 85, 55, 255}, bBeach | bJungle | bm(BiomeType::HerbivoreIsland));
        d.flyer = true; d.bolaAble = true;
        d.lmbDesc = "Mổ cắn"; d.rmbDesc = "Gắp sinh vật nhỏ bằng chân"; d.cDesc = "Lộn nhào khoan không khí (Barrel Roll)";
    }
    {
        auto& d = reg(DinoSpeciesId::Argentavis, "Argentavis", "Đại Bàng Khổng Lồ Vận Tải", DinoArchetype::Flyer, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::RawMutton, ItemId::SaddleArgentavis, 62,
                      1.45f, 365.0f, 400.0f, 400.0f, 25.0f, 600.0f, 6.2f, 16.5f, 380.0f,
                      {155, 118, 82, 255}, {96, 68, 46, 255}, {235, 225, 205, 255}, bMountain | bCarno | bSnow);
        d.flyer = true; d.aggressive = true; d.trophyDrop = ItemId::TrophyArgentTalon;
        d.lmbDesc = "Mổ (hồi máu siêu tốc khi ăn xác); -50% nặng Metal/Obsidian/Crystal/Stone"; d.rmbDesc = "Gắp thú bằng chân thả Lồng Bẫy"; d.cDesc = "Gắp thêm 1 thú nhỏ bằng mỏ; Yên kiêm Bàn Rèn (Smithy)";
    }
    {
        auto& d = reg(DinoSpeciesId::Tapejara, "Tapejara", "Chiến Cơ Lên Thẳng 3 Chỗ", DinoArchetype::Flyer, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::RawMutton, ItemId::SaddleTapejara, 55,
                      1.25f, 325.0f, 250.0f, 280.0f, 18.0f, 450.0f, 6.0f, 17.0f, 360.0f,
                      {82, 138, 165, 255}, {48, 85, 108, 255}, {245, 95, 65, 255}, bJungle | bRedwood);
        d.flyer = true; d.climber = true; d.bolaAble = true;
        d.lmbDesc = "Cắn"; d.rmbDesc = "Bám vách đá thẳng đứng / Gắp thú nhỏ"; d.cDesc = "Bay 4 hướng tiến/lùi/ngang/thẳng đứng, chở 3 người";
    }
    {
        auto& d = reg(DinoSpeciesId::Quetzalcoatlus, "Quetzalcoatlus", "Pháo Đài Bay Quetzal", DinoArchetype::Flyer, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Extraordinary, ItemId::RawMutton, ItemId::SaddleQuetzal, 97,
                      2.45f, 1200.0f, 800.0f, 820.0f, 32.0f, 1850.0f, 7.0f, 15.0f, 680.0f,
                      {125, 135, 145, 255}, {78, 86, 95, 255}, {235, 125, 55, 255}, bMountain | bRedwood | bJungle);
        d.flyer = true; d.platformSaddle = true;
        d.lmbDesc = "Mổ"; d.rmbDesc = "Gắp thú cỡ trung bình (Anky, Doedi, Mammoth)"; d.cDesc = "Không tự hạ cánh; Platform Saddle xây căn cứ bay";
    }
    {
        auto& d = reg(DinoSpeciesId::TekQuetzal, "Tek Quetzal", "Pháo Đài Bay Cơ Khí Tek", DinoArchetype::Flyer, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Extraordinary, ItemId::RawMutton, ItemId::SaddleQuetzal, 97,
                      2.50f, 1320.0f, 850.0f, 880.0f, 36.0f, 1950.0f, 7.2f, 15.5f, 720.0f,
                      {96, 122, 148, 255}, {46, 58, 72, 255}, {75, 235, 255, 255}, bMountain | bRedwood);
        d.flyer = true; d.tek = true; d.platformSaddle = true;
    }
    reg(DinoSpeciesId::Pelagornis, "Pelagornis", "Bồ Nông Lướt Sóng", DinoArchetype::Flyer, DinoDiet::Piscivore,
        TameMethod::Knockout, KibbleTier::Regular, ItemId::RawFishMeat, ItemId::SaddleUniversal, 43,
        1.05f, 240.0f, 180.0f, 150.0f, 16.0f, 150.0f, 5.5f, 16.0f, 220.0f,
        {225, 225, 225, 255}, {125, 135, 145, 255}, {235, 175, 65, 255}, bOcean | bBeach).flyer = true;
    {
        auto& d = reg(DinoSpeciesId::Ichthyornis, "Ichthyornis", "Mòng Biển Ăn Cướp", DinoArchetype::Flyer, DinoDiet::Piscivore,
                      TameMethod::Knockout, KibbleTier::Simple, ItemId::RawPrimeFish, ItemId::None, 0,
                      0.70f, 145.0f, 120.0f, 55.0f, 12.0f, 120.0f, 6.0f, 14.0f, 180.0f,
                      {225, 230, 235, 255}, {92, 102, 118, 255}, {245, 185, 65, 255}, bBeach);
        d.flyer = true; d.thief = true; d.shoulderPet = true; d.bolaAble = true;
        d.lmbDesc = "Sà xuống cướp thức ăn/vũ khí trên tay người chơi"; d.rmbDesc = "Đặt lên vai & săn cá Prime Fish";
    }
    {
        auto& d = reg(DinoSpeciesId::Otter, "Otter", "Rái Cá Quàng Cổ Giữ Ấm", DinoArchetype::Mammal, DinoDiet::Piscivore,
                      TameMethod::Passive, KibbleTier::None, ItemId::RawFishMeat, ItemId::None, 0,
                      0.50f, 40.0f, 180.0f, 30.0f, 10.0f, 40.0f, 4.0f, 7.5f, 120.0f,
                      {125, 92, 62, 255}, {88, 64, 42, 255}, {215, 195, 155, 255}, bJungle | bm(BiomeType::HiddenLake));
        d.shoulderPet = true; d.amphibious = true;
        d.lmbDesc = "Đặt lên vai (F) sưởi ấm/làm mát cực mạnh"; d.rmbDesc = "Mang nhiều Cổ Vật cùng lúc trong túi!"; d.cDesc = "Giảm 50% trọng lượng túi";
    }
    {
        auto& d = reg(DinoSpeciesId::Mesopithecus, "Mesopithecus", "Khỉ Nhỏ Ném Phân", DinoArchetype::BipedApe, DinoDiet::Herbivore,
                      TameMethod::Passive, KibbleTier::Basic, ItemId::Mejoberry, ItemId::None, 0,
                      0.52f, 115.0f, 100.0f, 70.0f, 12.0f, 60.0f, 4.5f, 9.0f, 140.0f,
                      {155, 118, 78, 255}, {98, 72, 46, 255}, {225, 185, 145, 255}, bJungle | bRedwood);
        d.shoulderPet = true;
        d.lmbDesc = "Ném phân làm chậm kẻ địch"; d.rmbDesc = "Mở khóa cửa từ bên trong"; d.cDesc = "Đặt lên vai (F)";
    }
    {
        auto& d = reg(DinoSpeciesId::Dimorphodon, "Dimorphodon", "Vệ Sĩ Vai Dimorphodon", DinoArchetype::Flyer, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Basic, ItemId::RawMutton, ItemId::None, 0,
                      0.58f, 125.0f, 150.0f, 50.0f, 23.0f, 50.0f, 5.5f, 13.5f, 160.0f,
                      {118, 135, 72, 255}, {76, 88, 46, 255}, {235, 145, 55, 255}, bJungle | bSwamp | bRedwood);
        d.flyer = true; d.shoulderPet = true; d.bolaAble = true;
        d.lmbDesc = "Lao vào cắn bảo vệ chủ nhân (nhắm trực tiếp người cưỡi)"; d.rmbDesc = "Đặt lên vai (F)";
    }
    {
        auto& d = reg(DinoSpeciesId::Microraptor, "Microraptor", "Sát Thủ Hất Người Cưỡi", DinoArchetype::Flyer, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::None, ItemId::RareFlower, ItemId::None, 0,
                      0.55f, 130.0f, 100.0f, 45.0f, 8.0f, 75.0f, 6.0f, 15.0f, 180.0f,
                      {45, 58, 82, 255}, {28, 36, 52, 255}, {245, 175, 55, 255}, bRedwood);
        d.flyer = true; d.shoulderPet = true; d.aggressive = true; d.bolaAble = true;
        d.lmbDesc = "Lao vào hất văng người cưỡi khỏi thú và làm choáng 10s!"; d.rmbDesc = "Đặt lên vai (F)";
    }
    reg(DinoSpeciesId::Archaeopteryx, "Archaeopteryx", "Dù Lượn Sống", DinoArchetype::SmallBiped, DinoDiet::Carnivore,
        TameMethod::Knockout, KibbleTier::None, ItemId::Chitin, ItemId::None, 0,
        0.55f, 125.0f, 100.0f, 30.0f, 5.0f, 100.0f, 4.5f, 8.5f, 160.0f,
        {135, 105, 68, 255}, {88, 66, 42, 255}, {215, 185, 85, 255}, bRedwood).shoulderPet = true;
    reg(DinoSpeciesId::Hesperornis, "Hesperornis", "Vịt Trứng Vàng", DinoArchetype::SmallBiped, DinoDiet::Piscivore,
        TameMethod::Passive, KibbleTier::None, ItemId::RawFishMeat, ItemId::None, 0,
        0.65f, 95.0f, 100.0f, 65.0f, 10.0f, 65.0f, 3.8f, 7.5f, 140.0f,
        {65, 85, 95, 255}, {205, 195, 175, 255}, {245, 205, 55, 255}, bJungle).amphibious = true;

    {
        auto& d = reg(DinoSpeciesId::Araneo, "Araneo", "Nhện Hang Bắn Tơ", DinoArchetype::Spider, DinoDiet::Carrion,
                      TameMethod::Passive, KibbleTier::None, ItemId::SpoiledMeat, ItemId::SaddleUniversal, 40,
                      0.95f, 150.0f, 100.0f, 100.0f, 10.0f, 80.0f, 5.2f, 9.5f, 220.0f,
                      {55, 48, 52, 255}, {35, 30, 34, 255}, {215, 55, 55, 255}, bCave);
        d.aggressive = true;
        d.lmbDesc = "Cắn độc nhẹ"; d.rmbDesc = "Phóng tơ làm chậm 50%";
    }
    {
        auto& d = reg(DinoSpeciesId::Pulmonoscorpius, "Pulmonoscorpius", "Bọ Cạp Chích Độc Ngất", DinoArchetype::Spider, DinoDiet::Carrion,
                      TameMethod::Passive, KibbleTier::None, ItemId::SpoiledMeat, ItemId::SaddleUniversal, 22,
                      1.05f, 280.0f, 200.0f, 200.0f, 15.0f, 150.0f, 5.0f, 9.8f, 240.0f,
                      {125, 62, 42, 255}, {78, 38, 26, 255}, {235, 195, 65, 255}, bMountain | bCave);
        d.aggressive = true;
        d.lmbDesc = "Chích đuôi gây Torpor theo thời gian"; d.rmbDesc = "Kẹp càng";
    }
    {
        auto& d = reg(DinoSpeciesId::Arthropluera, "Arthropluera", "Rết Khổng Lồ Phun Axit", DinoArchetype::Serpent, DinoDiet::Carrion,
                      TameMethod::Passive, KibbleTier::None, ItemId::SpoiledMeat, ItemId::SaddleUniversal, 54,
                      1.45f, 500.0f, 200.0f, 100.0f, 18.0f, 175.0f, 5.0f, 9.0f, 340.0f,
                      {145, 55, 48, 255}, {48, 42, 45, 255}, {145, 245, 65, 255}, bCave);
        d.aggressive = true;
        d.lmbDesc = "Cắn phản sát thương cận chiến"; d.rmbDesc = "Phun Axit PHÁ HỦY TỨC THÌ giáp người chơi & phá đá/kim loại";
    }
    reg(DinoSpeciesId::Onyc, "Onyc", "Dơi Quỷ Hang Động", DinoArchetype::Flyer, DinoDiet::Carnivore,
        TameMethod::Passive, KibbleTier::None, ItemId::RawPrimeMeat, ItemId::None, 0,
        0.75f, 250.0f, 100.0f, 50.0f, 35.0f, 0.0f, 5.8f, 11.5f, 260.0f,
        {58, 48, 52, 255}, {36, 30, 32, 255}, {195, 65, 65, 255}, bCave).flyer = true;
    m_dinos[static_cast<size_t>(DinoSpeciesId::Onyc)].aggressive = true;
    reg(DinoSpeciesId::Megalania, "Megalania", "Thằn Lằn Bò Trần Hang", DinoArchetype::QuadrupedHeavy, DinoDiet::Carnivore,
        TameMethod::Knockout, KibbleTier::Exceptional, ItemId::RawMutton, ItemId::SaddleUniversal, 73,
        1.25f, 480.0f, 400.0f, 400.0f, 10.0f, 700.0f, 5.0f, 10.5f, 420.0f,
        {95, 118, 108, 255}, {58, 74, 68, 255}, {185, 235, 125, 255}, bCave).climber = true;
    reg(DinoSpeciesId::TitanomyrmaDrone, "Titanomyrma Drone", "Kiến Thợ Đầm Lầy", DinoArchetype::Insect, DinoDiet::Carrion,
        TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
        0.48f, 35.0f, 100.0f, 50.0f, 7.0f, 50.0f, 4.5f, 8.0f, 0.0f,
        {115, 58, 38, 255}, {68, 34, 22, 255}, {215, 135, 55, 255}, bJungle | bSwamp).aggressive = true;
    reg(DinoSpeciesId::TitanomyrmaSoldier, "Titanomyrma Soldier", "Kiến Lính Có Cánh", DinoArchetype::Insect, DinoDiet::Carrion,
        TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
        0.60f, 50.0f, 100.0f, 50.0f, 12.0f, 75.0f, 5.5f, 10.5f, 0.0f,
        {135, 52, 35, 255}, {82, 32, 20, 255}, {235, 165, 65, 255}, bJungle | bSwamp).flyer = true;
    reg(DinoSpeciesId::Meganeura, "Meganeura", "Chuồn Chuồn Khổng Lồ", DinoArchetype::Insect, DinoDiet::Carrion,
        TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
        0.58f, 45.0f, 100.0f, 50.0f, 10.0f, 100.0f, 5.5f, 10.0f, 0.0f,
        {78, 125, 92, 255}, {48, 78, 56, 255}, {145, 225, 185, 255}, bSwamp | bJungle).flyer = true;
    reg(DinoSpeciesId::Leech, "Leech", "Đỉa Đầm Lầy", DinoArchetype::Serpent, DinoDiet::Carnivore,
        TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
        0.38f, 120.0f, 100.0f, 50.0f, 7.0f, 0.0f, 3.5f, 5.5f, 0.0f,
        {72, 48, 42, 255}, {45, 30, 26, 255}, {165, 55, 55, 255}, bSwamp).amphibious = true;
    {
        auto& d = reg(DinoSpeciesId::DiseasedLeech, "Diseased Leech", "Đỉa Truyền Sốt Đầm Lầy", DinoArchetype::Serpent, DinoDiet::Carnivore,
                      TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
                      0.42f, 150.0f, 100.0f, 50.0f, 9.0f, 0.0f, 3.8f, 6.0f, 0.0f,
                      {125, 165, 55, 255}, {78, 105, 35, 255}, {205, 245, 75, 255}, bSwamp | bCave);
        d.amphibious = true; d.aggressive = true;
        d.lmbDesc = "Bám lên người chơi gây Sốt Đầm Lầy (đốt bằng Lửa Trại!)";
    }

    {
        auto& d = reg(DinoSpeciesId::Cnidaria, "Cnidaria", "Sứa Điện Tê Liệt", DinoArchetype::Swimmer, DinoDiet::Carnivore,
                      TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
                      0.85f, 180.0f, 100.0f, 50.0f, 15.0f, 250.0f, 2.5f, 3.5f, 0.0f,
                      {110, 225, 245, 255}, {185, 125, 245, 255}, {145, 255, 255, 255}, bOcean);
        d.swimmer = true; d.aggressive = true;
        d.lmbDesc = "Giật điện hất người cưỡi & rơi Bio Toxin";
    }
    {
        auto& d = reg(DinoSpeciesId::Electrophorus, "Electrophorus", "Lươn Điện Đại Dương", DinoArchetype::Serpent, DinoDiet::Carnivore,
                      TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
                      0.95f, 180.0f, 100.0f, 150.0f, 10.0f, 175.0f, 5.5f, 9.5f, 0.0f,
                      {65, 115, 145, 255}, {40, 72, 92, 255}, {85, 225, 255, 255}, bOcean);
        d.swimmer = true; d.aggressive = true;
    }
    reg(DinoSpeciesId::Coelacanth, "Coelacanth", "Cá Cổ Coelacanth", DinoArchetype::Swimmer, DinoDiet::Herbivore,
        TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
        0.55f, 30.0f, 100.0f, 100.0f, 0.0f, 15.0f, 3.0f, 5.0f, 0.0f,
        {85, 118, 128, 255}, {55, 78, 86, 255}, {165, 195, 205, 255}, bOcean | bJungle).swimmer = true;
    reg(DinoSpeciesId::SabertoothSalmon, "Sabertooth Salmon", "Cá Hồi Răng Kiếm", DinoArchetype::Swimmer, DinoDiet::Carnivore,
        TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
        0.58f, 65.0f, 100.0f, 100.0f, 4.0f, 15.0f, 3.5f, 7.0f, 0.0f,
        {175, 95, 92, 255}, {118, 138, 145, 255}, {235, 145, 125, 255}, bJungle | bSnow).swimmer = true;
    reg(DinoSpeciesId::Piranha, "Piranha", "Cá Hổ Piranha", DinoArchetype::Swimmer, DinoDiet::Carnivore,
        TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
        0.48f, 150.0f, 100.0f, 100.0f, 22.0f, 250.0f, 5.0f, 9.0f, 0.0f,
        {118, 135, 95, 255}, {195, 65, 55, 255}, {235, 185, 75, 255}, bSwamp | bJungle).swimmer = true;
    m_dinos[static_cast<size_t>(DinoSpeciesId::Piranha)].aggressive = true;
    reg(DinoSpeciesId::Ichthyosaurus, "Ichthyosaurus", "Cá Heo Tiền Sử Siêu Nhanh", DinoArchetype::Swimmer, DinoDiet::Piscivore,
        TameMethod::Passive, KibbleTier::Simple, ItemId::RawPrimeMeat, ItemId::SaddleUniversal, 13,
        1.15f, 275.0f, 300.0f, 250.0f, 15.0f, 300.0f, 7.5f, 16.5f, 200.0f,
        {115, 145, 175, 255}, {72, 95, 118, 255}, {215, 225, 235, 255}, bOcean).swimmer = true;
    {
        auto& d = reg(DinoSpeciesId::Megalodon, "Megalodon", "Cá Mập Khổng Lồ Đại Dương", DinoArchetype::Swimmer, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::RawMutton, ItemId::SaddleMegalodon, 47,
                      2.15f, 600.0f, 320.0f, 300.0f, 40.0f, 800.0f, 6.2f, 13.5f, 420.0f,
                      {98, 112, 128, 255}, {62, 72, 84, 255}, {235, 235, 240, 255}, bOcean);
        d.swimmer = true; d.aggressive = true; d.packBonus = true; d.trophyDrop = ItemId::TrophyMegalodonTooth;
        d.lmbDesc = "Cắn gây Chảy Máu & Pack Bonus theo bầy";
    }
    {
        auto& d = reg(DinoSpeciesId::Basilosaurus, "Basilosaurus", "Cá Voi Miễn Nhiễm Điện", DinoArchetype::Swimmer, DinoDiet::Carnivore,
                      TameMethod::Passive, KibbleTier::Exceptional, ItemId::RawMutton, ItemId::SaddleBasilosaurus, 60,
                      2.55f, 2400.0f, 300.0f, 700.0f, 47.0f, 2000.0f, 5.5f, 10.5f, 540.0f,
                      {88, 108, 128, 255}, {56, 70, 86, 255}, {215, 205, 175, 255}, bOcean);
        d.swimmer = true; d.trophyDrop = ItemId::TrophyBasiloBlubber;
        d.lmbDesc = "Miễn nhiễm điện Cnidaria/Lươn & tự sản xuất Oil"; d.rmbDesc = "Hồi máu siêu nhanh gần mặt nước";
    }
    {
        auto& d = reg(DinoSpeciesId::Plesiosaurus, "Plesiosaurus", "Quái Thú Hồ Loch Ness", DinoArchetype::Swimmer, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Superior, ItemId::RawMutton, ItemId::SaddlePlesiosaur, 84,
                      2.75f, 2400.0f, 800.0f, 800.0f, 75.0f, 1600.0f, 7.2f, 15.0f, 560.0f,
                      {82, 122, 138, 255}, {52, 78, 92, 255}, {175, 215, 225, 255}, bOcean);
        d.swimmer = true; d.aggressive = true; d.platformSaddle = true;
    }
    {
        auto& d = reg(DinoSpeciesId::Mosasaurus, "Mosasaurus", "Bạo Chúa Đại Dương", DinoArchetype::Swimmer, DinoDiet::Carnivore,
                      TameMethod::Knockout, KibbleTier::Extraordinary, ItemId::RawMutton, ItemId::SaddleMosa, 93,
                      3.40f, 3600.0f, 400.0f, 1300.0f, 100.0f, 3000.0f, 7.8f, 16.5f, 920.0f,
                      {68, 92, 118, 255}, {42, 58, 76, 255}, {205, 225, 245, 255}, bm(BiomeType::DeepOcean));
        d.swimmer = true; d.aggressive = true; d.platformSaddle = true;
    }
    {
        auto& d = reg(DinoSpeciesId::Tusoteuthis, "Tusoteuthis", "Mực Khổng Lồ Kẹp Hút Máu", DinoArchetype::Squid, DinoDiet::Carnivore,
                      TameMethod::Passive, KibbleTier::None, ItemId::BlackPearls, ItemId::SaddleTuso, 91,
                      3.20f, 2700.0f, 300.0f, 800.0f, 65.0f, 1800.0f, 6.8f, 14.5f, 920.0f,
                      {145, 58, 78, 255}, {92, 36, 48, 255}, {235, 165, 115, 255}, bm(BiomeType::DeepOcean));
        d.swimmer = true; d.aggressive = true; d.trophyDrop = ItemId::TrophyTusoTentacle;
        d.lmbDesc = "Quất xúc tu"; d.rmbDesc = "Kẹp chặt mục tiêu hút máu & truyền Torpor cực mạnh"; d.cDesc = "Phun mực đen thoát thân";
    }
    reg(DinoSpeciesId::Diplocaulus, "Diplocaulus", "Bình Oxy Sống", DinoArchetype::QuadrupedHeavy, DinoDiet::Carnivore,
        TameMethod::Knockout, KibbleTier::Simple, ItemId::RawPrimeMeat, ItemId::None, 0,
        0.78f, 190.0f, 200.0f, 150.0f, 10.0f, 220.0f, 4.5f, 12.0f, 180.0f,
        {105, 128, 82, 255}, {68, 84, 52, 255}, {195, 215, 115, 255}, bSwamp).amphibious = true;
    reg(DinoSpeciesId::Eurypterid, "Eurypterid", "Bọ Cạp Biển Ngọc Trai Đen", DinoArchetype::Spider, DinoDiet::Carnivore,
        TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
        0.72f, 160.0f, 100.0f, 50.0f, 7.0f, 0.0f, 3.2f, 5.0f, 0.0f,
        {85, 72, 62, 255}, {52, 44, 38, 255}, {175, 145, 95, 255}, bm(BiomeType::DeepOcean)).swimmer = true;
    reg(DinoSpeciesId::Ammonite, "Ammonite", "Ốc Cổ Mật Hóa Cuồng", DinoArchetype::Swimmer, DinoDiet::Herbivore,
        TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
        0.65f, 155.0f, 100.0f, 50.0f, 0.0f, 100.0f, 2.5f, 4.0f, 0.0f,
        {175, 125, 85, 255}, {125, 85, 55, 255}, {235, 195, 115, 255}, bm(BiomeType::DeepOcean)).swimmer = true;
    reg(DinoSpeciesId::Liopleurodon, "Liopleurodon", "Thần Tài Săn Rương Biển", DinoArchetype::Swimmer, DinoDiet::Carnivore,
        TameMethod::Passive, KibbleTier::None, ItemId::Honey, ItemId::None, 0,
        1.85f, 3200.0f, 800.0f, 800.0f, 40.0f, 1500.0f, 7.0f, 14.0f, 350.0f,
        {95, 155, 185, 255}, {58, 98, 122, 255}, {245, 225, 115, 255}, bm(BiomeType::DeepOcean)).swimmer = true;
    reg(DinoSpeciesId::Trilobite, "Trilobite", "Bọ Ba Thùy Đáy Biển", DinoArchetype::Insect, DinoDiet::Herbivore,
        TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
        0.50f, 700.0f, 100.0f, 50.0f, 0.0f, 20.0f, 2.0f, 3.0f, 0.0f,
        {115, 108, 92, 255}, {76, 70, 58, 255}, {185, 175, 145, 255}, bBeach | bOcean).amphibious = true;
    {
        auto& d = reg(DinoSpeciesId::Yeti, "Yeti", "Quái Vật Hang Băng Lv.200+", DinoArchetype::BipedApe, DinoDiet::Carnivore,
                      TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
                      1.85f, 2100.0f, 400.0f, 600.0f, 95.0f, 1500.0f, 5.5f, 11.5f, 0.0f,
                      {225, 232, 240, 255}, {165, 182, 198, 255}, {95, 195, 255, 255}, bCave);
        d.aggressive = true;
    }

    auto mkAlpha = [&](DinoSpeciesId id, const std::string& name, DinoArchetype arch, float scale,
                       float hp, float dmg, float walk, float sprint, ItemId trophy, uint32_t biomes, bool swim) {
        auto& d = reg(id, name, "Biến Thể Alpha Rực Đỏ", arch, DinoDiet::Carnivore,
                      TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
                      scale, hp, 600.0f, 800.0f, dmg, 99999.0f, walk, sprint, 0.0f,
                      {205, 42, 36, 255}, {135, 24, 22, 255}, {255, 85, 45, 255}, biomes);
        d.alpha = true; d.aggressive = true; d.swimmer = swim; d.trophyDrop = trophy;
        d.lmbDesc = "Không thể thuần hóa; rơi lượng XP khổng lồ, đồ phẩm chất cao & vật phẩm Boss";
    };
    mkAlpha(DinoSpeciesId::AlphaRaptor, "Alpha Raptor", DinoArchetype::Theropod, 1.45f, 3600.0f, 40.0f, 8.2f, 17.5f, ItemId::TrophyAlphaRaptorClaw, bJungle | bCarno | bMountain, false);
    mkAlpha(DinoSpeciesId::AlphaCarno, "Alpha Carnotaurus", DinoArchetype::Theropod, 1.95f, 7500.0f, 80.0f, 7.2f, 14.5f, ItemId::TrophyAlphaCarnoArm, bMountain | bCarno, false);
    mkAlpha(DinoSpeciesId::AlphaRex, "Alpha T-Rex", DinoArchetype::Theropod, 2.85f, 17500.0f, 170.0f, 7.0f, 14.5f, ItemId::TrophyAlphaRexTooth, bMountain | bCarno | bSnow, false);
    mkAlpha(DinoSpeciesId::AlphaMegalodon, "Alpha Megalodon", DinoArchetype::Swimmer, 2.75f, 10400.0f, 100.0f, 7.5f, 16.0f, ItemId::TrophyMegalodonTooth, bOcean, true);
    mkAlpha(DinoSpeciesId::AlphaMosasaurus, "Alpha Mosasaurus", DinoArchetype::Swimmer, 4.10f, 45000.0f, 220.0f, 8.5f, 18.0f, ItemId::TrophyTusoTentacle, bm(BiomeType::DeepOcean), true);
    mkAlpha(DinoSpeciesId::AlphaTusoteuthis, "Alpha Tusoteuthis", DinoArchetype::Squid, 3.90f, 38000.0f, 165.0f, 7.8f, 16.0f, ItemId::TrophyTusoTentacle, bm(BiomeType::DeepOcean), true);

    {
        auto& d = reg(DinoSpeciesId::BroodmotherLysrix, "Broodmother Lysrix", "Trùm Nhện Đầm Lầy", DinoArchetype::BossSpider, DinoDiet::Carnivore,
                      TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
                      4.20f, 324000.0f, 1000.0f, 5000.0f, 220.0f, 999999.0f, 5.2f, 9.5f, 0.0f,
                      {55, 88, 52, 255}, {32, 48, 30, 255}, {115, 255, 85, 255}, 0);
        d.boss = true; d.aggressive = true; d.trophyDrop = ItemId::TrophyBroodmother;
    }
    {
        auto& d = reg(DinoSpeciesId::Megapithecus, "Megapithecus", "Trùm Khỉ Tuyết Khổng Lồ", DinoArchetype::BossGorilla, DinoDiet::Carnivore,
                      TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
                      4.40f, 180000.0f, 1000.0f, 5000.0f, 350.0f, 999999.0f, 5.8f, 11.5f, 0.0f,
                      {225, 232, 240, 255}, {145, 158, 175, 255}, {95, 195, 255, 255}, 0);
        d.boss = true; d.aggressive = true; d.trophyDrop = ItemId::TrophyMegapithecus;
    }
    {
        auto& d = reg(DinoSpeciesId::Dragon, "Dragon", "Hỏa Long Cổ Đại", DinoArchetype::BossDragon, DinoDiet::Carnivore,
                      TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
                      4.80f, 432000.0f, 1000.0f, 5000.0f, 400.0f, 999999.0f, 7.2f, 15.5f, 0.0f,
                      {175, 42, 32, 255}, {88, 22, 18, 255}, {255, 145, 45, 255}, 0);
        d.boss = true; d.flyer = true; d.aggressive = true; d.trophyDrop = ItemId::TrophyDragon;
    }
    {
        auto& d = reg(DinoSpeciesId::TheOverseer, "The Overseer", "Thực Thể Tối Cao Tek Cave", DinoArchetype::BossOverseer, DinoDiet::Special,
                      TameMethod::Untameable, KibbleTier::None, ItemId::None, ItemId::None, 0,
                      4.50f, 380000.0f, 1000.0f, 5000.0f, 380.0f, 999999.0f, 6.5f, 12.5f, 0.0f,
                      {75, 115, 145, 255}, {36, 48, 65, 255}, {85, 245, 255, 255}, 0);
        d.boss = true; d.flyer = true; d.tek = true; d.aggressive = true; d.trophyDrop = ItemId::TrophyOverseer;
    }
}

float Database::getDinoWeightReduction(DinoSpeciesId species, ItemId item) const {
    if (species == DinoSpeciesId::Ankylosaurus && item == ItemId::MetalOre) return 0.15f;
    if (species == DinoSpeciesId::Doedicurus && item == ItemId::Stone) return 0.25f;
    if (species == DinoSpeciesId::Mammoth && item == ItemId::Wood) return 0.25f;
    if (species == DinoSpeciesId::Castoroides &&
        (item == ItemId::Wood || item == ItemId::Thatch || item == ItemId::Stone || item == ItemId::Fiber)) return 0.50f;
    if (species == DinoSpeciesId::Argentavis &&
        (item == ItemId::MetalOre || item == ItemId::MetalIngot || item == ItemId::Obsidian ||
         item == ItemId::Crystal || item == ItemId::Stone || item == ItemId::Polymer)) return 0.50f;
    return 1.0f;
}

std::vector<DinoSpeciesId> Database::getBiomesSpeciesList(BiomeType biome, bool caveZone) const {
    std::vector<DinoSpeciesId> result;
    uint32_t mask = caveZone ? bm(BiomeType::CaveInterior) : bm(biome);
    if (biome == BiomeType::HerbivoreIsland) {
        return {
            DinoSpeciesId::Ankylosaurus, DinoSpeciesId::Stegosaurus,
            DinoSpeciesId::Triceratops, DinoSpeciesId::Brontosaurus,
            DinoSpeciesId::Pteranodon, DinoSpeciesId::Parasaur,
            DinoSpeciesId::Carbonemys, DinoSpeciesId::Dodo
        };
    }
    for (size_t i = 0; i < m_dinos.size(); ++i) {
        const auto& d = m_dinos[i];
        if (d.boss) continue;
        if ((d.biomeMask & mask) != 0) {
            result.push_back(d.id);
        }
    }
    if (result.empty()) {
        result.push_back(DinoSpeciesId::Dodo);
        result.push_back(DinoSpeciesId::Parasaur);
    }
    return result;
}

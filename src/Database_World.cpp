#include "Database.hpp"

void Database::initWorldFeatures() {
    m_spawnRegions = {
        {0, "South Zone 1 (Dễ)", "Bờ Biển Phía Nam - Dodo, Parasaur, Trike", 0, 290.0f, 825.0f, 80.5f, 32.5f},
        {1, "South Zone 2 (Dễ)", "Footpaw - Đảo Nhỏ An Toàn Tân Thủ", 0, 460.0f, 835.0f, 81.5f, 45.0f},
        {2, "South Zone 3 (Dễ)", "Cragg's Island & Vịnh Phía Nam", 0, 680.0f, 845.0f, 82.5f, 65.5f},
        {3, "West Zone 1 (Trung Bình)", "Bờ Tây Nam - Gần Chân Đỏ Obelisk", 1, 185.0f, 705.0f, 68.0f, 22.0f},
        {4, "West Zone 2 (Trung Bình)", "Bờ Tây Trung Tâm - Giáp Đầm Lầy", 1, 175.0f, 540.0f, 52.0f, 20.5f},
        {5, "West Zone 3 (Trung Bình)", "Bờ Tây Bắc - Giáp Ranh Vùng Tuyết", 1, 180.0f, 390.0f, 38.0f, 21.0f},
        {6, "East Zone 1 (Trung Bình)", "Smuggler's Pass & Đầm Lầy Đông", 1, 820.0f, 650.0f, 63.0f, 78.0f},
        {7, "East Zone 2 (Trung Bình)", "Đồng Bằng Phía Đông", 1, 835.0f, 505.0f, 49.5f, 79.5f},
        {8, "East Zone 3 (Trung Bình)", "Cửa Ngõ Far's Peak & Đảo Ăn Cỏ", 1, 845.0f, 380.0f, 37.0f, 80.5f},
        {9, "North Zone 1 (Khó)", "Winter's Mouth - Cửa Biển Tuyết Bắc", 2, 345.0f, 215.0f, 21.0f, 34.0f},
        {10, "North Zone 2 (Khó)", "Bờ Bắc Giáp Frozen Tooth", 2, 540.0f, 185.0f, 18.0f, 52.0f},
        {11, "North Zone 3 (Khó)", "Thung Lũng Hồ Ẩn (Hidden Lake)", 2, 710.0f, 235.0f, 22.5f, 69.0f}
    };

    m_mountains = {
        {"The Volcano (Núi Lửa Trung Tâm)", 455, 435, 168, 92, true, false},
        {"Frozen Tooth (Răng Băng)", 585, 360, 146, 68, false, false},
        {"Far's Peak (Đỉnh Viễn Đông)", 760, 340, 142, 65, false, false},
        {"Whitesky Peak (Đỉnh Tuyết Obelisk Xanh)", 245, 255, 164, 86, false, true},
        {"Red Peak (Đỉnh Rừng Hồng Sam)", 515, 575, 134, 62, false, false}
    };

    m_obelisks = {
        {0, "Green Obelisk (Tháp Xanh Lá)", "Broodmother Lysrix", DinoSpeciesId::BroodmotherLysrix, 745, 62, 620, {75, 255, 115, 255}, 59.0f, 72.3f},
        {1, "Blue Obelisk (Tháp Xanh Dương)", "Megapithecus", DinoSpeciesId::Megapithecus, 248, 128, 258, {75, 175, 255, 255}, 25.5f, 25.6f},
        {2, "Red Obelisk (Tháp Đỏ)", "Dragon", DinoSpeciesId::Dragon, 215, 58, 795, {255, 85, 75, 255}, 79.8f, 17.4f}
    };

    m_caves = {
        {0, "Lower South Cave", "Artifact of the Hunter", ItemId::ArtifactHunter, 555, 54, 795, 560, 26, 825, 22.0f, false, false, false, false, false, false, 80.3f, 53.5f},
        {1, "Central Cave", "Artifact of the Clever", ItemId::ArtifactClever, 480, 62, 490, 490, 30, 515, 22.0f, false, false, false, false, false, false, 41.5f, 46.9f},
        {2, "Lava Cave (South East)", "Artifact of the Massive", ItemId::ArtifactMassive, 735, 52, 720, 760, 22, 745, 24.0f, true, false, false, false, false, false, 70.6f, 86.1f},
        {3, "North West Cave", "Artifact of the Skylord", ItemId::ArtifactSkylord, 210, 68, 225, 225, 32, 245, 20.0f, false, false, true, false, true, false, 19.3f, 19.0f},
        {4, "Upper South Cave", "Artifact of the Pack", ItemId::ArtifactPack, 665, 56, 685, 680, 28, 705, 22.0f, false, false, false, false, false, false, 68.2f, 56.1f},
        {5, "Swamp Cave", "Artifact of the Immune", ItemId::ArtifactImmune, 595, 52, 625, 615, 26, 650, 24.0f, false, true, false, false, false, false, 62.7f, 37.3f},
        {6, "Snow Cave", "Artifact of the Strong", ItemId::ArtifactStrong, 315, 76, 305, 335, 28, 330, 24.0f, false, false, true, false, false, false, 29.1f, 31.8f},
        {7, "Caverns of Lost Faith", "Artifact of the Brute", ItemId::ArtifactBrute, 115, 32, 540, 100, 18, 560, 22.0f, false, false, false, true, false, false, 53.7f, 10.4f},
        {8, "Caverns of Lost Hope", "Artifact of the Cunning", ItemId::ArtifactCunning, 910, 30, 480, 925, 16, 505, 22.0f, false, false, false, true, false, false, 45.9f, 88.9f},
        {9, "North East Cave (Carno Island)", "Artifact of the Devourer", ItemId::ArtifactDevourer, 865, 56, 170, 880, 24, 185, 22.0f, false, false, false, false, false, false, 14.7f, 85.4f},
        {10, "Tek Cave (Miệng Núi Lửa)", "Cổng The Overseer", ItemId::TrophyOverseer, 455, 145, 435, 455, 35, 435, 26.0f, true, false, false, false, false, true, 42.8f, 39.2f}
    };

    m_notes = {
        {0, "Helena Walker", "Nhật Ký Sinh Tồn #1", "Chào mừng đến The Island. Mọi sinh vật cổ đại đều có vai trò riêng trong hệ sinh thái này.", DinoSpeciesId::Dodo, 305, 52, 815, false},
        {1, "Sir Edmund Rockwell", "Công Thức Thuần Hóa", "Narcoberry kết hợp Thịt Thối tạo Narcotic giúp duy trì trạng thái mê của khủng long hoang dã.", DinoSpeciesId::Parasaur, 470, 52, 810, false},
        {2, "Mei-Yin Li", "Chiến Binh Bóng Tối", "Tấn công Boss Đầm Lầy cần đội hình Megatherium có Bug Killer buff và Yutyrannus cổ vũ.", DinoSpeciesId::Megatherium, 530, 58, 565, false},
        {3, "Gaius Marcellus Nerva", "Đế Chế La Mã Trên Đảo", "Kiểm soát đỉnh Núi Lửa nghĩa là kiểm soát nguồn Metal, Crystal và Obsidian vô tận.", DinoSpeciesId::Tyrannosaurus, 445, 130, 460, false},
        {4, "Helena Walker", "Bí Mật Tek Cave", "Ba chiếc Obelisk chỉ là cửa ải đầu tiên. Cổng Ascension thực sự nằm sâu trong lòng Núi Lửa.", DinoSpeciesId::TheOverseer, 255, 118, 270, false},
        {5, "Sir Edmund Rockwell", "Đột Biến & Di Truyền", "Nhân giống qua nhiều thế hệ với Imprinting 100% sẽ tạo nên chiến binh hoàn mỹ.", DinoSpeciesId::Giganotosaurus, 720, 54, 240, false}
    };

    m_bossTributes = {
        {DinoSpeciesId::BroodmotherLysrix, BossDifficulty::Gamma, 30, 10,
         {ItemId::ArtifactHunter, ItemId::ArtifactClever, ItemId::ArtifactMassive}, {}},
        {DinoSpeciesId::BroodmotherLysrix, BossDifficulty::Beta, 50, 28,
         {ItemId::ArtifactHunter, ItemId::ArtifactClever, ItemId::ArtifactMassive},
         {{ItemId::TrophyArgentTalon, 5}, {ItemId::TrophySarcoSkin, 5}, {ItemId::TrophyTitanoboaVenom, 5}}},
        {DinoSpeciesId::BroodmotherLysrix, BossDifficulty::Alpha, 70, 74,
         {ItemId::ArtifactHunter, ItemId::ArtifactClever, ItemId::ArtifactMassive},
         {{ItemId::TrophyArgentTalon, 10}, {ItemId::TrophySarcoSkin, 10}, {ItemId::TrophyTitanoboaVenom, 10}}},

        {DinoSpeciesId::Megapithecus, BossDifficulty::Gamma, 45, 20,
         {ItemId::ArtifactBrute, ItemId::ArtifactDevourer, ItemId::ArtifactPack}, {}},
        {DinoSpeciesId::Megapithecus, BossDifficulty::Beta, 65, 55,
         {ItemId::ArtifactBrute, ItemId::ArtifactDevourer, ItemId::ArtifactPack},
         {{ItemId::TrophyMegalodonTooth, 5}, {ItemId::TrophyTheriClaws, 5}, {ItemId::TrophyRexArm, 5}}},
        {DinoSpeciesId::Megapithecus, BossDifficulty::Alpha, 85, 110,
         {ItemId::ArtifactBrute, ItemId::ArtifactDevourer, ItemId::ArtifactPack},
         {{ItemId::TrophyMegalodonTooth, 10}, {ItemId::TrophyTheriClaws, 10}, {ItemId::TrophyRexArm, 10}}},

        {DinoSpeciesId::Dragon, BossDifficulty::Gamma, 55, 40,
         {ItemId::ArtifactCunning, ItemId::ArtifactImmune, ItemId::ArtifactSkylord, ItemId::ArtifactStrong}, {}},
        {DinoSpeciesId::Dragon, BossDifficulty::Beta, 75, 110,
         {ItemId::ArtifactCunning, ItemId::ArtifactImmune, ItemId::ArtifactSkylord, ItemId::ArtifactStrong},
         {{ItemId::TrophyRexArm, 5}, {ItemId::TrophySpinoSail, 5}, {ItemId::TrophyBasiloBlubber, 5}, {ItemId::TrophyTusoTentacle, 5}}},
        {DinoSpeciesId::Dragon, BossDifficulty::Alpha, 100, 220,
         {ItemId::ArtifactCunning, ItemId::ArtifactImmune, ItemId::ArtifactSkylord, ItemId::ArtifactStrong},
         {{ItemId::TrophyRexArm, 10}, {ItemId::TrophySpinoSail, 10}, {ItemId::TrophyBasiloBlubber, 10}, {ItemId::TrophyTusoTentacle, 10}, {ItemId::TrophyGigaHeart, 1}}},

        {DinoSpeciesId::TheOverseer, BossDifficulty::Gamma, 60, 50,
         {}, {{ItemId::TrophyBroodmother, 1}, {ItemId::TrophyMegapithecus, 1}, {ItemId::TrophyDragon, 1}}},
        {DinoSpeciesId::TheOverseer, BossDifficulty::Beta, 80, 120,
         {}, {{ItemId::TrophyBroodmother, 1}, {ItemId::TrophyMegapithecus, 1}, {ItemId::TrophyDragon, 1}, {ItemId::TrophyAlphaRexTooth, 1}}},
        {DinoSpeciesId::TheOverseer, BossDifficulty::Alpha, 100, 300,
         {}, {{ItemId::TrophyBroodmother, 1}, {ItemId::TrophyMegapithecus, 1}, {ItemId::TrophyDragon, 1},
              {ItemId::TrophyAlphaRaptorClaw, 1}, {ItemId::TrophyAlphaCarnoArm, 1}, {ItemId::TrophyAlphaRexTooth, 1}}}
    };
}

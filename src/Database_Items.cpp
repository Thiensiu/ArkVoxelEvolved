#include "Database.hpp"
#include <algorithm>

Database& Database::instance() {
    static Database inst;
    return inst;
}

void Database::init() {
    if (m_initialized) return;
    initItems();
    initRecipes();
    initDinos();
    initWorldFeatures();
    m_initialized = true;
}

const ItemInfo& Database::getItem(ItemId id) const {
    size_t idx = static_cast<size_t>(id);
    if (idx >= m_items.size()) return m_items[0];
    return m_items[idx];
}

const CraftingRecipe* Database::findRecipeByOutput(ItemId out) const {
    for (const auto& r : m_recipes) {
        if (r.output == out) return &r;
    }
    return nullptr;
}

void Database::initItems() {
    auto reg = [&](ItemId id, const std::string& name, const std::string& desc, ItemCategory cat,
                   float weight, int maxStack, Color col, int iconIdx = 0) -> ItemInfo& {
        auto& item = m_items[static_cast<size_t>(id)];
        item = ItemInfo{};
        item.id = id;
        item.name = name;
        item.desc = desc;
        item.category = cat;
        item.weight = weight;
        item.maxStack = maxStack;
        item.iconColor = col;
        item.iconIndex = iconIdx;
        return item;
    };

    reg(ItemId::None, "Trống", "", ItemCategory::Resource, 0.0f, 1, BLANK, 0);

    {
        auto& i = reg(ItemId::StonePick, "Cuốc Đá (Stone Pick)", "Thu hoạch Thatch, Flint và quặng cơ bản", ItemCategory::Tool, 2.0f, 1, {145, 145, 150, 255}, 1);
        i.damage = 16.0f; i.toolPower = 1.2f;
    }
    {
        auto& i = reg(ItemId::StoneHatchet, "Rìu Đá (Stone Hatchet)", "Thu hoạch Wood, Stone và Hide", ItemCategory::Tool, 2.0f, 1, {155, 150, 140, 255}, 2);
        i.damage = 20.0f; i.toolPower = 1.3f;
    }
    {
        auto& i = reg(ItemId::MetalPick, "Cuốc Sắt (Metal Pick)", "Thu hoạch Flint và Metal hiệu quả cao", ItemCategory::Tool, 3.0f, 1, {190, 200, 215, 255}, 3);
        i.damage = 32.0f; i.toolPower = 2.6f;
    }
    {
        auto& i = reg(ItemId::MetalHatchet, "Rìu Sắt (Metal Hatchet)", "Thu hoạch Wood, Stone và Prime Meat", ItemCategory::Tool, 3.0f, 1, {200, 208, 220, 255}, 4);
        i.damage = 40.0f; i.toolPower = 2.8f;
    }
    {
        auto& i = reg(ItemId::TorchItem, "Đuốc Cầm Tay (Torch)", "Chiếu sáng, sưởi ấm và đốt rụng Đỉa", ItemCategory::Tool, 1.0f, 1, {255, 175, 65, 255}, 5);
        i.damage = 15.0f; i.hypoInsulation = 45.0f;
    }
    {
        auto& i = reg(ItemId::Spear, "Giáo Gỗ (Spear)", "Vũ khí cận chiến hoặc phóng ném", ItemCategory::Weapon, 3.0f, 10, {165, 120, 75, 255}, 6);
        i.damage = 30.0f;
    }
    {
        auto& i = reg(ItemId::Pike, "Thương Sắt (Pike)", "Tầm đánh xa và sát thương ổn định", ItemCategory::Weapon, 5.0f, 1, {195, 205, 215, 255}, 7);
        i.damage = 55.0f;
    }
    {
        auto& i = reg(ItemId::MetalSword, "Kiếm Sắt (Sword)", "Tấn công nhanh sát thương cận chiến cao", ItemCategory::Weapon, 4.0f, 1, {220, 230, 240, 255}, 8);
        i.damage = 90.0f;
    }
    {
        auto& i = reg(ItemId::WoodenClub, "Chày Gỗ (Wooden Club)", "Đánh ngất nhanh sinh vật nhỏ bằng Torpor", ItemCategory::Weapon, 2.0f, 1, {140, 96, 54, 255}, 9);
        i.damage = 6.0f; i.torporDamage = 26.0f;
    }
    {
        auto& i = reg(ItemId::Slingshot, "Ná Cao Su (Slingshot)", "Bắn Đá gây choáng tầm xa", ItemCategory::Weapon, 1.5f, 1, {135, 92, 52, 255}, 10);
        i.damage = 14.0f; i.torporDamage = 24.0f;
    }
    {
        auto& i = reg(ItemId::Bow, "Cung Tên (Bow)", "Bắn Stone Arrow hoặc Tranq Arrow", ItemCategory::Weapon, 2.5f, 1, {175, 130, 82, 255}, 11);
        i.damage = 55.0f;
    }
    {
        auto& i = reg(ItemId::Crossbow, "Nỏ (Crossbow)", "Bắn dưới nước và dùng với Grappling Hook", ItemCategory::Weapon, 4.0f, 1, {150, 125, 95, 255}, 12);
        i.damage = 95.0f;
    }
    {
        auto& i = reg(ItemId::CompoundBow, "Cung Phức Hợp (Compound Bow)", "Bắn Metal Arrow xuyên giáp cực mạnh", ItemCategory::Weapon, 5.0f, 1, {80, 88, 96, 255}, 13);
        i.damage = 175.0f;
    }
    {
        auto& i = reg(ItemId::LongneckRifle, "Súng Trường Longneck", "Bắn đạn thường, Tranq Dart và Shocking Dart", ItemCategory::Weapon, 7.0f, 1, {120, 98, 72, 255}, 14);
        i.damage = 280.0f;
    }
    {
        auto& i = reg(ItemId::FabricatedPistol, "Súng Lục Công Nghiệp", "Bắn nhanh cơ động tầm gần", ItemCategory::Weapon, 4.0f, 1, {65, 70, 78, 255}, 15);
        i.damage = 50.0f;
    }
    {
        auto& i = reg(ItemId::AssaultRifle, "Súng Trường Tấn Công", "Xả đạn tốc độ cao", ItemCategory::Weapon, 8.0f, 1, {55, 60, 68, 255}, 16);
        i.damage = 42.0f;
    }
    {
        auto& i = reg(ItemId::PumpShotgun, "Súng Hoa Cải Pump-Action", "Hỏa lực tầm gần cực khủng đánh Boss", ItemCategory::Weapon, 9.0f, 1, {95, 95, 102, 255}, 17);
        i.damage = 320.0f;
    }
    {
        auto& i = reg(ItemId::TekRifle, "Súng Năng Lượng Tek (Tek Rifle)", "Bắn tia plasma tiêu thụ Element, không giật", ItemCategory::Weapon, 6.0f, 1, {64, 215, 255, 255}, 18);
        i.damage = 190.0f;
    }
    {
        auto& i = reg(ItemId::Bola, "Dây Trói Bola", "Quăng trói chặt chân thú nhỏ/vừa trong 30 giây", ItemCategory::Weapon, 0.5f, 10, {185, 155, 105, 255}, 19);
        i.damage = 2.0f;
    }
    {
        auto& i = reg(ItemId::Spyglass, "Ống Nhòm (Spyglass)", "Soi Tên, Giới tính, Cấp độ, HP và Torpor từ xa", ItemCategory::Tool, 1.0f, 1, {185, 155, 85, 255}, 20);
    }
    {
        auto& i = reg(ItemId::GrapplingHook, "Móc Neo (Grappling Hook)", "Bắn từ Nỏ để leo vách núi hoặc thả dây hang sâu", ItemCategory::Ammo, 0.5f, 20, {155, 165, 175, 255}, 21);
    }
    {
        auto& i = reg(ItemId::Parachute, "Dù Lượn (Parachute)", "Bung dù giảm tốc rơi an toàn từ trên cao", ItemCategory::Tool, 1.5f, 5, {230, 225, 210, 255}, 22);
    }
    {
        auto& i = reg(ItemId::Scissors, "Kéo Cắt (Scissors)", "Cắt tóc thu Human Hair và xén lông cừu Ovis lấy Wool", ItemCategory::Tool, 0.5f, 1, {185, 192, 200, 255}, 23);
    }
    {
        auto& i = reg(ItemId::FishingRod, "Cần Câu Cá (Fishing Rod)", "Câu cá bằng Sap/Honey để nhận Blueprint hiếm", ItemCategory::Tool, 2.0f, 1, {160, 120, 75, 255}, 24);
    }
    {
        auto& i = reg(ItemId::FishBasket, "Ống Đơm Cá (Fish Basket)", "Bắt sống cá hoặc sinh vật nước nhỏ", ItemCategory::Tool, 1.5f, 5, {175, 145, 90, 255}, 25);
    }
    {
        auto& i = reg(ItemId::Lasso, "Dây Thòng Lọng (Lasso)", "Dùng trên lưng Equus kéo thú ngất đi", ItemCategory::Tool, 1.0f, 1, {195, 165, 110, 255}, 26);
    }

    reg(ItemId::StoneArrow, "Tên Đá (Stone Arrow)", "Đạn cho Cung và Nỏ", ItemCategory::Ammo, 0.1f, 100, {160, 140, 110, 255}, 27).damage = 1.0f;
    {
        auto& i = reg(ItemId::TranqArrow, "Tên Gây Mê (Tranq Arrow)", "Tăng mạnh Torpor khi bắn bằng Cung/Nỏ", ItemCategory::Ammo, 0.1f, 100, {90, 215, 95, 255}, 28);
        i.damage = 0.45f; i.torporDamage = 90.0f;
    }
    reg(ItemId::MetalArrow, "Tên Kim Loại (Metal Arrow)", "Đạn xuyên giáp cho Compound Bow", ItemCategory::Ammo, 0.2f, 100, {190, 205, 220, 255}, 29).damage = 1.5f;
    reg(ItemId::SimpleBullet, "Đạn Súng Lục", "Đạn cho Fabricated Pistol", ItemCategory::Ammo, 0.05f, 100, {210, 185, 95, 255}, 30);
    reg(ItemId::SimpleRifleAmmo, "Đạn Súng Trường", "Đạn cho Longneck và Assault Rifle", ItemCategory::Ammo, 0.1f, 100, {215, 175, 70, 255}, 31);
    reg(ItemId::ShotgunShell, "Đạn Hoa Cải", "Đạn cho Pump Shotgun", ItemCategory::Ammo, 0.15f, 64, {210, 70, 60, 255}, 32);
    {
        auto& i = reg(ItemId::TranqDart, "Phi Tiêu Gây Mê (Tranq Dart)", "Tăng Torpor cao cho Longneck Rifle", ItemCategory::Ammo, 0.1f, 100, {75, 225, 120, 255}, 33);
        i.damage = 26.0f; i.torporDamage = 221.0f;
    }
    {
        auto& i = reg(ItemId::ShockingTranqDart, "Phi Tiêu Sốc Điện (Shocking Dart)", "Gây mê cực mạnh từ Bio Toxin", ItemCategory::Ammo, 0.1f, 100, {70, 215, 255, 255}, 34);
        i.damage = 26.0f; i.torporDamage = 442.0f;
    }
    reg(ItemId::Element, "Element", "Nhiên liệu Tek từ Boss, dùng bay Jetpack & bắn Tek Rifle", ItemCategory::Resource, 0.1f, 100, {115, 225, 255, 255}, 35);
    reg(ItemId::ElementDust, "Bụi Element (Element Dust)", "Thu từ Tek Dino, chế tạo thành Element", ItemCategory::Resource, 0.05f, 1000, {135, 235, 255, 255}, 36);

    reg(ItemId::Thatch, "Rơm (Thatch)", "Vật liệu thô từ cây và cỏ", ItemCategory::Resource, 0.02f, 200, {195, 175, 105, 255}, 37);
    reg(ItemId::Wood, "Gỗ (Wood)", "Chặt từ thân cây trên đảo", ItemCategory::Resource, 0.5f, 100, {135, 92, 52, 255}, 38);
    reg(ItemId::Stone, "Đá (Stone)", "Khai thác từ tảng đá và vách núi", ItemCategory::Resource, 0.5f, 100, {140, 142, 146, 255}, 39);
    reg(ItemId::Flint, "Đá Lửa (Flint)", "Khai thác đá bằng Cuốc, dùng chế tạo tên và Sparkpowder", ItemCategory::Resource, 0.05f, 100, {105, 108, 118, 255}, 40);
    reg(ItemId::Fiber, "Sợi Thực Vật (Fiber)", "Thu hoạch từ bụi cây và hoa", ItemCategory::Resource, 0.01f, 300, {155, 185, 105, 255}, 41);
    reg(ItemId::Hide, "Da Thú (Hide)", "Thu hoạch từ xác sinh vật", ItemCategory::Resource, 0.02f, 200, {165, 112, 72, 255}, 42);
    reg(ItemId::Pelt, "Lông Thú (Pelt)", "Lông dày từ thú vùng tuyết giữ ấm", ItemCategory::Resource, 0.05f, 200, {205, 195, 180, 255}, 43);
    reg(ItemId::HumanHair, "Tóc Người (Human Hair)", "Cắt từ tóc/râu bằng Kéo, thay thế Pelt", ItemCategory::Resource, 0.05f, 200, {72, 54, 42, 255}, 44);
    reg(ItemId::Chitin, "Vỏ Giáp Xác (Chitin)", "Thu từ côn trùng, nhện, bọ cạp, rết", ItemCategory::Resource, 0.02f, 200, {125, 85, 65, 255}, 45);
    reg(ItemId::Keratin, "Sừng (Keratin)", "Thu từ Trike, Stego, Carbonemys", ItemCategory::Resource, 0.02f, 200, {180, 165, 140, 255}, 46);
    reg(ItemId::MetalOre, "Quặng Kim Loại (Metal)", "Đào từ mỏ quặng vàng đồng trên núi", ItemCategory::Resource, 1.0f, 300, {178, 145, 92, 255}, 47);
    reg(ItemId::MetalIngot, "Thỏi Kim Loại (Metal Ingot)", "Luyện từ 2 Metal Ore trong Lò luyện kim", ItemCategory::Resource, 1.0f, 300, {205, 212, 222, 255}, 48);
    reg(ItemId::ScrapMetal, "Phế Liệu Kim Loại (Scrap Metal)", "Thu từ Tek Dino", ItemCategory::Resource, 0.5f, 200, {155, 165, 175, 255}, 49);
    reg(ItemId::Crystal, "Pha Lê (Crystal)", "Đào trên đỉnh núi và trong hang động", ItemCategory::Resource, 1.0f, 100, {210, 240, 255, 255}, 50);
    reg(ItemId::Obsidian, "Hắc Diện Thạch (Obsidian)", "Đá núi lửa màu đen bóng chế tạo Polymer", ItemCategory::Resource, 1.0f, 100, {48, 42, 58, 255}, 51);
    reg(ItemId::Oil, "Dầu Thô (Oil)", "Đào đáy biển, vùng tuyết, Basilosaurus hoặc Bọ hung", ItemCategory::Resource, 0.1f, 100, {35, 38, 42, 255}, 52);
    reg(ItemId::SilicaPearls, "Ngọc Trai Silica", "Nhặt đáy biển, Đập hải ly và hang ngầm", ItemCategory::Resource, 0.02f, 100, {235, 240, 250, 255}, 53);
    reg(ItemId::BlackPearls, "Ngọc Trai Đen (Black Pearls)", "Rơi từ Eurypterid, Tusoteuthis và Alpha Mosasaur", ItemCategory::Resource, 0.1f, 200, {45, 30, 62, 255}, 54);
    reg(ItemId::Sparkpowder, "Bột Đánh Lửa (Sparkpowder)", "Nghiền Flint + Stone tại Cối giã", ItemCategory::Resource, 0.04f, 100, {230, 195, 120, 255}, 55);
    reg(ItemId::Gunpowder, "Thuốc Súng (Gunpowder)", "Nghiền Sparkpowder + Charcoal tại Cối giã", ItemCategory::Resource, 0.1f, 100, {85, 85, 92, 255}, 56);
    reg(ItemId::CementingPaste, "Xi Măng Kết Dính (Cementing Paste)", "Chế từ Chitin/Keratin + Stone, hoặc từ Đập Hải Ly / Cóc", ItemCategory::Resource, 0.01f, 100, {165, 165, 145, 255}, 57);
    reg(ItemId::Polymer, "Polymer Công Nghiệp", "Chế từ Obsidian + Cementing Paste tại Fabricator", ItemCategory::Resource, 0.25f, 100, {85, 95, 105, 255}, 58);
    {
        auto& i = reg(ItemId::OrganicPolymer, "Polymer Hữu Cơ", "Từ Kairuku / Hesperornis, có hạn sử dụng 30 phút", ItemCategory::Resource, 0.25f, 20, {220, 225, 235, 255}, 59);
        i.spoilSeconds = 1800.0f; i.spoilInto = ItemId::None;
    }
    reg(ItemId::Electronics, "Linh Kiện Điện Tử (Electronics)", "Chế từ Silica Pearls + Metal Ingot", ItemCategory::Resource, 0.1f, 100, {80, 185, 120, 255}, 60);
    reg(ItemId::Charcoal, "Than Củi (Charcoal)", "Thu từ đốt gỗ trong Lửa trại hoặc Lò luyện kim", ItemCategory::Resource, 0.02f, 100, {38, 38, 42, 255}, 61);
    reg(ItemId::Gasoline, "Xăng (Gasoline)", "Luyện Oil + Hide trong Lò luyện kim, chạy Máy phát điện", ItemCategory::Resource, 0.1f, 100, {220, 125, 50, 255}, 62);
    reg(ItemId::Sap, "Nhựa Cây (Sap)", "Thu trên cây Hồng Sam, dùng câu cá và làm Sweet Veggie Cake", ItemCategory::Resource, 0.1f, 30, {225, 165, 55, 255}, 63);
    {
        auto& i = reg(ItemId::Honey, "Mật Ong Khổng Lồ (Giant Bee Honey)", "Dùng thuần hóa hoặc làm mồi câu cá hiếm", ItemCategory::Consumable, 0.1f, 20, {245, 190, 45, 255}, 64);
        i.spoilSeconds = 1200.0f; i.foodRestore = 20.0f;
    }
    {
        auto& i = reg(ItemId::RareFlower, "Hoa Hiếm (Rare Flower)", "Từ đầm lầy hoặc Đập Hải Ly; ăn vào gây thú hoang nổi điên", ItemCategory::Resource, 0.05f, 100, {120, 185, 255, 255}, 65);
        i.foodRestore = 5.0f;
    }
    reg(ItemId::RareMushroom, "Nấm Hiếm (Rare Mushroom)", "Từ cây đước đầm lầy và mỏ pha lê", ItemCategory::Resource, 0.05f, 100, {165, 125, 210, 255}, 66);
    {
        auto& i = reg(ItemId::BioToxin, "Độc Tố Sinh Học (Bio Toxin)", "Từ Sứa Cnidaria, giữ Torpor mạnh gấp đôi Narcotic", ItemCategory::Consumable, 0.05f, 100, {85, 240, 245, 255}, 67);
        i.spoilSeconds = 1800.0f; i.torporDelta = 80.0f;
    }
    reg(ItemId::Sulfur, "Lưu Huỳnh (Sulfur)", "Thu quanh miệng Núi Lửa", ItemCategory::Resource, 0.2f, 100, {235, 220, 75, 255}, 68);

    reg(ItemId::FecesSmall, "Phân Nhỏ", "Ủ phân bón", ItemCategory::Resource, 0.5f, 10, {115, 82, 48, 255}, 69).spoilSeconds = 1200.0f;
    reg(ItemId::FecesMed, "Phân Vừa", "Ủ phân bón", ItemCategory::Resource, 1.5f, 10, {105, 74, 42, 255}, 69).spoilSeconds = 1200.0f;
    reg(ItemId::FecesLarge, "Phân Lớn", "Ủ phân bón", ItemCategory::Resource, 4.0f, 10, {96, 68, 38, 255}, 69).spoilSeconds = 1200.0f;
    reg(ItemId::FecesMassive, "Phân Khổng Lồ", "Ủ phân bón lượng lớn", ItemCategory::Resource, 8.0f, 10, {88, 60, 32, 255}, 69).spoilSeconds = 1200.0f;
    reg(ItemId::FecesHuman, "Phân Người", "Ấn phím + để đi vệ sinh", ItemCategory::Resource, 0.4f, 10, {118, 86, 52, 255}, 69).spoilSeconds = 900.0f;
    reg(ItemId::Fertilizer, "Phân Bón (Fertilizer)", "Cung cấp 54,000 điểm dinh dưỡng cho Ô trồng cây", ItemCategory::Resource, 0.1f, 20, {92, 130, 62, 255}, 70);

    auto regBerry = [&](ItemId id, const std::string& name, Color col, float torp, float food, float water) {
        auto& i = reg(id, name, "Quả mọng thu hoạch từ bụi cây trên đảo", ItemCategory::Consumable, 0.1f, 100, col, 71);
        i.spoilSeconds = 600.0f;
        i.foodRestore = food;
        i.waterRestore = water;
        i.torporDelta = torp;
    };
    regBerry(ItemId::Amarberry, "Amarberry (Quả Vàng)", {245, 215, 55, 255}, 0.0f, 1.5f, 1.0f);
    regBerry(ItemId::Azulberry, "Azulberry (Quả Xanh Dương)", {65, 135, 245, 255}, 0.0f, 1.5f, 1.0f);
    regBerry(ItemId::Mejoberry, "Mejoberry (Quả Tím)", {185, 75, 235, 255}, 0.0f, 2.0f, 1.2f);
    regBerry(ItemId::Tintoberry, "Tintoberry (Quả Đỏ)", {235, 60, 65, 255}, 0.0f, 1.5f, 1.0f);
    regBerry(ItemId::Narcoberry, "Narcoberry (Quả Đen Ngủ)", {55, 45, 72, 255}, 7.5f, 4.0f, 0.0f);
    {
        auto& i = reg(ItemId::Stimberry, "Stimberry (Quả Trắng Tỉnh)", {245, 245, 230, 255}, -10.0f, 1.5f, -5.0f);
        i.spoilSeconds = 600.0f;
    }

    auto regCrop = [&](ItemId id, const std::string& name, Color col) {
        auto& i = reg(id, name, "Rau củ trồng trong Ô trồng cây vừa/lớn", ItemCategory::Consumable, 0.1f, 100, col, 72);
        i.spoilSeconds = 900.0f;
        i.foodRestore = 10.0f;
        i.waterRestore = 5.0f;
    };
    regCrop(ItemId::Rockarrot, "Cà Rốt Đá (Rockarrot)", {245, 135, 45, 255});
    regCrop(ItemId::Longrass, "Ngô (Longrass)", {235, 210, 75, 255});
    regCrop(ItemId::Savoroot, "Khoai Tây (Savoroot)", {185, 150, 98, 255});
    regCrop(ItemId::Citronal, "Chanh Vàng (Citronal)", {240, 235, 60, 255});

    reg(ItemId::SeedBerry, "Hạt Quả Mọng", "Trồng trong Ô trồng cây", ItemCategory::Resource, 0.01f, 100, {145, 115, 75, 255}, 73);
    reg(ItemId::SeedRockarrot, "Hạt Rockarrot", "Trồng Cà Rốt Đá", ItemCategory::Resource, 0.01f, 100, {210, 130, 65, 255}, 73);
    reg(ItemId::SeedLongrass, "Hạt Longrass", "Trồng Ngô", ItemCategory::Resource, 0.01f, 100, {210, 190, 80, 255}, 73);
    reg(ItemId::SeedSavoroot, "Hạt Savoroot", "Trồng Khoai Tây", ItemCategory::Resource, 0.01f, 100, {165, 140, 95, 255}, 73);
    reg(ItemId::SeedCitronal, "Hạt Citronal", "Trồng Chanh Vàng", ItemCategory::Resource, 0.01f, 100, {215, 215, 75, 255}, 73);
    reg(ItemId::SeedPlantX, "Hạt Cây Bắn Độc (Plant Species X)", "Trồng trong Ô Lớn để tự bắn gai độc bảo vệ căn cứ", ItemCategory::Resource, 0.05f, 20, {205, 55, 110, 255}, 74);

    {
        auto& i = reg(ItemId::RawMeat, "Thịt Sống (Raw Meat)", "Hết hạn sau 10 phút thành Thịt Thối", ItemCategory::Consumable, 0.1f, 40, {205, 75, 75, 255}, 75);
        i.spoilSeconds = 600.0f; i.spoilInto = ItemId::SpoiledMeat; i.foodRestore = 10.0f; i.hpRestore = -5.0f;
    }
    {
        auto& i = reg(ItemId::CookedMeat, "Thịt Nướng (Cooked Meat)", "Nướng tại Lửa trại", ItemCategory::Consumable, 0.1f, 50, {155, 88, 52, 255}, 76);
        i.spoilSeconds = 1200.0f; i.spoilInto = ItemId::SpoiledMeat; i.foodRestore = 20.0f; i.hpRestore = 8.0f;
    }
    {
        auto& i = reg(ItemId::CookedMeatJerky, "Thịt Khô (Cooked Meat Jerky)", "Chế trong Preserving Bin, bảo quản cực lâu", ItemCategory::Consumable, 0.1f, 50, {125, 62, 42, 255}, 77);
        i.spoilSeconds = 7200.0f; i.foodRestore = 20.0f;
    }
    {
        auto& i = reg(ItemId::RawPrimeMeat, "Thịt Đùi Tươi (Raw Prime Meat)", "Thuần hóa thú ăn thịt siêu nhanh; ôi thiu sau 2 phút!", ItemCategory::Consumable, 0.1f, 20, {225, 52, 65, 255}, 78);
        i.spoilSeconds = 120.0f; i.spoilInto = ItemId::SpoiledMeat; i.foodRestore = 20.0f;
    }
    {
        auto& i = reg(ItemId::CookedPrimeMeat, "Thịt Đùi Nướng", "Nướng từ Raw Prime Meat", ItemCategory::Consumable, 0.1f, 30, {165, 78, 45, 255}, 79);
        i.spoilSeconds = 900.0f; i.spoilInto = ItemId::SpoiledMeat; i.foodRestore = 35.0f; i.hpRestore = 15.0f;
    }
    {
        auto& i = reg(ItemId::PrimeMeatJerky, "Thịt Đùi Khô (Prime Meat Jerky)", "Dùng nấu Kibble cao cấp", ItemCategory::Consumable, 0.1f, 30, {135, 52, 35, 255}, 80);
        i.spoilSeconds = 7200.0f; i.foodRestore = 35.0f;
    }
    {
        auto& i = reg(ItemId::RawMutton, "Thịt Cừu Tươi (Raw Mutton)", "Thu từ Ovis, cực phẩm thuần hóa (hết hạn sau 3 phút!)", ItemCategory::Consumable, 0.1f, 20, {235, 95, 110, 255}, 81);
        i.spoilSeconds = 180.0f; i.spoilInto = ItemId::SpoiledMeat; i.foodRestore = 25.0f;
    }
    {
        auto& i = reg(ItemId::CookedLambChop, "Sườn Cừu Nướng", "Nướng từ Raw Mutton", ItemCategory::Consumable, 0.1f, 30, {180, 96, 58, 255}, 82);
        i.spoilSeconds = 1200.0f; i.spoilInto = ItemId::SpoiledMeat; i.foodRestore = 50.0f; i.hpRestore = 20.0f;
    }
    {
        auto& i = reg(ItemId::RawFishMeat, "Thịt Cá Sống", "Thu từ cá dưới sông/biển", ItemCategory::Consumable, 0.1f, 40, {165, 185, 205, 255}, 83);
        i.spoilSeconds = 600.0f; i.spoilInto = ItemId::SpoiledMeat; i.foodRestore = 8.0f;
    }
    {
        auto& i = reg(ItemId::CookedFishMeat, "Cá Nướng", "Nướng từ Raw Fish Meat", ItemCategory::Consumable, 0.1f, 50, {205, 155, 95, 255}, 84);
        i.spoilSeconds = 1200.0f; i.spoilInto = ItemId::SpoiledMeat; i.foodRestore = 16.0f;
    }
    {
        auto& i = reg(ItemId::RawPrimeFish, "Thịt Cá Thượng Hạng", "Thu từ Sabertooth Salmon / Leeds", ItemCategory::Consumable, 0.1f, 20, {235, 145, 130, 255}, 85);
        i.spoilSeconds = 180.0f; i.spoilInto = ItemId::SpoiledMeat; i.foodRestore = 15.0f;
    }
    {
        auto& i = reg(ItemId::SpoiledMeat, "Thịt Thối (Spoiled Meat)", "Nguyên liệu cốt lõi chế tạo Narcotic", ItemCategory::Consumable, 0.1f, 100, {95, 118, 52, 255}, 86);
        i.spoilSeconds = 3600.0f; i.foodRestore = 3.5f; i.hpRestore = -15.0f;
    }

    {
        auto& i = reg(ItemId::Narcotic, "Thuốc Mê (Narcotic)", "Chế từ Narcoberry + Spoiled Meat, giữ Torpor khi thuần hóa", ItemCategory::Consumable, 0.1f, 100, {68, 48, 88, 255}, 87);
        i.torporDelta = 40.0f;
    }
    {
        auto& i = reg(ItemId::Stimulant, "Thuốc Kích Thích (Stimulant)", "Giảm nhanh Torpor nhưng làm khát nước mạnh", ItemCategory::Consumable, 0.1f, 100, {240, 240, 220, 255}, 88);
        i.torporDelta = -40.0f; i.waterRestore = -15.0f;
    }
    {
        auto& i = reg(ItemId::MedicalBrew, "Thuốc Hồi Máu (Medical Brew)", "Hồi +40 HP nhanh chóng", ItemCategory::Consumable, 0.1f, 20, {225, 55, 65, 255}, 89);
        i.hpRestore = 40.0f;
    }
    {
        auto& i = reg(ItemId::EnergyBrew, "Thuốc Thể Lực (Energy Brew)", "Hồi +40 Stamina nhanh chóng", ItemCategory::Consumable, 0.1f, 20, {65, 205, 235, 255}, 90);
        i.stamRestore = 40.0f;
    }
    {
        auto& i = reg(ItemId::LesserAntidote, "Thuốc Giải Độc (Lesser Antidote)", "Chữa khỏi Sốt Đầm Lầy (Swamp Fever)", ItemCategory::Consumable, 0.1f, 10, {115, 235, 130, 255}, 91);
        i.spoilSeconds = 3600.0f;
    }
    reg(ItemId::MindwipeTonic, "Thuốc Tẩy Điểm (Mindwipe Tonic)", "Đặt lại toàn bộ điểm Chỉ số và Engrams về Lv.1", ItemCategory::Consumable, 0.5f, 10, {145, 70, 230, 255}, 92);
    {
        auto& i = reg(ItemId::SweetVeggieCake, "Bánh Rau Ngọt (Sweet Veggie Cake)", "Thuần hóa Ovis & hồi 10% máu tức thì cho thú ăn cỏ", ItemCategory::Consumable, 0.2f, 20, {245, 210, 145, 255}, 93);
        i.spoilSeconds = 3600.0f; i.foodRestore = 50.0f; i.hpRestore = 100.0f;
    }

    reg(ItemId::Waterskin, "Bình Da Nước (Waterskin)", "Đựng nước cơ bản, tự rỉ nước dần theo thời gian", ItemCategory::Tool, 0.5f, 1, {155, 110, 68, 255}, 94).waterRestore = 100.0f;
    reg(ItemId::WaterJar, "Bình Thủy Tinh (Water Jar)", "Đựng 200 nước, không rỉ nước", ItemCategory::Tool, 1.5f, 1, {135, 210, 235, 255}, 95).waterRestore = 200.0f;
    reg(ItemId::Canteen, "Bi Đông Kim Loại (Canteen)", "Đựng 300 nước cao cấp", ItemCategory::Tool, 1.5f, 1, {175, 190, 205, 255}, 96).waterRestore = 300.0f;

    auto regKibble = [&](ItemId id, const std::string& name, KibbleTier tier, Color col) {
        auto& i = reg(id, name, "Thức ăn thuần hóa cực phẩm tăng Taming Effectiveness tối đa", ItemCategory::Kibble, 0.1f, 100, col, 97);
        i.kibbleTier = tier;
        i.spoilSeconds = 7200.0f;
        i.foodRestore = 60.0f;
    };
    regKibble(ItemId::KibbleBasic, "Basic Kibble (Trắng)", KibbleTier::Basic, {225, 225, 225, 255});
    regKibble(ItemId::KibbleSimple, "Simple Kibble (Lục)", KibbleTier::Simple, {95, 210, 105, 255});
    regKibble(ItemId::KibbleRegular, "Regular Kibble (Lam)", KibbleTier::Regular, {85, 165, 245, 255});
    regKibble(ItemId::KibbleSuperior, "Superior Kibble (Tím)", KibbleTier::Superior, {185, 95, 245, 255});
    regKibble(ItemId::KibbleExceptional, "Exceptional Kibble (Vàng)", KibbleTier::Exceptional, {245, 205, 65, 255});
    regKibble(ItemId::KibbleExtraordinary, "Extraordinary Kibble (Lục Lam)", KibbleTier::Extraordinary, {70, 240, 235, 255});

    auto regArmorSet = [&](ItemId h, ItemId c, ItemId g, ItemId l, ItemId b, const std::string& prefix,
                           ArmorMaterial mat, float armorPerPiece, float hypo, float hyper, Color col) {
        auto mk = [&](ItemId id, const std::string& part, ArmorSlot slot, float w) {
            auto& a = reg(id, prefix + " " + part, "Trang bị giáp " + prefix, ItemCategory::Armor, w, 1, col, 100 + static_cast<int>(slot));
            a.armorSlot = slot;
            a.armorMaterial = mat;
            a.armorValue = armorPerPiece;
            a.hypoInsulation = hypo;
            a.hyperInsulation = hyper;
        };
        if (h != ItemId::None) mk(h, "Mũ", ArmorSlot::Head, 1.5f);
        if (c != ItemId::None) mk(c, "Áo", ArmorSlot::Chest, 2.5f);
        if (g != ItemId::None) mk(g, "Găng", ArmorSlot::Hands, 1.0f);
        if (l != ItemId::None) mk(l, "Quần", ArmorSlot::Legs, 2.0f);
        if (b != ItemId::None) mk(b, "Giày", ArmorSlot::Feet, 1.2f);
    };

    regArmorSet(ItemId::ClothHat, ItemId::ClothShirt, ItemId::ClothGloves, ItemId::ClothPants, ItemId::ClothBoots,
                "Giáp Vải (Cloth)", ArmorMaterial::Cloth, 10.0f, 8.0f, 22.0f, {205, 195, 165, 255});
    regArmorSet(ItemId::HideHat, ItemId::HideShirt, ItemId::HideGloves, ItemId::HidePants, ItemId::HideBoots,
                "Giáp Da (Hide)", ArmorMaterial::Hide, 20.0f, 22.0f, 5.0f, {155, 105, 65, 255});
    regArmorSet(ItemId::FurCap, ItemId::FurChest, ItemId::FurGauntlets, ItemId::FurLeggings, ItemId::FurBoots,
                "Giáp Lông (Fur)", ArmorMaterial::Fur, 40.0f, 65.0f, -15.0f, {215, 208, 195, 255});
    regArmorSet(ItemId::GhillieMask, ItemId::GhillieChest, ItemId::GhillieGauntlets, ItemId::GhillieLeggings, ItemId::GhillieBoots,
                "Giáp Ngụy Trang (Ghillie)", ArmorMaterial::Ghillie, 32.0f, 8.0f, 35.0f, {85, 130, 68, 255});
    regArmorSet(ItemId::ChitinHelmet, ItemId::ChitinChest, ItemId::ChitinGauntlets, ItemId::ChitinLeggings, ItemId::ChitinBoots,
                "Giáp Chitin", ArmorMaterial::Chitin, 50.0f, 15.0f, -5.0f, {135, 90, 72, 255});
    regArmorSet(ItemId::FlakHelmet, ItemId::FlakChest, ItemId::FlakGauntlets, ItemId::FlakLeggings, ItemId::FlakBoots,
                "Giáp Sắt (Flak)", ArmorMaterial::Flak, 100.0f, 18.0f, -6.0f, {185, 195, 208, 255});
    regArmorSet(ItemId::RiotHelmet, ItemId::RiotChest, ItemId::RiotGauntlets, ItemId::RiotLeggings, ItemId::RiotBoots,
                "Giáp Chống Bạo Động (Riot)", ArmorMaterial::Riot, 115.0f, 15.0f, -4.0f, {55, 65, 82, 255});
    regArmorSet(ItemId::ScubaMask, ItemId::ScubaTank, ItemId::None, ItemId::ScubaLeggings, ItemId::ScubaFlippers,
                "Đồ Lặn (SCUBA)", ArmorMaterial::SCUBA, 15.0f, 40.0f, 10.0f, {45, 145, 205, 255});
    regArmorSet(ItemId::HazardHat, ItemId::HazardSuit, ItemId::HazardGloves, ItemId::HazardPants, ItemId::HazardBoots,
                "Đồ Chống Độc (Hazard)", ArmorMaterial::Hazard, 65.0f, 35.0f, 45.0f, {195, 170, 55, 255});
    {
        auto& i = reg(ItemId::GasMask, "Mặt Nạ Phòng Độc (Gas Mask)", "Miễn nhiễm khí độc Swamp Cave & bom độc", ItemCategory::Armor, 1.5f, 1, {75, 82, 75, 255}, 101);
        i.armorSlot = ArmorSlot::Head; i.armorMaterial = ArmorMaterial::Hazard; i.armorValue = 25.0f;
    }
    regArmorSet(ItemId::TekHelmet, ItemId::TekChestpiece, ItemId::TekGauntlets, ItemId::TekLeggings, ItemId::TekBoots,
                "Giáp Tek (Tek Suit)", ArmorMaterial::Tek, 180.0f, 75.0f, 75.0f, {75, 220, 255, 255});

    reg(ItemId::Cryopod, "Quả Cầu Cryopod", "Thu nhỏ khủng long mang theo; ném quả thứ 2 trong 5 phút gây Cryo Sickness", ItemCategory::Cryopod, 1.0f, 1, {70, 225, 245, 255}, 110);
    reg(ItemId::FertilizedEgg, "Trứng Thụ Tinh (Fertilized Egg)", "Ấp nở thành khủng long con ở nhiệt độ thích hợp", ItemCategory::Egg, 2.0f, 1, {245, 225, 170, 255}, 111);
    reg(ItemId::BlueprintItem, "Bản Vẽ (Blueprint)", "Chế tạo vật phẩm phẩm chất cao tại Bàn Rèn/Fabricator", ItemCategory::Blueprint, 0.2f, 1, {95, 175, 245, 255}, 112);

    auto regStruct = [&](ItemId id, const std::string& name, BlockType b, Color col) {
        auto& i = reg(id, name, "Đặt xuống thế giới xây dựng căn cứ hoặc trạm chế tạo", ItemCategory::Structure, 2.0f, 50, col, 115);
        i.placesBlock = b;
    };
    regStruct(ItemId::ThatchFloorItem, "Sàn Rơm (Thatch Foundation)", BlockType::ThatchFloor, {185, 165, 95, 255});
    regStruct(ItemId::ThatchWallItem, "Tường Rơm (Thatch Wall)", BlockType::ThatchWall, {175, 155, 88, 255});
    regStruct(ItemId::WoodFloorItem, "Sàn Gỗ (Wood Foundation)", BlockType::WoodFloor, {140, 96, 54, 255});
    regStruct(ItemId::WoodWallItem, "Tường Gỗ (Wood Wall)", BlockType::WoodWall, {128, 86, 48, 255});
    regStruct(ItemId::StoneFloorItem, "Sàn Đá (Stone Foundation)", BlockType::StoneFloor, {140, 142, 146, 255});
    regStruct(ItemId::StoneWallItem, "Tường Đá (Stone Wall)", BlockType::StoneWall, {132, 134, 138, 255});
    regStruct(ItemId::MetalFloorItem, "Sàn Kim Loại (Metal Foundation)", BlockType::MetalFloor, {175, 185, 198, 255});
    regStruct(ItemId::MetalWallItem, "Tường Kim Loại (Metal Wall)", BlockType::MetalWall, {165, 175, 188, 255});
    regStruct(ItemId::TekFloorItem, "Sàn Tek (Tek Foundation)", BlockType::TekFloor, {68, 200, 240, 255});
    regStruct(ItemId::TekWallItem, "Tường Tek (Tek Wall)", BlockType::TekWall, {60, 185, 228, 255});
    regStruct(ItemId::GreenhouseGlassItem, "Kính Nhà Kính (Greenhouse)", BlockType::GreenhouseGlass, {170, 235, 245, 255});
    regStruct(ItemId::TreePlatformItem, "Sàn Cây Hồng Sam (Tree Platform)", BlockType::TreePlatform, {125, 82, 48, 255});
    regStruct(ItemId::DoorFrameItem, "Khung Cửa (Doorframe)", BlockType::DoorFrame, {135, 92, 52, 255});
    regStruct(ItemId::DoorItem, "Cửa Gỗ/Đá (Door)", BlockType::DoorClosed, {150, 105, 62, 255});
    regStruct(ItemId::CampfireItem, "Lửa Trại (Campfire)", BlockType::CampfireBlock, {245, 135, 45, 255});
    regStruct(ItemId::MortarPestleItem, "Cối Giã (Mortar & Pestle)", BlockType::MortarBlock, {155, 155, 160, 255});
    regStruct(ItemId::CookingPotItem, "Nồi Nấu (Cooking Pot)", BlockType::CookingPotBlock, {105, 105, 115, 255});
    regStruct(ItemId::SmithyItem, "Bàn Rèn (Smithy)", BlockType::SmithyBlock, {165, 175, 185, 255});
    regStruct(ItemId::RefiningForgeItem, "Lò Luyện Kim (Refining Forge)", BlockType::ForgeBlock, {225, 115, 55, 255});
    regStruct(ItemId::FabricatorItem, "Máy Gia Công (Fabricator)", BlockType::FabricatorBlock, {185, 195, 205, 255});
    regStruct(ItemId::IndustrialCookerItem, "Bếp Công Nghiệp (Industrial Cooker)", BlockType::IndustrialCookerBlock, {205, 210, 220, 255});
    regStruct(ItemId::GeneratorItem, "Máy Phát Điện (Generator)", BlockType::GeneratorBlock, {215, 165, 55, 255});
    regStruct(ItemId::CableItem, "Dây Điện (Electrical Cable)", BlockType::CableBlock, {225, 195, 65, 255});
    regStruct(ItemId::OutletItem, "Ổ Điện (Electrical Outlet)", BlockType::OutletBlock, {235, 210, 85, 255});
    regStruct(ItemId::RefrigeratorItem, "Tủ Lạnh (Refrigerator)", BlockType::FridgeBlock, {235, 240, 245, 255});
    regStruct(ItemId::AirConditionerItem, "Máy Điều Hòa (Air Conditioner)", BlockType::AirConBlock, {185, 220, 245, 255});
    regStruct(ItemId::OmniLampItem, "Đèn Điện (Omni-Directional Lamp)", BlockType::LampBlock, {255, 245, 175, 255});
    regStruct(ItemId::AutoTurretItem, "Tháp Pháo Tự Động (Auto-Turret)", BlockType::TurretBlock, {145, 155, 165, 255});
    regStruct(ItemId::PreservingBinItem, "Thùng Bảo Quản (Preserving Bin)", BlockType::PreservingBinBlock, {145, 115, 78, 255});
    regStruct(ItemId::CompostBinItem, "Thùng Ủ Phân (Compost Bin)", BlockType::CompostBinBlock, {118, 92, 56, 255});
    regStruct(ItemId::FeedingTroughItem, "Máng Ăn Khủng Long (Feeding Trough)", BlockType::FeedingTroughBlock, {155, 108, 64, 255});
    regStruct(ItemId::CropPlotSmallItem, "Ô Trồng Cây Nhỏ", BlockType::CropPlotSmall, {125, 92, 58, 255});
    regStruct(ItemId::CropPlotMedItem, "Ô Trồng Cây Vừa", BlockType::CropPlotMed, {135, 98, 62, 255});
    regStruct(ItemId::CropPlotLargeItem, "Ô Trồng Cây Lớn", BlockType::CropPlotLarge, {145, 105, 68, 255});
    regStruct(ItemId::PipeIntakeItem, "Ống Hút Nước (Intake Pipe)", BlockType::PipeIntake, {125, 145, 175, 255});
    regStruct(ItemId::PipeStraightItem, "Ống Dẫn Nước (Pipe)", BlockType::PipeStraight, {145, 165, 195, 255});
    regStruct(ItemId::PipeTapItem, "Vòi Tưới Nước (Water Tap)", BlockType::PipeTap, {165, 185, 215, 255});
    regStruct(ItemId::WaterReservoirItem, "Bể Chứa Nước Mưa", BlockType::WaterReservoir, {125, 175, 225, 255});
    regStruct(ItemId::SleepingBagItem, "Túi Ngủ (1 Lần Dùng)", BlockType::SleepingBagBlock, {145, 118, 82, 255});
    regStruct(ItemId::SimpleBedItem, "Giường Đơn (Simple Bed)", BlockType::SimpleBedBlock, {165, 130, 88, 255});
    regStruct(ItemId::BunkBedItem, "Giường Tầng (Bunk Bed)", BlockType::BunkBedBlock, {185, 195, 208, 255});
    regStruct(ItemId::CryofridgeItem, "Tủ Cryofridge", BlockType::CryofridgeBlock, {75, 220, 245, 255});
    regStruct(ItemId::CloningChamberItem, "Lồng Nhân Bản (Cloning Chamber)", BlockType::CloningChamberBlock, {95, 235, 255, 255});
    regStruct(ItemId::TekReplicatorItem, "Máy Nhân Bản Tek Replicator", BlockType::TekReplicatorBlock, {68, 210, 255, 255});
    regStruct(ItemId::StorageBoxItem, "Rương Chứa Đồ (Storage Box)", BlockType::StorageBoxBlock, {145, 102, 58, 255});
    regStruct(ItemId::StandingTorchItem, "Đuốc Đứng (Standing Torch)", BlockType::TorchBlock, {255, 165, 65, 255});

    auto regSaddle = [&](ItemId id, const std::string& name, DinoSpeciesId sp, Color col) {
        auto& i = reg(id, name, "Yên cưỡi cho " + name, ItemCategory::Saddle, 5.0f, 1, col, 120);
        i.saddleSpecies = sp;
    };
    regSaddle(ItemId::SaddleParasaur, "Yên Parasaur", DinoSpeciesId::Parasaur, {165, 125, 78, 255});
    regSaddle(ItemId::SaddleTrike, "Yên Triceratops", DinoSpeciesId::Triceratops, {165, 120, 72, 255});
    regSaddle(ItemId::SaddleStego, "Yên Stegosaurus", DinoSpeciesId::Stegosaurus, {155, 115, 70, 255});
    regSaddle(ItemId::SaddleBronto, "Yên Sàn Brontosaurus", DinoSpeciesId::Brontosaurus, {185, 145, 88, 255});
    regSaddle(ItemId::SaddleAnky, "Yên Ankylosaurus", DinoSpeciesId::Ankylosaurus, {160, 125, 78, 255});
    regSaddle(ItemId::SaddleDoedi, "Yên Doedicurus", DinoSpeciesId::Doedicurus, {150, 120, 82, 255});
    regSaddle(ItemId::SaddleCastoroides, "Yên Hải Ly (Kiêm Bàn Rèn)", DinoSpeciesId::Castoroides, {155, 115, 75, 255});
    regSaddle(ItemId::SaddleMammoth, "Yên Mammoth", DinoSpeciesId::Mammoth, {165, 118, 72, 255});
    regSaddle(ItemId::SaddleTheri, "Yên Therizinosaurus", DinoSpeciesId::Therizinosaurus, {175, 130, 82, 255});
    regSaddle(ItemId::SaddleIguanodon, "Yên Iguanodon", DinoSpeciesId::Iguanodon, {160, 118, 72, 255});
    regSaddle(ItemId::SaddleEquus, "Yên Equus (Kiêm Cối Giã)", DinoSpeciesId::Equus, {168, 125, 78, 255});
    regSaddle(ItemId::SaddleRaptor, "Yên Raptor", DinoSpeciesId::Velociraptor, {160, 115, 70, 255});
    regSaddle(ItemId::SaddleCarno, "Yên Carnotaurus", DinoSpeciesId::Carnotaurus, {165, 118, 72, 255});
    regSaddle(ItemId::SaddleAllo, "Yên Allosaurus", DinoSpeciesId::Allosaurus, {172, 124, 78, 255});
    regSaddle(ItemId::SaddleRex, "Yên T-Rex", DinoSpeciesId::Tyrannosaurus, {185, 135, 85, 255});
    regSaddle(ItemId::SaddleSpino, "Yên Spinosaurus", DinoSpeciesId::Spinosaurus, {175, 135, 88, 255});
    regSaddle(ItemId::SaddleThyla, "Yên Thylacoleo", DinoSpeciesId::Thylacoleo, {170, 128, 82, 255});
    regSaddle(ItemId::SaddleYuty, "Yên Yutyrannus", DinoSpeciesId::Yutyrannus, {185, 140, 92, 255});
    regSaddle(ItemId::SaddleDaeodon, "Yên Daeodon", DinoSpeciesId::Daeodon, {165, 122, 78, 255});
    regSaddle(ItemId::SaddleBaryonyx, "Yên Baryonyx", DinoSpeciesId::Baryonyx, {168, 126, 80, 255});
    regSaddle(ItemId::SaddleMegatherium, "Yên Megatherium", DinoSpeciesId::Megatherium, {165, 122, 78, 255});
    regSaddle(ItemId::SaddleGiga, "Yên Giganotosaurus", DinoSpeciesId::Giganotosaurus, {195, 145, 92, 255});
    regSaddle(ItemId::SaddleCarchar, "Yên Carcharodontosaurus", DinoSpeciesId::Carcharodontosaurus, {195, 145, 92, 255});
    regSaddle(ItemId::SaddlePteranodon, "Yên Pteranodon", DinoSpeciesId::Pteranodon, {165, 135, 92, 255});
    regSaddle(ItemId::SaddleArgentavis, "Yên Argentavis (Kiêm Bàn Rèn)", DinoSpeciesId::Argentavis, {175, 140, 94, 255});
    regSaddle(ItemId::SaddleTapejara, "Yên Tapejara (3 Chỗ)", DinoSpeciesId::Tapejara, {170, 135, 90, 255});
    regSaddle(ItemId::SaddleQuetzal, "Yên Sàn Quetzalcoatlus", DinoSpeciesId::Quetzalcoatlus, {190, 150, 98, 255});
    regSaddle(ItemId::SaddleMegalodon, "Yên Megalodon", DinoSpeciesId::Megalodon, {155, 145, 125, 255});
    regSaddle(ItemId::SaddleBasilosaurus, "Yên Basilosaurus", DinoSpeciesId::Basilosaurus, {165, 150, 120, 255});
    regSaddle(ItemId::SaddlePlesiosaur, "Yên Sàn Plesiosaurus", DinoSpeciesId::Plesiosaurus, {175, 155, 125, 255});
    regSaddle(ItemId::SaddleMosa, "Yên Sàn Mosasaurus", DinoSpeciesId::Mosasaurus, {185, 165, 130, 255});
    regSaddle(ItemId::SaddleTuso, "Yên Tusoteuthis", DinoSpeciesId::Tusoteuthis, {175, 145, 130, 255});
    regSaddle(ItemId::SaddleSarco, "Yên Sarcosuchus", DinoSpeciesId::Sarcosuchus, {155, 125, 85, 255});
    regSaddle(ItemId::SaddleSabertooth, "Yên Sabertooth", DinoSpeciesId::Sabertooth, {160, 120, 78, 255});
    regSaddle(ItemId::SaddleDirebear, "Yên Direbear", DinoSpeciesId::Direbear, {165, 122, 80, 255});
    regSaddle(ItemId::SaddleWoollyRhino, "Yên Woolly Rhino", DinoSpeciesId::WoollyRhino, {170, 128, 84, 255});
    regSaddle(ItemId::SaddleCarbonemys, "Yên Carbonemys", DinoSpeciesId::Carbonemys, {150, 118, 76, 255});
    regSaddle(ItemId::SaddleParacer, "Yên Sàn Paraceratherium", DinoSpeciesId::Paraceratherium, {175, 135, 88, 255});
    regSaddle(ItemId::SaddleUniversal, "Yên Đa Năng (Universal Saddle)", DinoSpeciesId::COUNT, {195, 155, 95, 255});

    auto regArt = [&](ItemId id, const std::string& name, Color col) {
        reg(id, name, "Cổ vật từ Hang Động trên The Island dùng triệu hồi Boss tại Obelisk", ItemCategory::Artifact, 5.0f, 1, col, 130);
    };
    regArt(ItemId::ArtifactHunter, "Artifact of the Hunter", {80, 235, 110, 255});
    regArt(ItemId::ArtifactClever, "Artifact of the Clever", {90, 215, 245, 255});
    regArt(ItemId::ArtifactMassive, "Artifact of the Massive", {245, 125, 55, 255});
    regArt(ItemId::ArtifactSkylord, "Artifact of the Skylord", {185, 235, 255, 255});
    regArt(ItemId::ArtifactPack, "Artifact of the Pack", {215, 185, 75, 255});
    regArt(ItemId::ArtifactImmune, "Artifact of the Immune", {145, 235, 75, 255});
    regArt(ItemId::ArtifactStrong, "Artifact of the Strong", {115, 175, 255, 255});
    regArt(ItemId::ArtifactBrute, "Artifact of the Brute", {235, 75, 75, 255});
    regArt(ItemId::ArtifactCunning, "Artifact of the Cunning", {175, 95, 245, 255});
    regArt(ItemId::ArtifactDevourer, "Artifact of the Devourer", {245, 55, 95, 255});

    auto regTrophy = [&](ItemId id, const std::string& name, Color col) {
        reg(id, name, "Chiến lợi phẩm săn quái dùng mở cổng Boss", ItemCategory::Trophy, 0.5f, 50, col, 135);
    };
    regTrophy(ItemId::TrophyRexArm, "Móng Vuốt Rex (Tyrannosaurus Arm)", {205, 155, 95, 255});
    regTrophy(ItemId::TrophyMegalodonTooth, "Vây & Răng Megalodon", {185, 205, 225, 255});
    regTrophy(ItemId::TrophyArgentTalon, "Vuốt Argentavis", {215, 185, 135, 255});
    regTrophy(ItemId::TrophySarcoSkin, "Da Sarcosuchus", {95, 145, 85, 255});
    regTrophy(ItemId::TrophyTitanoboaVenom, "Nọc Titanoboa", {125, 225, 95, 255});
    regTrophy(ItemId::TrophySpinoSail, "Buồm Lưng Spinosaurus", {225, 115, 75, 255});
    regTrophy(ItemId::TrophyTheriClaws, "Vuốt Dài Therizinosaurus", {235, 225, 195, 255});
    regTrophy(ItemId::TrophyThylaClaw, "Móng Móc Thylacoleo", {195, 165, 125, 255});
    regTrophy(ItemId::TrophyBasiloBlubber, "Mỡ Basilosaurus", {225, 210, 175, 255});
    regTrophy(ItemId::TrophyTusoTentacle, "Xúc Tu Tusoteuthis", {195, 75, 110, 255});
    regTrophy(ItemId::TrophyGigaHeart, "Tim Giganotosaurus", {215, 45, 55, 255});
    regTrophy(ItemId::TrophyAlphaRaptorClaw, "Móng Alpha Raptor", {245, 65, 55, 255});
    regTrophy(ItemId::TrophyAlphaCarnoArm, "Tay Alpha Carno", {245, 75, 55, 255});
    regTrophy(ItemId::TrophyAlphaRexTooth, "Răng Alpha Rex", {255, 85, 65, 255});
    regTrophy(ItemId::TrophyBroodmother, "Cúp Broodmother Lysrix", {95, 235, 115, 255});
    regTrophy(ItemId::TrophyMegapithecus, "Cúp Megapithecus", {115, 185, 255, 255});
    regTrophy(ItemId::TrophyDragon, "Cúp Rồng Dragon", {255, 105, 55, 255});
    regTrophy(ItemId::TrophyOverseer, "Cúp The Overseer", {95, 240, 255, 255});
}

void Database::initRecipes() {
    m_recipes.clear();
    int nextId = 1;
    auto add = [&](ItemId out, int count, CraftingStation st, EngramTier tier, int lvl, int ep,
                   float time, bool bossUnlock, std::vector<RecipeIngredient> ing) {
        CraftingRecipe r;
        r.id = nextId++;
        r.output = out;
        r.outputCount = count;
        r.station = st;
        r.tier = tier;
        r.unlockLevel = lvl;
        r.epCost = ep;
        r.craftTime = time;
        r.requiresBossUnlock = bossUnlock;
        r.ingredients = std::move(ing);
        m_recipes.push_back(std::move(r));
    };

    add(ItemId::StonePick, 1, CraftingStation::Inventory, EngramTier::Thatch, 1, 0, 0.8f, false,
        {{ItemId::Stone, 1}, {ItemId::Wood, 1}, {ItemId::Thatch, 10}});
    add(ItemId::TorchItem, 1, CraftingStation::Inventory, EngramTier::Thatch, 1, 0, 0.5f, false,
        {{ItemId::Flint, 1}, {ItemId::Stone, 1}, {ItemId::Wood, 1}});
    add(ItemId::StoneHatchet, 1, CraftingStation::Inventory, EngramTier::Thatch, 2, 3, 0.8f, false,
        {{ItemId::Flint, 1}, {ItemId::Wood, 1}, {ItemId::Thatch, 10}});
    add(ItemId::Spear, 1, CraftingStation::Inventory, EngramTier::Thatch, 2, 3, 0.8f, false,
        {{ItemId::Wood, 8}, {ItemId::Fiber, 12}, {ItemId::Flint, 2}});
    add(ItemId::CampfireItem, 1, CraftingStation::Inventory, EngramTier::Thatch, 2, 3, 1.0f, false,
        {{ItemId::Thatch, 12}, {ItemId::Flint, 1}, {ItemId::Stone, 16}, {ItemId::Wood, 2}});
    add(ItemId::ThatchFloorItem, 1, CraftingStation::Inventory, EngramTier::Thatch, 4, 3, 1.0f, false,
        {{ItemId::Thatch, 20}, {ItemId::Wood, 6}, {ItemId::Fiber, 15}});
    add(ItemId::ThatchWallItem, 1, CraftingStation::Inventory, EngramTier::Thatch, 4, 3, 0.8f, false,
        {{ItemId::Thatch, 10}, {ItemId::Wood, 2}, {ItemId::Fiber, 7}});
    add(ItemId::SleepingBagItem, 1, CraftingStation::Inventory, EngramTier::Thatch, 4, 3, 1.0f, false,
        {{ItemId::Hide, 25}, {ItemId::Fiber, 15}});
    add(ItemId::Waterskin, 1, CraftingStation::Inventory, EngramTier::Thatch, 3, 6, 1.0f, false,
        {{ItemId::Hide, 4}, {ItemId::Fiber, 12}});
    add(ItemId::Slingshot, 1, CraftingStation::Inventory, EngramTier::Thatch, 5, 6, 1.0f, false,
        {{ItemId::Wood, 5}, {ItemId::Hide, 1}, {ItemId::Fiber, 20}});
    add(ItemId::WoodenClub, 1, CraftingStation::Inventory, EngramTier::Thatch, 8, 4, 1.0f, false,
        {{ItemId::Wood, 4}, {ItemId::Fiber, 15}});
    add(ItemId::ClothHat, 1, CraftingStation::Inventory, EngramTier::Thatch, 3, 3, 0.8f, false, {{ItemId::Fiber, 10}});
    add(ItemId::ClothShirt, 1, CraftingStation::Inventory, EngramTier::Thatch, 3, 3, 0.8f, false, {{ItemId::Fiber, 40}});
    add(ItemId::ClothGloves, 1, CraftingStation::Inventory, EngramTier::Thatch, 3, 3, 0.8f, false, {{ItemId::Fiber, 18}});
    add(ItemId::ClothPants, 1, CraftingStation::Inventory, EngramTier::Thatch, 3, 3, 0.8f, false, {{ItemId::Fiber, 50}});
    add(ItemId::ClothBoots, 1, CraftingStation::Inventory, EngramTier::Thatch, 3, 3, 0.8f, false, {{ItemId::Fiber, 25}, {ItemId::Hide, 6}});

    add(ItemId::MortarPestleItem, 1, CraftingStation::Inventory, EngramTier::Wood, 6, 6, 1.2f, false,
        {{ItemId::Stone, 65}, {ItemId::Hide, 15}});
    add(ItemId::Sparkpowder, 2, CraftingStation::MortarPestle, EngramTier::Wood, 6, 3, 0.8f, false,
        {{ItemId::Flint, 2}, {ItemId::Stone, 1}});
    add(ItemId::Narcotic, 1, CraftingStation::MortarPestle, EngramTier::Wood, 6, 6, 0.8f, false,
        {{ItemId::Narcoberry, 5}, {ItemId::SpoiledMeat, 1}});
    add(ItemId::Stimulant, 1, CraftingStation::MortarPestle, EngramTier::Wood, 11, 6, 0.8f, false,
        {{ItemId::Stimberry, 5}, {ItemId::Sparkpowder, 2}});
    add(ItemId::Gunpowder, 1, CraftingStation::MortarPestle, EngramTier::Wood, 15, 2, 0.8f, false,
        {{ItemId::Sparkpowder, 1}, {ItemId::Charcoal, 1}});
    add(ItemId::CementingPaste, 1, CraftingStation::MortarPestle, EngramTier::Wood, 13, 3, 0.8f, false,
        {{ItemId::Chitin, 4}, {ItemId::Stone, 8}});
    add(ItemId::Spyglass, 1, CraftingStation::Inventory, EngramTier::Wood, 7, 2, 1.0f, false,
        {{ItemId::Wood, 5}, {ItemId::Hide, 10}, {ItemId::Fiber, 10}, {ItemId::Crystal, 2}});
    add(ItemId::SimpleBedItem, 1, CraftingStation::Inventory, EngramTier::Wood, 7, 8, 1.5f, false,
        {{ItemId::Wood, 15}, {ItemId::Thatch, 80}, {ItemId::Fiber, 30}, {ItemId::Hide, 40}});
    add(ItemId::Bola, 1, CraftingStation::Inventory, EngramTier::Wood, 9, 8, 0.8f, false,
        {{ItemId::Thatch, 10}, {ItemId::Stone, 3}, {ItemId::Fiber, 15}, {ItemId::Hide, 3}});
    add(ItemId::Bow, 1, CraftingStation::Inventory, EngramTier::Wood, 10, 11, 1.0f, false,
        {{ItemId::Wood, 15}, {ItemId::Fiber, 50}});
    add(ItemId::StoneArrow, 2, CraftingStation::Inventory, EngramTier::Wood, 10, 2, 0.5f, false,
        {{ItemId::Thatch, 2}, {ItemId::Flint, 1}, {ItemId::Fiber, 2}});
    add(ItemId::TranqArrow, 1, CraftingStation::Inventory, EngramTier::Wood, 21, 8, 0.5f, false,
        {{ItemId::StoneArrow, 1}, {ItemId::Narcotic, 1}});
    add(ItemId::CookingPotItem, 1, CraftingStation::Inventory, EngramTier::Wood, 8, 9, 1.5f, false,
        {{ItemId::Stone, 75}, {ItemId::Thatch, 15}, {ItemId::Wood, 15}, {ItemId::Flint, 5}});
    add(ItemId::StorageBoxItem, 1, CraftingStation::Inventory, EngramTier::Wood, 4, 6, 1.0f, false,
        {{ItemId::Wood, 25}, {ItemId::Thatch, 20}, {ItemId::Fiber, 10}});
    add(ItemId::StandingTorchItem, 1, CraftingStation::Inventory, EngramTier::Wood, 7, 6, 1.0f, false,
        {{ItemId::Stone, 8}, {ItemId::Flint, 1}, {ItemId::Wood, 3}, {ItemId::Thatch, 8}});
    add(ItemId::WoodFloorItem, 1, CraftingStation::Inventory, EngramTier::Wood, 11, 6, 1.0f, false,
        {{ItemId::Wood, 80}, {ItemId::Thatch, 20}, {ItemId::Fiber, 15}});
    add(ItemId::WoodWallItem, 1, CraftingStation::Inventory, EngramTier::Wood, 11, 7, 0.8f, false,
        {{ItemId::Wood, 40}, {ItemId::Thatch, 10}, {ItemId::Fiber, 7}});
    add(ItemId::DoorFrameItem, 1, CraftingStation::Inventory, EngramTier::Wood, 11, 6, 0.8f, false,
        {{ItemId::Wood, 30}, {ItemId::Thatch, 8}, {ItemId::Fiber, 6}});
    add(ItemId::DoorItem, 1, CraftingStation::Inventory, EngramTier::Wood, 11, 4, 0.8f, false,
        {{ItemId::Wood, 20}, {ItemId::Thatch, 6}, {ItemId::Fiber, 4}});
    add(ItemId::CompostBinItem, 1, CraftingStation::Inventory, EngramTier::Wood, 15, 6, 1.2f, false,
        {{ItemId::Wood, 50}, {ItemId::Thatch, 15}, {ItemId::Fiber, 12}});
    add(ItemId::PreservingBinItem, 1, CraftingStation::Inventory, EngramTier::Wood, 18, 9, 1.5f, false,
        {{ItemId::Stone, 30}, {ItemId::Wood, 30}, {ItemId::Thatch, 10}, {ItemId::Fiber, 20}});
    add(ItemId::FeedingTroughItem, 1, CraftingStation::Inventory, EngramTier::Wood, 18, 12, 1.5f, false,
        {{ItemId::Wood, 110}, {ItemId::Thatch, 25}, {ItemId::Fiber, 20}, {ItemId::MetalIngot, 8}});
    add(ItemId::CropPlotSmallItem, 1, CraftingStation::Inventory, EngramTier::Wood, 10, 9, 1.0f, false,
        {{ItemId::Wood, 20}, {ItemId::Thatch, 25}, {ItemId::Fiber, 15}, {ItemId::Stone, 40}});
    add(ItemId::CropPlotMedItem, 1, CraftingStation::Inventory, EngramTier::Wood, 26, 12, 1.2f, false,
        {{ItemId::Wood, 40}, {ItemId::Thatch, 40}, {ItemId::Fiber, 30}, {ItemId::Stone, 80}});
    add(ItemId::CropPlotLargeItem, 1, CraftingStation::Inventory, EngramTier::Wood, 36, 15, 1.5f, false,
        {{ItemId::Wood, 80}, {ItemId::Thatch, 40}, {ItemId::Fiber, 60}, {ItemId::Stone, 100}});
    add(ItemId::Parachute, 1, CraftingStation::Inventory, EngramTier::Wood, 22, 6, 1.0f, false,
        {{ItemId::Thatch, 20}, {ItemId::Fiber, 40}, {ItemId::Hide, 10}});
    add(ItemId::HideHat, 1, CraftingStation::Inventory, EngramTier::Wood, 15, 9, 0.8f, false, {{ItemId::Hide, 15}, {ItemId::Fiber, 6}});
    add(ItemId::HideShirt, 1, CraftingStation::Inventory, EngramTier::Wood, 15, 6, 0.8f, false, {{ItemId::Hide, 20}, {ItemId::Fiber, 8}});
    add(ItemId::HideGloves, 1, CraftingStation::Inventory, EngramTier::Wood, 15, 7, 0.8f, false, {{ItemId::Hide, 12}, {ItemId::Fiber, 5}});
    add(ItemId::HidePants, 1, CraftingStation::Inventory, EngramTier::Wood, 15, 9, 0.8f, false, {{ItemId::Hide, 25}, {ItemId::Fiber, 10}});
    add(ItemId::HideBoots, 1, CraftingStation::Inventory, EngramTier::Wood, 15, 7, 0.8f, false, {{ItemId::Hide, 12}, {ItemId::Fiber, 5}});

    add(ItemId::RefiningForgeItem, 1, CraftingStation::Inventory, EngramTier::Stone, 20, 21, 2.0f, false,
        {{ItemId::Stone, 125}, {ItemId::Flint, 5}, {ItemId::Hide, 65}, {ItemId::Wood, 20}, {ItemId::Fiber, 40}});
    add(ItemId::SmithyItem, 1, CraftingStation::Inventory, EngramTier::Stone, 20, 18, 2.0f, false,
        {{ItemId::MetalIngot, 5}, {ItemId::Stone, 50}, {ItemId::Wood, 30}, {ItemId::Hide, 20}});
    add(ItemId::MetalIngot, 1, CraftingStation::RefiningForge, EngramTier::Stone, 20, 0, 1.5f, false,
        {{ItemId::MetalOre, 2}});
    add(ItemId::Gasoline, 5, CraftingStation::RefiningForge, EngramTier::Stone, 20, 0, 2.0f, false,
        {{ItemId::Oil, 6}, {ItemId::Hide, 5}});
    add(ItemId::MetalPick, 1, CraftingStation::Smithy, EngramTier::Stone, 20, 6, 1.2f, false,
        {{ItemId::MetalIngot, 1}, {ItemId::Wood, 1}, {ItemId::Hide, 10}});
    add(ItemId::MetalHatchet, 1, CraftingStation::Smithy, EngramTier::Stone, 20, 6, 1.2f, false,
        {{ItemId::MetalIngot, 8}, {ItemId::Wood, 1}, {ItemId::Hide, 10}});
    add(ItemId::Pike, 1, CraftingStation::Smithy, EngramTier::Stone, 25, 10, 1.2f, false,
        {{ItemId::MetalIngot, 10}, {ItemId::Wood, 10}, {ItemId::Hide, 20}});
    add(ItemId::MetalSword, 1, CraftingStation::Smithy, EngramTier::Stone, 30, 11, 1.5f, false,
        {{ItemId::MetalIngot, 15}, {ItemId::Wood, 10}, {ItemId::Hide, 15}});
    add(ItemId::Crossbow, 1, CraftingStation::Smithy, EngramTier::Stone, 25, 12, 1.5f, false,
        {{ItemId::MetalIngot, 7}, {ItemId::Wood, 10}, {ItemId::Fiber, 35}});
    add(ItemId::GrapplingHook, 1, CraftingStation::Smithy, EngramTier::Stone, 47, 40, 1.0f, false,
        {{ItemId::MetalIngot, 9}, {ItemId::Fiber, 35}, {ItemId::CementingPaste, 6}, {ItemId::StoneArrow, 1}});
    add(ItemId::Scissors, 1, CraftingStation::Smithy, EngramTier::Stone, 21, 10, 1.0f, false,
        {{ItemId::MetalIngot, 12}, {ItemId::Obsidian, 6}, {ItemId::Hide, 8}});
    add(ItemId::FishingRod, 1, CraftingStation::Inventory, EngramTier::Stone, 18, 15, 1.2f, false,
        {{ItemId::Wood, 12}, {ItemId::Fiber, 25}, {ItemId::Thatch, 8}});
    add(ItemId::FishBasket, 1, CraftingStation::Inventory, EngramTier::Stone, 13, 6, 1.0f, false,
        {{ItemId::Wood, 60}, {ItemId::Thatch, 40}, {ItemId::Fiber, 120}});
    add(ItemId::Lasso, 1, CraftingStation::Inventory, EngramTier::Stone, 20, 4, 1.0f, false,
        {{ItemId::Fiber, 30}, {ItemId::Hide, 10}});
    add(ItemId::PipeIntakeItem, 1, CraftingStation::Inventory, EngramTier::Stone, 17, 5, 1.0f, false,
        {{ItemId::Stone, 15}});
    add(ItemId::PipeStraightItem, 1, CraftingStation::Inventory, EngramTier::Stone, 17, 2, 0.8f, false,
        {{ItemId::Stone, 10}});
    add(ItemId::PipeTapItem, 1, CraftingStation::Inventory, EngramTier::Stone, 17, 5, 0.8f, false,
        {{ItemId::Stone, 10}});
    add(ItemId::WaterReservoirItem, 1, CraftingStation::Inventory, EngramTier::Stone, 17, 7, 1.2f, false,
        {{ItemId::Stone, 80}, {ItemId::CementingPaste, 12}, {ItemId::Wood, 20}});
    add(ItemId::StoneFloorItem, 1, CraftingStation::Inventory, EngramTier::Stone, 24, 6, 1.2f, false,
        {{ItemId::Stone, 80}, {ItemId::Wood, 40}, {ItemId::Thatch, 30}});
    add(ItemId::StoneWallItem, 1, CraftingStation::Inventory, EngramTier::Stone, 24, 8, 1.0f, false,
        {{ItemId::Stone, 40}, {ItemId::Wood, 20}, {ItemId::Thatch, 15}});
    add(ItemId::WaterJar, 1, CraftingStation::Inventory, EngramTier::Stone, 26, 12, 1.2f, false,
        {{ItemId::Crystal, 7}, {ItemId::CementingPaste, 5}, {ItemId::Hide, 2}});

    add(ItemId::FurCap, 1, CraftingStation::Smithy, EngramTier::Stone, 23, 14, 1.2f, false, {{ItemId::Pelt, 32}, {ItemId::Hide, 14}, {ItemId::Fiber, 6}});
    add(ItemId::FurChest, 1, CraftingStation::Smithy, EngramTier::Stone, 23, 16, 1.2f, false, {{ItemId::Pelt, 56}, {ItemId::Hide, 25}, {ItemId::Fiber, 10}});
    add(ItemId::FurGauntlets, 1, CraftingStation::Smithy, EngramTier::Stone, 23, 12, 1.2f, false, {{ItemId::Pelt, 24}, {ItemId::Hide, 12}, {ItemId::Fiber, 5}});
    add(ItemId::FurLeggings, 1, CraftingStation::Smithy, EngramTier::Stone, 23, 16, 1.2f, false, {{ItemId::Pelt, 48}, {ItemId::Hide, 22}, {ItemId::Fiber, 8}});
    add(ItemId::FurBoots, 1, CraftingStation::Smithy, EngramTier::Stone, 23, 12, 1.2f, false, {{ItemId::Pelt, 28}, {ItemId::Hide, 14}, {ItemId::Fiber, 5}});

    add(ItemId::GhillieMask, 1, CraftingStation::Inventory, EngramTier::Stone, 33, 11, 1.2f, false, {{ItemId::OrganicPolymer, 10}, {ItemId::Hide, 10}, {ItemId::Fiber, 15}});
    add(ItemId::GhillieChest, 1, CraftingStation::Inventory, EngramTier::Stone, 33, 11, 1.2f, false, {{ItemId::OrganicPolymer, 12}, {ItemId::Hide, 12}, {ItemId::Fiber, 20}});
    add(ItemId::GhillieGauntlets, 1, CraftingStation::Inventory, EngramTier::Stone, 33, 11, 1.2f, false, {{ItemId::OrganicPolymer, 6}, {ItemId::Hide, 6}, {ItemId::Fiber, 10}});
    add(ItemId::GhillieLeggings, 1, CraftingStation::Inventory, EngramTier::Stone, 33, 11, 1.2f, false, {{ItemId::OrganicPolymer, 12}, {ItemId::Hide, 12}, {ItemId::Fiber, 20}});
    add(ItemId::GhillieBoots, 1, CraftingStation::Inventory, EngramTier::Stone, 33, 11, 1.2f, false, {{ItemId::OrganicPolymer, 6}, {ItemId::Hide, 6}, {ItemId::Fiber, 10}});

    add(ItemId::ChitinHelmet, 1, CraftingStation::Smithy, EngramTier::Stone, 37, 18, 1.2f, false, {{ItemId::Chitin, 30}, {ItemId::Hide, 10}, {ItemId::Fiber, 5}});
    add(ItemId::ChitinChest, 1, CraftingStation::Smithy, EngramTier::Stone, 37, 18, 1.2f, false, {{ItemId::Chitin, 40}, {ItemId::Hide, 14}, {ItemId::Fiber, 8}});
    add(ItemId::ChitinGauntlets, 1, CraftingStation::Smithy, EngramTier::Stone, 37, 15, 1.2f, false, {{ItemId::Chitin, 18}, {ItemId::Hide, 8}, {ItemId::Fiber, 4}});
    add(ItemId::ChitinLeggings, 1, CraftingStation::Smithy, EngramTier::Stone, 37, 15, 1.2f, false, {{ItemId::Chitin, 35}, {ItemId::Hide, 12}, {ItemId::Fiber, 6}});
    add(ItemId::ChitinBoots, 1, CraftingStation::Smithy, EngramTier::Stone, 37, 15, 1.2f, false, {{ItemId::Chitin, 20}, {ItemId::Hide, 8}, {ItemId::Fiber, 4}});

    add(ItemId::CookedMeat, 1, CraftingStation::Campfire, EngramTier::Thatch, 1, 0, 1.5f, false, {{ItemId::RawMeat, 1}});
    add(ItemId::CookedPrimeMeat, 1, CraftingStation::Campfire, EngramTier::Thatch, 1, 0, 1.8f, false, {{ItemId::RawPrimeMeat, 1}});
    add(ItemId::CookedLambChop, 1, CraftingStation::Campfire, EngramTier::Thatch, 1, 0, 1.8f, false, {{ItemId::RawMutton, 1}});
    add(ItemId::CookedFishMeat, 1, CraftingStation::Campfire, EngramTier::Thatch, 1, 0, 1.5f, false, {{ItemId::RawFishMeat, 1}});
    add(ItemId::CookedMeatJerky, 1, CraftingStation::PreservingBin, EngramTier::Wood, 18, 0, 4.0f, false, {{ItemId::CookedMeat, 1}, {ItemId::Oil, 1}, {ItemId::Sparkpowder, 3}});
    add(ItemId::PrimeMeatJerky, 1, CraftingStation::PreservingBin, EngramTier::Wood, 18, 0, 4.0f, false, {{ItemId::CookedPrimeMeat, 1}, {ItemId::Oil, 1}, {ItemId::Sparkpowder, 3}});
    add(ItemId::Fertilizer, 1, CraftingStation::CompostBin, EngramTier::Wood, 15, 0, 5.0f, false, {{ItemId::FecesMed, 3}, {ItemId::Thatch, 50}});

    add(ItemId::MedicalBrew, 1, CraftingStation::CookingPot, EngramTier::Wood, 8, 0, 1.5f, false, {{ItemId::Tintoberry, 20}, {ItemId::Narcotic, 2}, {ItemId::Waterskin, 1}});
    add(ItemId::EnergyBrew, 1, CraftingStation::CookingPot, EngramTier::Wood, 8, 0, 1.5f, false, {{ItemId::Azulberry, 20}, {ItemId::Stimulant, 2}, {ItemId::Waterskin, 1}});
    add(ItemId::LesserAntidote, 1, CraftingStation::CookingPot, EngramTier::Wood, 18, 16, 2.0f, false, {{ItemId::RareFlower, 10}, {ItemId::RareMushroom, 10}, {ItemId::Narcotic, 1}, {ItemId::Chitin, 4}});
    add(ItemId::MindwipeTonic, 1, CraftingStation::CookingPot, EngramTier::Stone, 24, 0, 3.0f, false, {{ItemId::CookedPrimeMeat, 24}, {ItemId::Mejoberry, 200}, {ItemId::Narcotic, 72}, {ItemId::Stimulant, 72}, {ItemId::RareFlower, 20}, {ItemId::RareMushroom, 20}});
    add(ItemId::SweetVeggieCake, 1, CraftingStation::CookingPot, EngramTier::Stone, 25, 0, 2.5f, false, {{ItemId::Honey, 2}, {ItemId::Sap, 4}, {ItemId::Rockarrot, 2}, {ItemId::Longrass, 2}, {ItemId::Savoroot, 2}, {ItemId::Stimulant, 4}, {ItemId::Fiber, 25}});

    add(ItemId::KibbleBasic, 1, CraftingStation::CookingPot, EngramTier::Wood, 8, 0, 1.5f, false, {{ItemId::CookedMeat, 1}, {ItemId::Amarberry, 10}, {ItemId::Mejoberry, 5}, {ItemId::Tintoberry, 10}, {ItemId::Fiber, 5}});
    add(ItemId::KibbleSimple, 1, CraftingStation::CookingPot, EngramTier::Wood, 15, 0, 1.5f, false, {{ItemId::CookedFishMeat, 1}, {ItemId::Rockarrot, 2}, {ItemId::Mejoberry, 5}, {ItemId::Fiber, 5}});
    add(ItemId::KibbleRegular, 1, CraftingStation::CookingPot, EngramTier::Stone, 25, 0, 1.5f, false, {{ItemId::CookedMeatJerky, 1}, {ItemId::Longrass, 2}, {ItemId::Savoroot, 2}, {ItemId::Fiber, 5}});
    add(ItemId::KibbleSuperior, 1, CraftingStation::CookingPot, EngramTier::Stone, 35, 0, 1.5f, false, {{ItemId::PrimeMeatJerky, 1}, {ItemId::Citronal, 2}, {ItemId::Sap, 1}, {ItemId::RareMushroom, 2}, {ItemId::Fiber, 5}});
    add(ItemId::KibbleExceptional, 1, CraftingStation::CookingPot, EngramTier::Metal, 45, 0, 1.5f, false, {{ItemId::PrimeMeatJerky, 1}, {ItemId::RareFlower, 1}, {ItemId::Mejoberry, 10}, {ItemId::Rockarrot, 2}, {ItemId::Fiber, 5}});
    add(ItemId::KibbleExtraordinary, 1, CraftingStation::CookingPot, EngramTier::Metal, 55, 0, 1.5f, false, {{ItemId::Honey, 1}, {ItemId::RareFlower, 2}, {ItemId::Mejoberry, 10}, {ItemId::Citronal, 2}, {ItemId::Fiber, 5}});

    add(ItemId::LongneckRifle, 1, CraftingStation::Smithy, EngramTier::Metal, 35, 18, 2.0f, false, {{ItemId::MetalIngot, 95}, {ItemId::Wood, 20}, {ItemId::Hide, 25}});
    add(ItemId::SimpleRifleAmmo, 2, CraftingStation::Smithy, EngramTier::Metal, 35, 6, 0.8f, false, {{ItemId::MetalIngot, 2}, {ItemId::Gunpowder, 12}});
    add(ItemId::TranqDart, 1, CraftingStation::Smithy, EngramTier::Metal, 62, 30, 0.8f, false, {{ItemId::SimpleRifleAmmo, 1}, {ItemId::Narcotic, 3}, {ItemId::MetalIngot, 2}});
    add(ItemId::ShockingTranqDart, 1, CraftingStation::Fabricator, EngramTier::Metal, 96, 30, 0.8f, false, {{ItemId::TranqDart, 1}, {ItemId::BioToxin, 2}, {ItemId::MetalIngot, 2}});

    add(ItemId::MetalFloorItem, 1, CraftingStation::Smithy, EngramTier::Metal, 45, 24, 1.8f, false, {{ItemId::MetalIngot, 50}, {ItemId::CementingPaste, 15}});
    add(ItemId::MetalWallItem, 1, CraftingStation::Smithy, EngramTier::Metal, 45, 12, 1.5f, false, {{ItemId::MetalIngot, 25}, {ItemId::CementingPaste, 7}});
    add(ItemId::GreenhouseGlassItem, 1, CraftingStation::Smithy, EngramTier::Metal, 42, 18, 1.5f, false, {{ItemId::Crystal, 25}, {ItemId::MetalIngot, 7}, {ItemId::CementingPaste, 7}});
    add(ItemId::TreePlatformItem, 1, CraftingStation::Smithy, EngramTier::Metal, 59, 55, 3.0f, false, {{ItemId::MetalIngot, 360}, {ItemId::CementingPaste, 120}, {ItemId::Wood, 200}});

    add(ItemId::FlakHelmet, 1, CraftingStation::Smithy, EngramTier::Metal, 56, 20, 1.5f, false, {{ItemId::MetalIngot, 10}, {ItemId::Hide, 7}, {ItemId::Fiber, 3}});
    add(ItemId::FlakChest, 1, CraftingStation::Smithy, EngramTier::Metal, 56, 18, 1.5f, false, {{ItemId::MetalIngot, 13}, {ItemId::Hide, 10}, {ItemId::Fiber, 4}});
    add(ItemId::FlakGauntlets, 1, CraftingStation::Smithy, EngramTier::Metal, 56, 16, 1.5f, false, {{ItemId::MetalIngot, 8}, {ItemId::Hide, 6}, {ItemId::Fiber, 4}});
    add(ItemId::FlakLeggings, 1, CraftingStation::Smithy, EngramTier::Metal, 56, 15, 1.5f, false, {{ItemId::MetalIngot, 16}, {ItemId::Hide, 12}, {ItemId::Fiber, 5}});
    add(ItemId::FlakBoots, 1, CraftingStation::Smithy, EngramTier::Metal, 56, 16, 1.5f, false, {{ItemId::MetalIngot, 8}, {ItemId::Hide, 6}, {ItemId::Fiber, 4}});

    add(ItemId::FabricatorItem, 1, CraftingStation::Smithy, EngramTier::Metal, 48, 24, 2.5f, false,
        {{ItemId::MetalIngot, 35}, {ItemId::CementingPaste, 20}, {ItemId::Sparkpowder, 50}, {ItemId::Crystal, 15}, {ItemId::Oil, 10}});
    add(ItemId::Polymer, 1, CraftingStation::Fabricator, EngramTier::Metal, 48, 6, 1.0f, false, {{ItemId::Obsidian, 2}, {ItemId::CementingPaste, 2}});
    add(ItemId::Electronics, 1, CraftingStation::Fabricator, EngramTier::Metal, 48, 6, 0.8f, false, {{ItemId::SilicaPearls, 3}, {ItemId::MetalIngot, 1}});

    add(ItemId::GeneratorItem, 1, CraftingStation::Fabricator, EngramTier::Metal, 49, 24, 2.5f, false, {{ItemId::MetalIngot, 25}, {ItemId::Electronics, 10}});
    add(ItemId::CableItem, 1, CraftingStation::Fabricator, EngramTier::Metal, 49, 12, 0.5f, false, {{ItemId::MetalIngot, 2}});
    add(ItemId::OutletItem, 1, CraftingStation::Fabricator, EngramTier::Metal, 49, 16, 0.8f, false, {{ItemId::MetalIngot, 3}, {ItemId::Electronics, 5}});
    add(ItemId::OmniLampItem, 1, CraftingStation::Fabricator, EngramTier::Metal, 50, 20, 1.0f, false, {{ItemId::MetalIngot, 10}, {ItemId::Crystal, 4}, {ItemId::Electronics, 2}});
    add(ItemId::RefrigeratorItem, 1, CraftingStation::Fabricator, EngramTier::Metal, 60, 20, 2.0f, false, {{ItemId::MetalIngot, 120}, {ItemId::Polymer, 15}, {ItemId::Crystal, 25}, {ItemId::Electronics, 10}});
    add(ItemId::AirConditionerItem, 1, CraftingStation::Fabricator, EngramTier::Metal, 61, 21, 2.0f, false, {{ItemId::MetalIngot, 80}, {ItemId::Electronics, 15}, {ItemId::Crystal, 15}, {ItemId::Polymer, 5}});
    add(ItemId::IndustrialCookerItem, 1, CraftingStation::Fabricator, EngramTier::Metal, 89, 60, 3.0f, false, {{ItemId::MetalIngot, 1800}, {ItemId::Polymer, 300}, {ItemId::Oil, 300}, {ItemId::CementingPaste, 450}});
    add(ItemId::AutoTurretItem, 1, CraftingStation::Fabricator, EngramTier::Metal, 68, 40, 2.5f, false, {{ItemId::MetalIngot, 140}, {ItemId::Electronics, 70}, {ItemId::CementingPaste, 50}, {ItemId::Polymer, 20}});
    add(ItemId::BunkBedItem, 1, CraftingStation::Fabricator, EngramTier::Metal, 54, 28, 2.0f, false, {{ItemId::MetalIngot, 60}, {ItemId::Polymer, 20}, {ItemId::Hide, 40}, {ItemId::Fiber, 30}});
    add(ItemId::Canteen, 1, CraftingStation::Fabricator, EngramTier::Metal, 54, 24, 1.5f, false, {{ItemId::MetalIngot, 10}, {ItemId::Polymer, 10}, {ItemId::Crystal, 12}, {ItemId::Hide, 5}});

    add(ItemId::FabricatedPistol, 1, CraftingStation::Fabricator, EngramTier::Metal, 55, 18, 2.0f, false, {{ItemId::MetalIngot, 60}, {ItemId::Polymer, 50}, {ItemId::CementingPaste, 40}});
    add(ItemId::SimpleBullet, 2, CraftingStation::Fabricator, EngramTier::Metal, 55, 6, 0.5f, false, {{ItemId::MetalIngot, 1}, {ItemId::Gunpowder, 6}});
    add(ItemId::PumpShotgun, 1, CraftingStation::Fabricator, EngramTier::Metal, 55, 18, 2.5f, false, {{ItemId::MetalIngot, 120}, {ItemId::Polymer, 60}, {ItemId::CementingPaste, 40}});
    add(ItemId::ShotgunShell, 1, CraftingStation::Fabricator, EngramTier::Metal, 39, 6, 0.5f, false, {{ItemId::SimpleBullet, 3}, {ItemId::MetalIngot, 1}, {ItemId::Gunpowder, 3}});
    add(ItemId::AssaultRifle, 1, CraftingStation::Fabricator, EngramTier::Metal, 58, 24, 2.5f, false, {{ItemId::MetalIngot, 100}, {ItemId::Polymer, 60}, {ItemId::CementingPaste, 70}});
    add(ItemId::CompoundBow, 1, CraftingStation::Fabricator, EngramTier::Metal, 79, 40, 2.5f, false, {{ItemId::MetalIngot, 85}, {ItemId::Polymer, 65}, {ItemId::CementingPaste, 45}});
    add(ItemId::MetalArrow, 1, CraftingStation::Fabricator, EngramTier::Metal, 79, 35, 0.8f, false, {{ItemId::MetalIngot, 6}, {ItemId::Polymer, 3}, {ItemId::CementingPaste, 3}});

    add(ItemId::ScubaMask, 1, CraftingStation::Fabricator, EngramTier::Metal, 81, 20, 1.5f, false, {{ItemId::Crystal, 20}, {ItemId::Polymer, 16}, {ItemId::Hide, 10}, {ItemId::SilicaPearls, 10}});
    add(ItemId::ScubaTank, 1, CraftingStation::Fabricator, EngramTier::Metal, 81, 35, 2.0f, false, {{ItemId::MetalIngot, 35}, {ItemId::Polymer, 15}, {ItemId::CementingPaste, 20}, {ItemId::Crystal, 10}});
    add(ItemId::ScubaLeggings, 1, CraftingStation::Fabricator, EngramTier::Metal, 81, 20, 1.5f, false, {{ItemId::Polymer, 16}, {ItemId::Hide, 16}, {ItemId::Fiber, 12}});
    add(ItemId::ScubaFlippers, 1, CraftingStation::Fabricator, EngramTier::Metal, 81, 20, 1.5f, false, {{ItemId::Chitin, 14}, {ItemId::Hide, 8}, {ItemId::Polymer, 6}});
    add(ItemId::GasMask, 1, CraftingStation::Fabricator, EngramTier::Metal, 85, 110, 2.0f, false, {{ItemId::Polymer, 220}, {ItemId::Crystal, 85}, {ItemId::SilicaPearls, 30}});

    add(ItemId::HazardHat, 1, CraftingStation::Fabricator, EngramTier::Metal, 68, 22, 1.5f, false, {{ItemId::Polymer, 12}, {ItemId::Crystal, 20}, {ItemId::Hide, 20}, {ItemId::Fiber, 18}});
    add(ItemId::HazardSuit, 1, CraftingStation::Fabricator, EngramTier::Metal, 68, 22, 1.5f, false, {{ItemId::Polymer, 25}, {ItemId::Crystal, 15}, {ItemId::Hide, 30}, {ItemId::Fiber, 25}});
    add(ItemId::HazardGloves, 1, CraftingStation::Fabricator, EngramTier::Metal, 68, 16, 1.5f, false, {{ItemId::Polymer, 10}, {ItemId::Hide, 18}, {ItemId::Fiber, 15}});
    add(ItemId::HazardPants, 1, CraftingStation::Fabricator, EngramTier::Metal, 68, 22, 1.5f, false, {{ItemId::Polymer, 20}, {ItemId::Hide, 25}, {ItemId::Fiber, 20}});
    add(ItemId::HazardBoots, 1, CraftingStation::Fabricator, EngramTier::Metal, 68, 16, 1.5f, false, {{ItemId::Polymer, 12}, {ItemId::Hide, 18}, {ItemId::Fiber, 15}});

    add(ItemId::RiotHelmet, 1, CraftingStation::Fabricator, EngramTier::Metal, 98, 40, 2.0f, false, {{ItemId::Polymer, 35}, {ItemId::Crystal, 25}, {ItemId::MetalIngot, 12}, {ItemId::SilicaPearls, 15}});
    add(ItemId::RiotChest, 1, CraftingStation::Fabricator, EngramTier::Metal, 98, 40, 2.0f, false, {{ItemId::Polymer, 50}, {ItemId::Crystal, 20}, {ItemId::MetalIngot, 20}, {ItemId::SilicaPearls, 25}});
    add(ItemId::RiotGauntlets, 1, CraftingStation::Fabricator, EngramTier::Metal, 98, 40, 2.0f, false, {{ItemId::Polymer, 25}, {ItemId::MetalIngot, 10}, {ItemId::SilicaPearls, 15}});
    add(ItemId::RiotLeggings, 1, CraftingStation::Fabricator, EngramTier::Metal, 98, 40, 2.0f, false, {{ItemId::Polymer, 45}, {ItemId::MetalIngot, 18}, {ItemId::SilicaPearls, 25}});
    add(ItemId::RiotBoots, 1, CraftingStation::Fabricator, EngramTier::Metal, 98, 40, 2.0f, false, {{ItemId::Polymer, 25}, {ItemId::MetalIngot, 10}, {ItemId::SilicaPearls, 15}});

    add(ItemId::Cryopod, 1, CraftingStation::Fabricator, EngramTier::Metal, 51, 20, 1.5f, false,
        {{ItemId::Crystal, 10}, {ItemId::Fiber, 15}, {ItemId::Hide, 5}, {ItemId::MetalIngot, 2}, {ItemId::Oil, 4}, {ItemId::Polymer, 8}});
    add(ItemId::CryofridgeItem, 1, CraftingStation::Fabricator, EngramTier::Metal, 88, 60, 2.5f, false,
        {{ItemId::Crystal, 25}, {ItemId::Electronics, 15}, {ItemId::MetalIngot, 225}, {ItemId::Polymer, 60}});

    add(ItemId::TekReplicatorItem, 1, CraftingStation::Fabricator, EngramTier::Tek, 1, 0, 3.0f, true,
        {{ItemId::Element, 100}, {ItemId::MetalIngot, 5000}, {ItemId::Crystal, 600}, {ItemId::BlackPearls, 150}, {ItemId::Polymer, 800}});
    add(ItemId::Element, 1, CraftingStation::TekReplicator, EngramTier::Tek, 1, 0, 2.0f, true,
        {{ItemId::ElementDust, 1000}});
    add(ItemId::TekFloorItem, 1, CraftingStation::TekReplicator, EngramTier::Tek, 1, 0, 2.0f, true,
        {{ItemId::MetalIngot, 100}, {ItemId::Polymer, 45}, {ItemId::Crystal, 20}, {ItemId::Element, 1}});
    add(ItemId::TekWallItem, 1, CraftingStation::TekReplicator, EngramTier::Tek, 1, 0, 1.5f, true,
        {{ItemId::MetalIngot, 35}, {ItemId::Polymer, 15}, {ItemId::Crystal, 10}, {ItemId::Element, 1}});
    add(ItemId::TekRifle, 1, CraftingStation::TekReplicator, EngramTier::Tek, 1, 0, 3.0f, true,
        {{ItemId::Polymer, 120}, {ItemId::MetalIngot, 450}, {ItemId::Crystal, 120}, {ItemId::Element, 20}, {ItemId::BlackPearls, 55}});
    add(ItemId::TekHelmet, 1, CraftingStation::TekReplicator, EngramTier::Tek, 1, 0, 2.5f, true,
        {{ItemId::Polymer, 120}, {ItemId::MetalIngot, 450}, {ItemId::Crystal, 120}, {ItemId::Element, 20}, {ItemId::BlackPearls, 55}});
    add(ItemId::TekChestpiece, 1, CraftingStation::TekReplicator, EngramTier::Tek, 1, 0, 2.5f, true,
        {{ItemId::Polymer, 120}, {ItemId::MetalIngot, 450}, {ItemId::Crystal, 120}, {ItemId::Element, 20}, {ItemId::BlackPearls, 55}});
    add(ItemId::TekGauntlets, 1, CraftingStation::TekReplicator, EngramTier::Tek, 1, 0, 2.5f, true,
        {{ItemId::Polymer, 120}, {ItemId::MetalIngot, 450}, {ItemId::Crystal, 120}, {ItemId::Element, 20}, {ItemId::BlackPearls, 55}});
    add(ItemId::TekLeggings, 1, CraftingStation::TekReplicator, EngramTier::Tek, 1, 0, 2.5f, true,
        {{ItemId::Polymer, 120}, {ItemId::MetalIngot, 450}, {ItemId::Crystal, 120}, {ItemId::Element, 20}, {ItemId::BlackPearls, 55}});
    add(ItemId::TekBoots, 1, CraftingStation::TekReplicator, EngramTier::Tek, 1, 0, 2.5f, true,
        {{ItemId::Polymer, 120}, {ItemId::MetalIngot, 450}, {ItemId::Crystal, 120}, {ItemId::Element, 20}, {ItemId::BlackPearls, 55}});
    add(ItemId::CloningChamberItem, 1, CraftingStation::TekReplicator, EngramTier::Tek, 1, 0, 4.0f, true,
        {{ItemId::MetalIngot, 5500}, {ItemId::Polymer, 800}, {ItemId::Crystal, 550}, {ItemId::BlackPearls, 200}, {ItemId::Element, 100}});

    add(ItemId::SaddleParasaur, 1, CraftingStation::Inventory, EngramTier::Wood, 9, 9, 1.0f, false, {{ItemId::Hide, 80}, {ItemId::Fiber, 50}, {ItemId::Wood, 15}});
    add(ItemId::SaddleTrike, 1, CraftingStation::Inventory, EngramTier::Wood, 16, 12, 1.2f, false, {{ItemId::Hide, 140}, {ItemId::Fiber, 80}, {ItemId::Wood, 25}});
    add(ItemId::SaddleRaptor, 1, CraftingStation::Inventory, EngramTier::Wood, 18, 9, 1.2f, false, {{ItemId::Hide, 110}, {ItemId::Fiber, 65}, {ItemId::Wood, 20}});
    add(ItemId::SaddleStego, 1, CraftingStation::Inventory, EngramTier::Stone, 26, 15, 1.5f, false, {{ItemId::Hide, 200}, {ItemId::Fiber, 110}, {ItemId::Wood, 35}});
    add(ItemId::SaddlePteranodon, 1, CraftingStation::Smithy, EngramTier::Stone, 38, 15, 1.5f, false, {{ItemId::Hide, 230}, {ItemId::Fiber, 125}, {ItemId::Chitin, 75}});
    add(ItemId::SaddleAnky, 1, CraftingStation::Smithy, EngramTier::Stone, 36, 18, 1.5f, false, {{ItemId::Hide, 260}, {ItemId::Fiber, 140}, {ItemId::MetalIngot, 10}});
    add(ItemId::SaddleDoedi, 1, CraftingStation::Smithy, EngramTier::Stone, 34, 20, 1.5f, false, {{ItemId::Hide, 200}, {ItemId::Fiber, 110}, {ItemId::Stone, 15}, {ItemId::MetalIngot, 5}});
    add(ItemId::SaddleCastoroides, 1, CraftingStation::Smithy, EngramTier::Metal, 61, 50, 2.0f, false, {{ItemId::Hide, 290}, {ItemId::Fiber, 200}, {ItemId::MetalIngot, 100}, {ItemId::Thatch, 180}, {ItemId::CementingPaste, 140}});
    add(ItemId::SaddleCarno, 1, CraftingStation::Smithy, EngramTier::Metal, 46, 21, 1.8f, false, {{ItemId::Hide, 320}, {ItemId::Fiber, 170}, {ItemId::MetalIngot, 30}});
    add(ItemId::SaddleArgentavis, 1, CraftingStation::Smithy, EngramTier::Metal, 62, 21, 2.0f, false, {{ItemId::Hide, 350}, {ItemId::Fiber, 185}, {ItemId::Chitin, 150}});
    add(ItemId::SaddleTheri, 1, CraftingStation::Smithy, EngramTier::Metal, 69, 40, 2.2f, false, {{ItemId::Hide, 285}, {ItemId::Fiber, 160}, {ItemId::Wood, 120}, {ItemId::MetalIngot, 55}});
    add(ItemId::SaddleRex, 1, CraftingStation::Smithy, EngramTier::Metal, 74, 40, 2.5f, false, {{ItemId::Hide, 380}, {ItemId::Fiber, 200}, {ItemId::MetalIngot, 50}});
    add(ItemId::SaddleSpino, 1, CraftingStation::Smithy, EngramTier::Metal, 71, 40, 2.5f, false, {{ItemId::Hide, 380}, {ItemId::Fiber, 200}, {ItemId::CementingPaste, 45}, {ItemId::SilicaPearls, 25}});
    add(ItemId::SaddleBronto, 1, CraftingStation::Smithy, EngramTier::Metal, 82, 35, 3.0f, false, {{ItemId::Hide, 550}, {ItemId::Fiber, 325}, {ItemId::MetalIngot, 90}, {ItemId::SilicaPearls, 125}, {ItemId::CementingPaste, 45}});
    add(ItemId::SaddleQuetzal, 1, CraftingStation::Fabricator, EngramTier::Metal, 97, 80, 3.5f, false, {{ItemId::Hide, 620}, {ItemId::Fiber, 400}, {ItemId::MetalIngot, 180}, {ItemId::SilicaPearls, 220}, {ItemId::CementingPaste, 120}});
    add(ItemId::SaddleGiga, 1, CraftingStation::Smithy, EngramTier::Metal, 96, 75, 3.5f, false, {{ItemId::Hide, 680}, {ItemId::Fiber, 350}, {ItemId::MetalIngot, 120}});
    add(ItemId::SaddleUniversal, 1, CraftingStation::Inventory, EngramTier::Wood, 15, 10, 1.5f, false, {{ItemId::Hide, 150}, {ItemId::Fiber, 85}, {ItemId::Wood, 20}});
    add(ItemId::SaddleCarbonemys, 1, CraftingStation::Inventory, EngramTier::Wood, 10, 6, 1.0f, false, {{ItemId::Hide, 170}, {ItemId::Fiber, 95}, {ItemId::CementingPaste, 10}});
    add(ItemId::SaddleEquus, 1, CraftingStation::Inventory, EngramTier::Wood, 20, 12, 1.2f, false, {{ItemId::Hide, 240}, {ItemId::Fiber, 160}, {ItemId::Stone, 65}});
    add(ItemId::SaddleIguanodon, 1, CraftingStation::Inventory, EngramTier::Stone, 30, 12, 1.2f, false, {{ItemId::Hide, 120}, {ItemId::Fiber, 75}, {ItemId::Wood, 35}});
    add(ItemId::SaddleMammoth, 1, CraftingStation::Smithy, EngramTier::Stone, 31, 18, 1.8f, false, {{ItemId::Hide, 260}, {ItemId::Fiber, 140}, {ItemId::MetalIngot, 10}});
    add(ItemId::SaddleSarco, 1, CraftingStation::Smithy, EngramTier::Stone, 35, 15, 1.5f, false, {{ItemId::Hide, 230}, {ItemId::Fiber, 120}, {ItemId::CementingPaste, 20}});
    add(ItemId::SaddleSabertooth, 1, CraftingStation::Smithy, EngramTier::Stone, 37, 18, 1.5f, false, {{ItemId::Hide, 290}, {ItemId::Fiber, 155}, {ItemId::MetalIngot, 20}});
    add(ItemId::SaddleParacer, 1, CraftingStation::Smithy, EngramTier::Metal, 50, 24, 2.2f, false, {{ItemId::Hide, 350}, {ItemId::Fiber, 200}, {ItemId::MetalIngot, 45}, {ItemId::SilicaPearls, 45}});
    add(ItemId::SaddleBaryonyx, 1, CraftingStation::Smithy, EngramTier::Metal, 49, 24, 1.8f, false, {{ItemId::Hide, 225}, {ItemId::Fiber, 350}, {ItemId::MetalIngot, 25}});
    add(ItemId::SaddleThyla, 1, CraftingStation::Smithy, EngramTier::Metal, 51, 22, 1.8f, false, {{ItemId::Hide, 285}, {ItemId::Fiber, 160}, {ItemId::MetalIngot, 25}});
    add(ItemId::SaddleMegatherium, 1, CraftingStation::Smithy, EngramTier::Metal, 52, 24, 2.0f, false, {{ItemId::Hide, 325}, {ItemId::Fiber, 130}, {ItemId::MetalIngot, 55}, {ItemId::CementingPaste, 100}});
    add(ItemId::SaddleWoollyRhino, 1, CraftingStation::Smithy, EngramTier::Metal, 53, 24, 2.0f, false, {{ItemId::Hide, 250}, {ItemId::Fiber, 130}, {ItemId::MetalIngot, 60}, {ItemId::CementingPaste, 100}});
    add(ItemId::SaddleDirebear, 1, CraftingStation::Smithy, EngramTier::Metal, 45, 24, 1.8f, false, {{ItemId::Hide, 300}, {ItemId::Fiber, 130}, {ItemId::CementingPaste, 100}});
    add(ItemId::SaddleTapejara, 1, CraftingStation::Smithy, EngramTier::Metal, 55, 21, 2.0f, false, {{ItemId::Hide, 260}, {ItemId::Fiber, 150}, {ItemId::Wood, 120}, {ItemId::MetalIngot, 45}});
    add(ItemId::SaddleDaeodon, 1, CraftingStation::Smithy, EngramTier::Metal, 59, 24, 2.0f, false, {{ItemId::Hide, 290}, {ItemId::Fiber, 155}, {ItemId::MetalIngot, 20}});
    add(ItemId::SaddleAllo, 1, CraftingStation::Smithy, EngramTier::Metal, 67, 35, 2.2f, false, {{ItemId::Hide, 320}, {ItemId::Fiber, 170}, {ItemId::MetalIngot, 30}});
    add(ItemId::SaddleYuty, 1, CraftingStation::Smithy, EngramTier::Metal, 80, 50, 2.5f, false, {{ItemId::Hide, 425}, {ItemId::Fiber, 350}, {ItemId::MetalIngot, 135}, {ItemId::SilicaPearls, 130}});
    add(ItemId::SaddleCarchar, 1, CraftingStation::Smithy, EngramTier::Metal, 96, 75, 3.5f, false, {{ItemId::Hide, 680}, {ItemId::Fiber, 350}, {ItemId::MetalIngot, 120}});
    add(ItemId::SaddleMegalodon, 1, CraftingStation::Smithy, EngramTier::Metal, 47, 18, 2.0f, false, {{ItemId::Hide, 290}, {ItemId::Fiber, 155}, {ItemId::CementingPaste, 30}});
    add(ItemId::SaddleBasilosaurus, 1, CraftingStation::Smithy, EngramTier::Metal, 60, 30, 2.5f, false, {{ItemId::Hide, 200}, {ItemId::Fiber, 250}, {ItemId::MetalIngot, 55}});
    add(ItemId::SaddlePlesiosaur, 1, CraftingStation::Smithy, EngramTier::Metal, 84, 50, 3.0f, false, {{ItemId::Hide, 680}, {ItemId::Fiber, 405}, {ItemId::MetalIngot, 215}, {ItemId::SilicaPearls, 125}, {ItemId::CementingPaste, 160}});
    add(ItemId::SaddleMosa, 1, CraftingStation::Fabricator, EngramTier::Metal, 93, 80, 3.5f, false, {{ItemId::Hide, 960}, {ItemId::Fiber, 600}, {ItemId::MetalIngot, 320}, {ItemId::SilicaPearls, 320}, {ItemId::CementingPaste, 180}});
    add(ItemId::SaddleTuso, 1, CraftingStation::Smithy, EngramTier::Metal, 91, 40, 3.0f, false, {{ItemId::Hide, 320}, {ItemId::Fiber, 240}, {ItemId::CementingPaste, 140}, {ItemId::MetalIngot, 45}});
}

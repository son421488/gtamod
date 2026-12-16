#pragma once
#include "rp_core.h"
#include <cstdio>

// Вспомогательная отрисовка текста (поддерживает кириллицу)
inline void DrawRPText(const std::string& text, float x, float y, float scale, int r, int g, int b, int a, int font = 0, bool center = false) {
    UI::SET_TEXT_FONT(font);
    UI::SET_TEXT_SCALE(0.0f, scale);
    UI::SET_TEXT_COLOUR(r, g, b, a);
    UI::SET_TEXT_CENTRE(center);
    UI::SET_TEXT_DROP_SHADOW();
    UI::SET_TEXT_OUTLINE();
    UI::_SET_TEXT_ENTRY("STRING");
    UI::_ADD_TEXT_COMPONENT_STRING((char*)text.c_str());
    UI::_DRAW_TEXT(x, y);
}

// Состояние приложений iPhone 13 Pro
enum PhoneApp {
    APP_HOME = 0,
    APP_CALLS,      // Звонки во фракции (911, FIB, EMS, Мафия, Банды)
    APP_JOBS,       // Биржа труда (профессии и инфо)
    APP_DELIVERY,   // Доставка (еда, оружие, аптечки, ремкомплекты)
    APP_AUTOSALON,  // Автосалон (покупка авто с доставкой)
    APP_REALTY,     // Недвижимость (дома/гаражи с телепортом)
    APP_BANK,       // Онлайн-банк (переводы, баланс)
    APP_WARDROBE    // Гардероб / Форма фракции
};

inline PhoneApp g_CurrentApp = APP_HOME;
inline int g_PhoneCursor = 0;
inline int g_MenuCursor = 0;
inline int g_MenuTab = 0; // 0 = Инвентарь, 1 = Транспорт, 2 = Анимации

// Списки товаров для доставки через iPhone
struct ShopItem {
    std::string name;
    int price;
    int type; // 0=Бургер, 1=Вода, 2=Аптечка, 3=Ремкомплект, 4=Канистра, 5=Отмычка, 6=Пистолет, 7=Автомат, 8=Броня
};

inline std::vector<ShopItem> g_DeliveryItems = {
    {"Бургер + Кола", 50, 0},
    {"Бутылка воды", 25, 1},
    {"Аптечка первой помощи", 200, 2},
    {"Ремкомплект авто", 350, 3},
    {"Канистра бензина", 150, 4},
    {"Набор отмычек", 400, 5},
    {"Пистолет (9mm)", 1200, 6},
    {"Карабин M4 (Нелегал)", 4500, 7},
    {"Тяжелый бронежилет", 800, 8}
};

struct CarShopItem {
    std::string name;
    std::string spawnName;
    int price;
};

inline std::vector<CarShopItem> g_CarShop = {
    {"Vapid Dominator (Маслкар)", "dominator", 15000},
    {"Pegassi Zentorno (Гиперкар)", "zentorno", 85000},
    {"Benefactor Dubsta 6x6", "dubsta3", 45000},
    {"Karin Sultan RS (Спорт)", "sultanrs", 28000},
    {"Bravado Buffalo STX", "buffalo4", 35000}
};

struct HouseShopItem {
    std::string name;
    int price;
    float x, y, z;
};

inline std::vector<HouseShopItem> g_HouseShop = {
    {"Апартаменты Eclipse Towers", 120000, -773.4f, 312.5f, 85.7f},
    {"Особняк в Вайнвуде", 250000, -174.3f, 497.2f, 137.6f},
    {"Дом на пляже Веспуччи", 65000, -1150.2f, -1520.4f, 10.6f},
    {"Бункер / База в Палето-Бэй", 90000, -112.5f, 6468.1f, 31.6f}
};

// Отрисовка обновленного RP HUD
inline void DrawRPHUD() {
    Ped ped = PLAYER::PLAYER_PED_ID();

    // 1. Верхний правый угол: RP-Баланс, Банк, Уровень и Фракция
    GRAPHICS::DRAW_RECT(0.915f, 0.075f, 0.155f, 0.115f, 15, 18, 24, 195);
    GRAPHICS::DRAW_RECT(0.915f, 0.018f, 0.155f, 0.004f, 46, 204, 113, 255); // Зеленая полоска акцента

    DrawRPText("~g~$ ~w~" + std::to_string(g_Player.rpCash) + " ~c~(Нал)", 0.845f, 0.025f, 0.34f, 255, 255, 255, 255, 4);
    DrawRPText("~b~Банк: ~w~$" + std::to_string(g_Player.rpBank), 0.845f, 0.050f, 0.30f, 200, 220, 255, 255, 4);
    DrawRPText("~y~LVL " + std::to_string(g_Player.level) + " ~c~(" + std::to_string(g_Player.exp) + "/" + std::to_string(g_Player.level * 100) + ")", 0.845f, 0.075f, 0.28f, 255, 230, 120, 255, 4);
    DrawRPText(GetFactionName(g_Player.faction), 0.845f, 0.100f, 0.26f, 180, 180, 190, 255, 4);

    // 2. Полоски Голода и Жажды над мини-картой
    float barW = 0.068f;
    // Фон
    GRAPHICS::DRAW_RECT(0.050f, 0.795f, barW, 0.012f, 20, 20, 20, 180);
    GRAPHICS::DRAW_RECT(0.122f, 0.795f, barW, 0.012f, 20, 20, 20, 180);
    // Заполнение (Голод - оранжевый, Жажда - голубой)
    float hFill = barW * (g_Player.hunger / 100.0f);
    float tFill = barW * (g_Player.thirst / 100.0f);
    GRAPHICS::DRAW_RECT(0.050f - (barW - hFill) * 0.5f, 0.795f, hFill, 0.008f, 230, 126, 34, 240);
    GRAPHICS::DRAW_RECT(0.122f - (barW - tFill) * 0.5f, 0.795f, tFill, 0.008f, 52, 152, 219, 240);
    DrawRPText("ЕДА", 0.050f, 0.785f, 0.20f, 255, 255, 255, 220, 4, true);
    DrawRPText("ВОДА", 0.122f, 0.785f, 0.20f, 255, 255, 255, 220, 4, true);

    // 3. Спидометр, Топливо и Ремень (если в авто)
    if (PED::IS_PED_IN_ANY_VEHICLE(ped, false)) {
        Vehicle veh = PED::GET_VEHICLE_PED_IS_IN(ped, false);
        float speedKmh = ENTITY::GET_ENTITY_SPEED(veh) * 3.6f;
        float fuel = g_Player.vehicleFuel.count(veh) ? g_Player.vehicleFuel[veh] : 100.0f;

        GRAPHICS::DRAW_RECT(0.915f, 0.880f, 0.145f, 0.110f, 15, 18, 24, 195);
        char spdBuf[32];
        sprintf_s(spdBuf, "%d КМ/Ч", (int)speedKmh);
        DrawRPText(spdBuf, 0.915f, 0.835f, 0.48f, 255, 255, 255, 255, 4, true);

        std::string beltStr = g_Player.seatbelt ? "~g~[РЕМЕНЬ ОК]" : "~r~[РЕМЕНЬ: B]";
        std::string engStr = g_Player.engineOn ? "~g~ДВИГ: ВКЛ" : "~r~ДВИГ: ВЫКЛ";
        DrawRPText(beltStr + "  " + engStr, 0.915f, 0.875f, 0.23f, 255, 255, 255, 255, 4, true);

        // Полоска топлива
        GRAPHICS::DRAW_RECT(0.915f, 0.912f, 0.125f, 0.012f, 40, 40, 40, 220);
        float fFill = 0.125f * (fuel / 100.0f);
        GRAPHICS::DRAW_RECT(0.915f - (0.125f - fFill) * 0.5f, 0.912f, fFill, 0.008f, 241, 196, 15, 255);
        DrawRPText("ТОПЛИВО: " + std::to_string((int)fuel) + "%", 0.915f, 0.902f, 0.20f, 255, 255, 255, 255, 4, true);
    }

    // 4. Кастомное уведомление над радаром
    if (GetTickCount() < g_NotifyTimer && !g_NotifyText.empty()) {
        GRAPHICS::DRAW_RECT(0.115f, 0.745f, 0.210f, 0.042f, 15, 18, 24, 215);
        GRAPHICS::DRAW_RECT(0.011f, 0.745f, 0.004f, 0.042f, 52, 152, 219, 255);
        DrawRPText(g_NotifyText, 0.018f, 0.733f, 0.25f, 255, 255, 255, 255, 4);
    }
}

// Спавн купленного или доставленного транспорта
inline void SpawnRPAuto(const std::string& modelName, const std::string& displayName) {
    Hash model = GAMEPLAY::GET_HASH_KEY((char*)modelName.c_str());
    if (!STREAMING::IS_MODEL_IN_CDIMAGE(model) || !STREAMING::IS_MODEL_A_VEHICLE(model)) return;
    STREAMING::REQUEST_MODEL(model);
    int timeout = 0;
    while (!STREAMING::HAS_MODEL_LOADED(model) && timeout < 100) {
        WAIT(10);
        timeout++;
    }
    Ped ped = PLAYER::PLAYER_PED_ID();
    Vector3 pos = ENTITY::GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS(ped, 0.0f, 5.5f, 0.5f);
    Vehicle veh = VEHICLE::CREATE_VEHICLE(model, pos.x, pos.y, pos.z, ENTITY::GET_ENTITY_HEADING(ped), true, false);
    VEHICLE::SET_VEHICLE_ON_GROUND_PROPERLY(veh);
    g_Player.vehicleFuel[veh] = 100.0f;
    STREAMING::SET_MODEL_AS_NO_LONGER_NEEDED(model);
    ShowRPNotify("~g~Транспорт доставлен: ~w~" + displayName);
}

// Отрисовка и логика iPhone 13 Pro
inline void ProcessIPhone13Pro(bool up, bool down, bool left, bool right, bool select, bool back) {
    float px = 0.86f; // Центр экрана телефона по X
    float py = 0.62f; // Центр экрана телефона по Y
    float pw = 0.21f; // Ширина корпуса
    float ph = 0.58f; // Высота корпуса

    // Корпус iPhone 13 Pro (Sierra Blue / Graphite рамка + OLED экран)
    GRAPHICS::DRAW_RECT(px, py, pw + 0.010f, ph + 0.016f, 65, 78, 92, 255); // Стальная рамка
    GRAPHICS::DRAW_RECT(px, py, pw, ph, 18, 22, 32, 245); // Экран (темная тема iOS)
    // Челка / Динамический остров сверху
    GRAPHICS::DRAW_RECT(px, py - ph * 0.47f, 0.075f, 0.018f, 5, 5, 8, 255);
    DrawRPText("13 Pro  5G", px - 0.072f, py - ph * 0.485f, 0.21f, 220, 220, 230, 255, 4);
    DrawRPText("100%", px + 0.072f, py - ph * 0.485f, 0.21f, 46, 204, 113, 255, 4);

    if (back) {
        if (g_CurrentApp != APP_HOME) {
            g_CurrentApp = APP_HOME;
            g_PhoneCursor = 0;
        } else {
            g_UIMode = UI_NONE;
        }
        return;
    }

    // Главный экран (Сетка приложений 2x4)
    if (g_CurrentApp == APP_HOME) {
        DrawRPText("iPhone 13 Pro", px, py - 0.23f, 0.34f, 255, 255, 255, 255, 4, true);
        DrawRPText("Баланс: $" + std::to_string(g_Player.rpBank), px, py - 0.20f, 0.24f, 46, 204, 113, 255, 4, true);

        const char* appNames[8] = {
            "Звонки 911", "Биржа Труда",
            "Доставка 24/7", "Автосалон",
            "Недвижимость", "Онлайн-Банк",
            "Гардероб", "Сохранить RP"
        };
        int appColors[8][3] = {
            {46, 204, 113}, {230, 126, 34},
            {231, 76, 60},  {52, 152, 219},
            {155, 89, 182}, {26, 188, 156},
            {241, 196, 15}, {149, 165, 166}
        };

        if (left && g_PhoneCursor % 2 == 1) g_PhoneCursor--;
        if (right && g_PhoneCursor % 2 == 0) g_PhoneCursor++;
        if (up && g_PhoneCursor >= 2) g_PhoneCursor -= 2;
        if (down && g_PhoneCursor <= 5) g_PhoneCursor += 2;

        for (int i = 0; i < 8; i++) {
            int col = i % 2;
            int row = i / 2;
            float ix = px - 0.048f + col * 0.096f;
            float iy = py - 0.12f + row * 0.092f;
            bool sel = (g_PhoneCursor == i);

            if (sel) GRAPHICS::DRAW_RECT(ix, iy, 0.082f, 0.068f, 255, 255, 255, 220);
            GRAPHICS::DRAW_RECT(ix, iy, 0.076f, 0.060f, appColors[i][0], appColors[i][1], appColors[i][2], 235);
            DrawRPText(appNames[i], ix, iy - 0.010f, 0.22f, 255, 255, 255, 255, 4, true);
        }

        if (select) {
            if (g_PhoneCursor == 7) {
                SaveRPData();
                ShowRPNotify("~g~Прогресс RP сохранен в GTA5_RP_Save.ini");
            } else {
                g_CurrentApp = (PhoneApp)(g_PhoneCursor + 1);
                g_PhoneCursor = 0;
            }
        }
    }
    // Приложение 1: Звонки во фракции
    else if (g_CurrentApp == APP_CALLS) {
        DrawRPText("Контакты и Фракции", px, py - 0.23f, 0.30f, 46, 204, 113, 255, 4, true);
        const char* contacts[6] = {
            "Полиция (LSPD) - Вызов/Вступить",
            "Федеральное Бюро (FIB)",
            "Скорая помощь (EMS) - Лечение",
            "Коллегия Адвокатов - Снять розыск",
            "Русская Мафия - Подкрепление",
            "Уличные Банды - Связь"
        };
        if (up && g_PhoneCursor > 0) g_PhoneCursor--;
        if (down && g_PhoneCursor < 5) g_PhoneCursor++;

        for (int i = 0; i < 6; i++) {
            float iy = py - 0.16f + i * 0.055f;
            if (g_PhoneCursor == i) GRAPHICS::DRAW_RECT(px, iy + 0.01f, 0.19f, 0.042f, 46, 204, 113, 120);
            DrawRPText(contacts[i], px - 0.088f, iy, 0.22f, 255, 255, 255, 255, 4);
        }

        if (select) {
            Ped ped = PLAYER::PLAYER_PED_ID();
            if (g_PhoneCursor == 2) { // EMS
                if (g_Player.rpBank >= 200) {
                    g_Player.rpBank -= 200;
                    ENTITY::SET_ENTITY_HEALTH(ped, ENTITY::GET_ENTITY_MAX_HEALTH(ped));
                    ShowRPNotify("~g~Медики EMS оказали помощь! (-$200)");
                } else ShowRPNotify("~r~Недостаточно средств на счету!");
            } else if (g_PhoneCursor == 3) { // Адвокат
                if (g_Player.rpBank >= 1000) {
                    g_Player.rpBank -= 1000;
                    PLAYER::SET_PLAYER_WANTED_LEVEL(PLAYER::PLAYER_ID(), 0, false);
                    PLAYER::SET_PLAYER_WANTED_LEVEL_NOW(PLAYER::PLAYER_ID(), false);
                    ShowRPNotify("~g~Адвокат закрыл дело! Розыск снят (-$1000)");
                } else ShowRPNotify("~r~Нужно $1000 на услуги адвоката!");
            } else {
                ShowRPNotify("~b~Вызов отправлен! ~w~Используйте меню фракций для вступления.");
            }
        }
    }
    // Приложение 2: Информация о профессиях (активируются в Шаге 2)
    else if (g_CurrentApp == APP_JOBS) {
        DrawRPText("Биржа Труда (Профессии)", px, py - 0.23f, 0.28f, 230, 126, 34, 255, 4, true);
        const char* jobList[9] = {
            "1. Уборщик улиц ($350/рейс)",
            "2. Грузчик в порту ($450/рейс)",
            "3. Садовник Вайнвуда ($400/рейс)",
            "4. Курьер / Доставщик ($550/рейс)",
            "5. Доставщик контрабанды ($1800)",
            "6. Дальнобойщик ($1200/рейс)",
            "7. Таксист ($500/заказ)",
            "8. Инкассатор ($1500/рейс)",
            "9. Автоугонщик ($2200/угон)"
        };
        if (up && g_PhoneCursor > 0) g_PhoneCursor--;
        if (down && g_PhoneCursor < 8) g_PhoneCursor++;

        for (int i = 0; i < 9; i++) {
            float iy = py - 0.17f + i * 0.042f;
            if (g_PhoneCursor == i) GRAPHICS::DRAW_RECT(px, iy + 0.008f, 0.19f, 0.034f, 230, 126, 34, 140);
            DrawRPText(jobList[i], px - 0.088f, iy, 0.21f, 255, 255, 255, 255, 4);
        }
        if (select) {
            g_Player.activeJob = (JobID)(g_PhoneCursor + 1);
            ShowRPNotify("~y~Выбрана профессия! ~w~Следуйте на метку работы.");
            g_UIMode = UI_NONE;
        }
    }
    // Приложение 3: Доставка еды, вещей и оружия
    else if (g_CurrentApp == APP_DELIVERY) {
        DrawRPText("Доставка (Оплата RP-счетом)", px, py - 0.23f, 0.27f, 231, 76, 60, 255, 4, true);
        if (up && g_PhoneCursor > 0) g_PhoneCursor--;
        if (down && g_PhoneCursor < (int)g_DeliveryItems.size() - 1) g_PhoneCursor++;

        for (int i = 0; i < (int)g_DeliveryItems.size(); i++) {
            float iy = py - 0.17f + i * 0.042f;
            if (g_PhoneCursor == i) GRAPHICS::DRAW_RECT(px, iy + 0.008f, 0.19f, 0.034f, 231, 76, 60, 140);
            std::string line = g_DeliveryItems[i].name + " - $" + std::to_string(g_DeliveryItems[i].price);
            DrawRPText(line, px - 0.088f, iy, 0.20f, 255, 255, 255, 255, 4);
        }
        if (select) {
            auto& item = g_DeliveryItems[g_PhoneCursor];
            if (g_Player.rpBank >= item.price) {
                g_Player.rpBank -= item.price;
                Ped ped = PLAYER::PLAYER_PED_ID();
                if (item.type == 0) g_Player.burgers++;
                else if (item.type == 1) g_Player.water++;
                else if (item.type == 2) g_Player.medkits++;
                else if (item.type == 3) g_Player.repairKits++;
                else if (item.type == 4) g_Player.jerryCans++;
                else if (item.type == 5) g_Player.lockpicks++;
                else if (item.type == 6) WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_PISTOL"), 120, false, true);
                else if (item.type == 7) WEAPON::GIVE_WEAPON_TO_PED(ped, GAMEPLAY::GET_HASH_KEY("WEAPON_CARBINERIFLE"), 240, false, true);
                else if (item.type == 8) PED::SET_PED_ARMOUR(ped, 100);
                ShowRPNotify("~g~Куплено: ~w~" + item.name);
            } else {
                ShowRPNotify("~r~Недостаточно денег на RP-счету!");
            }
        }
    }
    // Приложение 4: Автосалон
    else if (g_CurrentApp == APP_AUTOSALON) {
        DrawRPText("Автосалон Premium", px, py - 0.23f, 0.29f, 52, 152, 219, 255, 4, true);
        if (up && g_PhoneCursor > 0) g_PhoneCursor--;
        if (down && g_PhoneCursor < (int)g_CarShop.size() - 1) g_PhoneCursor++;

        for (int i = 0; i < (int)g_CarShop.size(); i++) {
            float iy = py - 0.16f + i * 0.055f;
            if (g_PhoneCursor == i) GRAPHICS::DRAW_RECT(px, iy + 0.01f, 0.19f, 0.042f, 52, 152, 219, 140);
            DrawRPText(g_CarShop[i].name + " ($" + std::to_string(g_CarShop[i].price) + ")", px - 0.088f, iy, 0.20f, 255, 255, 255, 255, 4);
        }
        if (select) {
            auto& car = g_CarShop[g_PhoneCursor];
            if (g_Player.rpBank >= car.price) {
                g_Player.rpBank -= car.price;
                SpawnRPAuto(car.spawnName, car.name);
                g_UIMode = UI_NONE;
            } else ShowRPNotify("~r~Не хватает средств на покупку авто!");
        }
    }
    // Приложение 5: Недвижимость
    else if (g_CurrentApp == APP_REALTY) {
        DrawRPText("Агентство Недвижимости", px, py - 0.23f, 0.28f, 155, 89, 182, 255, 4, true);
        if (up && g_PhoneCursor > 0) g_PhoneCursor--;
        if (down && g_PhoneCursor < (int)g_HouseShop.size() - 1) g_PhoneCursor++;

        for (int i = 0; i < (int)g_HouseShop.size(); i++) {
            float iy = py - 0.16f + i * 0.055f;
            if (g_PhoneCursor == i) GRAPHICS::DRAW_RECT(px, iy + 0.01f, 0.19f, 0.042f, 155, 89, 182, 140);
            DrawRPText(g_HouseShop[i].name + " ($" + std::to_string(g_HouseShop[i].price) + ")", px - 0.088f, iy, 0.20f, 255, 255, 255, 255, 4);
        }
        if (select) {
            auto& h = g_HouseShop[g_PhoneCursor];
            if (g_Player.rpBank >= h.price) {
                g_Player.rpBank -= h.price;
                g_Player.houses.push_back({h.name, h.x, h.y, h.z});
                ENTITY::SET_ENTITY_COORDS(PLAYER::PLAYER_PED_ID(), h.x, h.y, h.z, false, false, false, true);
                ShowRPNotify("~g~Дом куплен! ~w~Вы прибыли в " + h.name);
                g_UIMode = UI_NONE;
            } else ShowRPNotify("~r~Не хватает денег на покупку дома!");
        }
    }
    // Приложение 6: Банк
    else if (g_CurrentApp == APP_BANK) {
        DrawRPText("Maze Bank RP", px, py - 0.23f, 0.30f, 26, 188, 156, 255, 4, true);
        DrawRPText("Наличные: $" + std::to_string(g_Player.rpCash), px - 0.085f, py - 0.15f, 0.25f, 255, 255, 255, 255, 4);
        DrawRPText("На карте: $" + std::to_string(g_Player.rpBank), px - 0.085f, py - 0.11f, 0.25f, 46, 204, 113, 255, 4);

        if (up || down) g_PhoneCursor = 1 - g_PhoneCursor;
        GRAPHICS::DRAW_RECT(px, py - 0.02f + g_PhoneCursor * 0.055f, 0.18f, 0.04f, 26, 188, 156, 150);
        DrawRPText("Положить все наличные на счет", px - 0.080f, py - 0.03f, 0.22f, 255, 255, 255, 255, 4);
        DrawRPText("Снять $1000 наличными", px - 0.080f, py + 0.025f, 0.22f, 255, 255, 255, 255, 4);

        if (select) {
            if (g_PhoneCursor == 0 && g_Player.rpCash > 0) {
                g_Player.rpBank += g_Player.rpCash;
                g_Player.rpCash = 0;
                ShowRPNotify("~g~Наличные зачислены на RP-счет!");
            } else if (g_PhoneCursor == 1 && g_Player.rpBank >= 1000) {
                g_Player.rpBank -= 1000;
                g_Player.rpCash += 1000;
                ShowRPNotify("~g~Снято $1000 наличными!");
            }
        }
    }
    // Приложение 7: Гардероб / Смена фракции (быстрый тест для MP-персонажа)
    else if (g_CurrentApp == APP_WARDROBE) {
        DrawRPText("Фракции и Форма (MP)", px, py - 0.23f, 0.28f, 241, 196, 15, 255, 4, true);
        if (up && g_PhoneCursor > 0) g_PhoneCursor--;
        if (down && g_PhoneCursor < 8) g_PhoneCursor++;

        for (int i = 1; i <= 9; i++) {
            float iy = py - 0.17f + (i - 1) * 0.042f;
            if (g_PhoneCursor == i - 1) GRAPHICS::DRAW_RECT(px, iy + 0.008f, 0.19f, 0.034f, 241, 196, 15, 140);
            DrawRPText(GetFactionName((FactionID)i), px - 0.088f, iy, 0.21f, 255, 255, 255, 255, 4);
        }
        if (select) {
            g_Player.faction = (FactionID)(g_PhoneCursor + 1);
            ApplyFactionOutfit(PLAYER::PLAYER_PED_ID(), g_Player.faction);
        }
    }
}

// Меню взаимодействия / Инвентарь (M на клавиатуре / Удержание Back на Steam Deck)
inline void ProcessRPMenu(bool up, bool down, bool left, bool right, bool select, bool back) {
    float mx = 0.22f;
    float my = 0.42f;
    GRAPHICS::DRAW_RECT(mx, my, 0.28f, 0.48f, 15, 18, 24, 235);
    GRAPHICS::DRAW_RECT(mx, my - 0.22f, 0.28f, 0.04f, 52, 152, 219, 255);

    const char* tabs[3] = {"ИНВЕНТАРЬ", "ТРАНСПОРТ", "АНИМАЦИИ"};
    DrawRPText(tabs[g_MenuTab], mx, my - 0.232f, 0.30f, 255, 255, 255, 255, 4, true);

    if (left) { g_MenuTab = (g_MenuTab + 2) % 3; g_MenuCursor = 0; }
    if (right) { g_MenuTab = (g_MenuTab + 1) % 3; g_MenuCursor = 0; }
    if (back) { g_UIMode = UI_NONE; return; }

    Ped ped = PLAYER::PLAYER_PED_ID();

    if (g_MenuTab == 0) { // Инвентарь
        std::vector<std::string> items = {
            "Съесть Бургер (" + std::to_string(g_Player.burgers) + " шт.)",
            "Выпить Воду (" + std::to_string(g_Player.water) + " шт.)",
            "Использовать Аптечку (" + std::to_string(g_Player.medkits) + " шт.)",
            "Ремкомплект для авто (" + std::to_string(g_Player.repairKits) + " шт.)",
            "Заправить из Канистры (" + std::to_string(g_Player.jerryCans) + " шт.)",
            "Взломать авто отмычкой (" + std::to_string(g_Player.lockpicks) + " шт.)"
        };
        if (up && g_MenuCursor > 0) g_MenuCursor--;
        if (down && g_MenuCursor < (int)items.size() - 1) g_MenuCursor++;

        for (int i = 0; i < (int)items.size(); i++) {
            float iy = my - 0.16f + i * 0.052f;
            if (g_MenuCursor == i) GRAPHICS::DRAW_RECT(mx, iy + 0.01f, 0.26f, 0.040f, 52, 152, 219, 140);
            DrawRPText(items[i], mx - 0.12f, iy, 0.24f, 255, 255, 255, 255, 4);
        }

        if (select) {
            if (g_MenuCursor == 0 && g_Player.burgers > 0) {
                g_Player.burgers--;
                g_Player.hunger = std::min(100.0f, g_Player.hunger + 45.0f);
                ShowRPNotify("~g~Вы съели бургер! Голод восполнен.");
            } else if (g_MenuCursor == 1 && g_Player.water > 0) {
                g_Player.water--;
                g_Player.thirst = std::min(100.0f, g_Player.thirst + 50.0f);
                ShowRPNotify("~b~Вы выпили воды! Жажда утолена.");
            } else if (g_MenuCursor == 2 && g_Player.medkits > 0) {
                g_Player.medkits--;
                ENTITY::SET_ENTITY_HEALTH(ped, ENTITY::GET_ENTITY_MAX_HEALTH(ped));
                ShowRPNotify("~g~Аптечка использована! Здоровье 100%.");
            } else if (g_MenuCursor == 3 && g_Player.repairKits > 0) {
                if (PED::IS_PED_IN_ANY_VEHICLE(ped, false)) {
                    g_Player.repairKits--;
                    Vehicle v = PED::GET_VEHICLE_PED_IS_IN(ped, false);
                    VEHICLE::SET_VEHICLE_FIXED(v);
                    ShowRPNotify("~g~Автомобиль отремонтирован!");
                } else ShowRPNotify("~r~Сядьте в автомобиль!");
            } else if (g_MenuCursor == 4 && g_Player.jerryCans > 0) {
                if (PED::IS_PED_IN_ANY_VEHICLE(ped, false)) {
                    g_Player.jerryCans--;
                    Vehicle v = PED::GET_VEHICLE_PED_IS_IN(ped, false);
                    g_Player.vehicleFuel[v] = 100.0f;
                    ShowRPNotify("~g~Бак заправлен на 100%!");
                } else ShowRPNotify("~r~Сядьте в автомобиль!");
            }
        }
    }
    else if (g_MenuTab == 1) { // Управление транспортом (удобно для Steam Deck)
        const char* vehOpts[5] = {
            "Пристегнуть / Отстегнуть ремень",
            "Заглушить / Завести двигатель",
            "Открыть / Закрыть центральный замок",
            "Включить / Выключить аварийку",
            "Заправиться на АЗС ($100)"
        };
        if (up && g_MenuCursor > 0) g_MenuCursor--;
        if (down && g_MenuCursor < 4) g_MenuCursor++;

        for (int i = 0; i < 5; i++) {
            float iy = my - 0.16f + i * 0.055f;
            if (g_MenuCursor == i) GRAPHICS::DRAW_RECT(mx, iy + 0.01f, 0.26f, 0.040f, 52, 152, 219, 140);
            DrawRPText(vehOpts[i], mx - 0.12f, iy, 0.24f, 255, 255, 255, 255, 4);
        }

        if (select && PED::IS_PED_IN_ANY_VEHICLE(ped, false)) {
            Vehicle v = PED::GET_VEHICLE_PED_IS_IN(ped, false);
            if (g_MenuCursor == 0) {
                g_Player.seatbelt = !g_Player.seatbelt;
                ShowRPNotify(g_Player.seatbelt ? "~g~Ремень пристегнут" : "~y~Ремень отстегнут");
            } else if (g_MenuCursor == 1) {
                g_Player.engineOn = !g_Player.engineOn;
                VEHICLE::SET_VEHICLE_ENGINE_ON(v, g_Player.engineOn, true, true);
            } else if (g_MenuCursor == 2) {
                g_Player.doorsLocked = !g_Player.doorsLocked;
                VEHICLE::SET_VEHICLE_DOORS_LOCKED(v, g_Player.doorsLocked ? 2 : 1);
                ShowRPNotify(g_Player.doorsLocked ? "~r~Двери закрыты" : "~g~Двери открыты");
            } else if (g_MenuCursor == 3) {
                g_Player.blinkerState = (g_Player.blinkerState == 3) ? 0 : 3;
                VEHICLE::SET_VEHICLE_INDICATOR_LIGHTS(v, 0, g_Player.blinkerState == 3);
                VEHICLE::SET_VEHICLE_INDICATOR_LIGHTS(v, 1, g_Player.blinkerState == 3);
            } else if (g_MenuCursor == 4) {
                if (g_Player.rpCash >= 100) {
                    g_Player.rpCash -= 100;
                    g_Player.vehicleFuel[v] = 100.0f;
                    ShowRPNotify("~g~Полный бак заправлен (-$100)");
                }
            }
        }
    }
    else if (g_MenuTab == 2) { // Анимации
        const char* anims[4] = {
            "Поднять руки (Сдаюсь)",
            "Скрестить руки (Охрана)",
            "Курить / Отдых",
            "Остановить анимацию"
        };
        if (up && g_MenuCursor > 0) g_MenuCursor--;
        if (down && g_MenuCursor < 3) g_MenuCursor++;

        for (int i = 0; i < 4; i++) {
            float iy = my - 0.16f + i * 0.055f;
            if (g_MenuCursor == i) GRAPHICS::DRAW_RECT(mx, iy + 0.01f, 0.26f, 0.040f, 52, 152, 219, 140);
            DrawRPText(anims[i], mx - 0.12f, iy, 0.24f, 255, 255, 255, 255, 4);
        }

        if (select) {
            if (g_MenuCursor == 0) AI::TASK_HANDS_UP(ped, 60000, 0, -1, false);
            else if (g_MenuCursor == 1) AI::TASK_START_SCENARIO_IN_PLACE(ped, "WORLD_HUMAN_GUARD_STAND", 0, true);
            else if (g_MenuCursor == 2) AI::TASK_START_SCENARIO_IN_PLACE(ped, "WORLD_HUMAN_SMOKING", 0, true);
            else AI::CLEAR_PED_TASKS_IMMEDIATELY(ped);
        }
    }
}
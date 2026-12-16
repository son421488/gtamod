#pragma once
#include "natives.h"
#include "types.h"
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <cmath>

// Состояния UI (для блокировки стандартного телефона и меню игры)
enum UIMode {
    UI_NONE = 0,
    UI_PHONE = 1,
    UI_MENU = 2
};

enum FactionID {
    FAC_NONE = 0,
    FAC_LSPD,
    FAC_FIB,
    FAC_EMS,
    FAC_LAWYER,
    FAC_POLITICIAN,
    FAC_FAMILIES,
    FAC_BALLAS,
    FAC_VAGOS,
    FAC_RUSSIAN_MAFIA
};

enum JobID {
    JOB_NONE = 0,
    JOB_CLEANER,      // Уборщик
    JOB_LOADER,       // Грузчик
    JOB_GARDENER,     // Садовник
    JOB_DELIVERY,     // Обычный доставщик
    JOB_SMUGGLER,     // Доставщик контрабанды
    JOB_TRUCKER,      // Дальнобойщик
    JOB_TAXI,         // Таксист
    JOB_CASH_TRANSIT, // Инкассатор
    JOB_CAR_THIEF     // Автоугонщик
};

struct OwnedVehicle {
    std::string name;
    Hash model;
    int primaryColor;
    int secondaryColor;
    float x, y, z, heading;
    bool parked;
};

struct OwnedHouse {
    std::string name;
    float x, y, z;
};

struct RPPlayerData {
    int rpCash = 1500;
    int rpBank = 5000;
    int level = 1;
    int exp = 0;

    float hunger = 100.0f;
    float thirst = 100.0f;

    FactionID faction = FAC_NONE;
    int factionRank = 1;
    JobID activeJob = JOB_NONE;

    // Инвентарь
    int burgers = 2;
    int water = 2;
    int medkits = 1;
    int repairKits = 1;
    int jerryCans = 1;
    int lockpicks = 0;

    // Недвижимость и авто
    std::vector<OwnedHouse> houses;
    std::vector<OwnedVehicle> vehicles;

    // Состояние авто
    bool seatbelt = false;
    bool engineOn = true;
    bool doorsLocked = false;
    int blinkerState = 0; // 0 - выкл, 1 - левый, 2 - правый, 3 - аварийка
    std::map<Vehicle, float> vehicleFuel;
};

inline RPPlayerData g_Player;
inline UIMode g_UIMode = UI_NONE;
inline std::string g_NotifyText = "";
inline DWORD g_NotifyTimer = 0;

inline void ShowRPNotify(const std::string& msg, int durationMs = 4000) {
    g_NotifyText = msg;
    g_NotifyTimer = GetTickCount() + durationMs;
}

inline void AddRPExp(int amount) {
    g_Player.exp += amount;
    int needed = g_Player.level * 100;
    while (g_Player.exp >= needed) {
        g_Player.exp -= needed;
        g_Player.level++;
        needed = g_Player.level * 100;
        ShowRPNotify("~g~НОВЫЙ УРОВЕНЬ! ~w~Теперь ваш RP-уровень: ~y~" + std::to_string(g_Player.level));
    }
}

inline std::string GetFactionName(FactionID id) {
    switch (id) {
        case FAC_LSPD: return "LSPD (Полиция)";
        case FAC_FIB: return "FIB (ФБР)";
        case FAC_EMS: return "EMS (Медики)";
        case FAC_LAWYER: return "Коллегия Адвокатов";
        case FAC_POLITICIAN: return "Мэрия / Правительство";
        case FAC_FAMILIES: return "The Families";
        case FAC_BALLAS: return "Ballas Gang";
        case FAC_VAGOS: return "Los Santos Vagos";
        case FAC_RUSSIAN_MAFIA: return "Русская Мафия (Братва)";
        default: return "Гражданский";
    }
}

// Поддержка MP-персонажей из Menyoo (mp_m_freemode_01 / mp_f_freemode_01)
inline bool IsFreemodePed(Ped ped) {
    Hash model = ENTITY::GET_ENTITY_MODEL(ped);
    return (model == GAMEPLAY::GET_HASH_KEY("mp_m_freemode_01") || 
            model == GAMEPLAY::GET_HASH_KEY("mp_f_freemode_01"));
}

inline void ApplyFactionOutfit(Ped ped, FactionID fac) {
    bool isMale = (ENTITY::GET_ENTITY_MODEL(ped) == GAMEPLAY::GET_HASH_KEY("mp_m_freemode_01"));
    if (!IsFreemodePed(ped)) {
        // Для сюжетных персонажей выдаем бронежилет/аксессуары, чтобы не сломать модель
        if (fac == FAC_LSPD || fac == FAC_FIB) PED::SET_PED_ARMOUR(ped, 100);
        ShowRPNotify("~y~Совет: ~w~Выберите MP-персонажа в Menyoo для полной формы фракции!");
        return;
    }

    // Сброс аксессуаров
    PED::CLEAR_ALL_PED_PROPS(ped);

    switch (fac) {
        case FAC_LSPD:
            PED::SET_PED_COMPONENT_VARIATION(ped, 11, isMale ? 55 : 48, 0, 0); // Китель полиции
            PED::SET_PED_COMPONENT_VARIATION(ped, 4,  isMale ? 35 : 34, 0, 0); // Брюки
            PED::SET_PED_COMPONENT_VARIATION(ped, 6,  isMale ? 25 : 25, 0, 0); // Ботинки
            PED::SET_PED_COMPONENT_VARIATION(ped, 8,  isMale ? 58 : 35, 0, 0); // Пояс с кобурой
            PED::SET_PED_COMPONENT_VARIATION(ped, 3,  isMale ? 0  : 14, 0, 0); // Руки
            break;
        case FAC_FIB:
            PED::SET_PED_COMPONENT_VARIATION(ped, 11, isMale ? 4  : 7,  0, 0); // Деловой пиджак
            PED::SET_PED_COMPONENT_VARIATION(ped, 4,  isMale ? 10 : 6,  0, 0); // Брюки
            PED::SET_PED_COMPONENT_VARIATION(ped, 6,  isMale ? 10 : 0,  0, 0); // Туфли
            PED::SET_PED_COMPONENT_VARIATION(ped, 8,  isMale ? 31 : 38, 0, 0); // Рубашка с галстуком
            PED::SET_PED_COMPONENT_VARIATION(ped, 9,  isMale ? 12 : 11, 0, 0); // Бронежилет FIB
            PED::SET_PED_COMPONENT_VARIATION(ped, 3,  isMale ? 4  : 3,  0, 0);
            break;
        case FAC_EMS:
            PED::SET_PED_COMPONENT_VARIATION(ped, 11, isMale ? 250 : 258, 0, 0); // Форма медика
            PED::SET_PED_COMPONENT_VARIATION(ped, 4,  isMale ? 96  : 99,  0, 0);
            PED::SET_PED_COMPONENT_VARIATION(ped, 6,  isMale ? 25  : 25,  0, 0);
            PED::SET_PED_COMPONENT_VARIATION(ped, 3,  isMale ? 85  : 109, 0, 0); // Перчатки
            break;
        case FAC_LAWYER:
        case FAC_POLITICIAN:
            PED::SET_PED_COMPONENT_VARIATION(ped, 11, isMale ? 28 : 57, 0, 0); // Строгий костюм
            PED::SET_PED_COMPONENT_VARIATION(ped, 4,  isMale ? 28 : 37, 0, 0);
            PED::SET_PED_COMPONENT_VARIATION(ped, 6,  isMale ? 10 : 6,  0, 0);
            PED::SET_PED_COMPONENT_VARIATION(ped, 8,  isMale ? 31 : 38, 0, 0);
            PED::SET_PED_COMPONENT_VARIATION(ped, 3,  isMale ? 4  : 3,  0, 0);
            break;
        case FAC_FAMILIES:
            PED::SET_PED_COMPONENT_VARIATION(ped, 11, isMale ? 14 : 14, 2, 0); // Зеленое худи/куртка
            PED::SET_PED_COMPONENT_VARIATION(ped, 4,  isMale ? 5  : 4,  0, 0); // Джинсы
            PED::SET_PED_COMPONENT_VARIATION(ped, 6,  isMale ? 1  : 1,  2, 0); // Кроссовки
            PED::SET_PED_COMPONENT_VARIATION(ped, 3,  isMale ? 1  : 5,  0, 0);
            break;
        case FAC_BALLAS:
            PED::SET_PED_COMPONENT_VARIATION(ped, 11, isMale ? 14 : 14, 5, 0); // Фиолетовый стиль
            PED::SET_PED_COMPONENT_VARIATION(ped, 4,  isMale ? 5  : 4,  1, 0);
            PED::SET_PED_COMPONENT_VARIATION(ped, 6,  isMale ? 1  : 1,  5, 0);
            PED::SET_PED_COMPONENT_VARIATION(ped, 3,  isMale ? 1  : 5,  0, 0);
            break;
        case FAC_VAGOS:
            PED::SET_PED_COMPONENT_VARIATION(ped, 11, isMale ? 14 : 14, 1, 0); // Желтый стиль
            PED::SET_PED_COMPONENT_VARIATION(ped, 4,  isMale ? 5  : 4,  2, 0);
            PED::SET_PED_COMPONENT_VARIATION(ped, 6,  isMale ? 1  : 1,  1, 0);
            PED::SET_PED_COMPONENT_VARIATION(ped, 3,  isMale ? 1  : 5,  0, 0);
            break;
        case FAC_RUSSIAN_MAFIA:
            // Стиль GTA 4: кожаная куртка / спортивный костюм / темный плащ
            PED::SET_PED_COMPONENT_VARIATION(ped, 11, isMale ? 37 : 64, 0, 0); // Кожанка
            PED::SET_PED_COMPONENT_VARIATION(ped, 4,  isMale ? 4  : 4,  0, 0); // Темные джинсы/брюки
            PED::SET_PED_COMPONENT_VARIATION(ped, 6,  isMale ? 10 : 10, 0, 0); // Ботинки
            PED::SET_PED_COMPONENT_VARIATION(ped, 8,  isMale ? 15 : 15, 0, 0);
            PED::SET_PED_COMPONENT_VARIATION(ped, 3,  isMale ? 1  : 3,  0, 0);
            break;
        default:
            break;
    }
    ShowRPNotify("~g~Форма фракции надета: ~w~" + GetFactionName(fac));
}

// Сохранение и загрузка прогресса в GTA5_RP_Save.ini
inline void SaveRPData() {
    std::ofstream file("GTA5_RP_Save.ini");
    if (!file.is_open()) return;
    file << "rpCash=" << g_Player.rpCash << "\n";
    file << "rpBank=" << g_Player.rpBank << "\n";
    file << "level=" << g_Player.level << "\n";
    file << "exp=" << g_Player.exp << "\n";
    file << "hunger=" << g_Player.hunger << "\n";
    file << "thirst=" << g_Player.thirst << "\n";
    file << "faction=" << (int)g_Player.faction << "\n";
    file << "factionRank=" << g_Player.factionRank << "\n";
    file << "burgers=" << g_Player.burgers << "\n";
    file << "water=" << g_Player.water << "\n";
    file << "medkits=" << g_Player.medkits << "\n";
    file << "repairKits=" << g_Player.repairKits << "\n";
    file << "jerryCans=" << g_Player.jerryCans << "\n";
    file << "lockpicks=" << g_Player.lockpicks << "\n";
    file.close();
}

inline void LoadRPData() {
    std::ifstream file("GTA5_RP_Save.ini");
    if (!file.is_open()) return;
    std::string line;
    while (std::getline(file, line)) {
        size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        std::string key = line.substr(0, eq);
        std::string val = line.substr(eq + 1);
        if (key == "rpCash") g_Player.rpCash = std::stoi(val);
        else if (key == "rpBank") g_Player.rpBank = std::stoi(val);
        else if (key == "level") g_Player.level = std::stoi(val);
        else if (key == "exp") g_Player.exp = std::stoi(val);
        else if (key == "hunger") g_Player.hunger = std::stof(val);
        else if (key == "thirst") g_Player.thirst = std::stof(val);
        else if (key == "faction") g_Player.faction = (FactionID)std::stoi(val);
        else if (key == "factionRank") g_Player.factionRank = std::stoi(val);
        else if (key == "burgers") g_Player.burgers = std::stoi(val);
        else if (key == "water") g_Player.water = std::stoi(val);
        else if (key == "medkits") g_Player.medkits = std::stoi(val);
        else if (key == "repairKits") g_Player.repairKits = std::stoi(val);
        else if (key == "jerryCans") g_Player.jerryCans = std::stoi(val);
        else if (key == "lockpicks") g_Player.lockpicks = std::stoi(val);
    }
    file.close();
}
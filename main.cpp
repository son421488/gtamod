#include "main.h"
#include "rp_core.h"
#include "rp_ui_phone.h"

// Проверка нажатия клавиши с антидребезгом
bool IsKeyJustPressed(int vk) {
    static std::map<int, bool> keyState;
    bool down = (GetAsyncKeyState(vk) & 0x8000) != 0;
    bool just = down && !keyState[vk];
    keyState[vk] = down;
    return just;
}

// Удержание кнопки геймпада (Steam Deck)
bool IsPadHoldTriggered(int control, int holdMs) {
    static std::map<int, DWORD> holdStart;
    static std::map<int, bool> triggered;
    if (CONTROLS::IS_DISABLED_CONTROL_PRESSED(0, control) || CONTROLS::IS_CONTROL_PRESSED(0, control)) {
        if (holdStart[control] == 0) holdStart[control] = GetTickCount();
        if (!triggered[control] && (GetTickCount() - holdStart[control] >= (DWORD)holdMs)) {
            triggered[control] = true;
            return true;
        }
    } else {
        holdStart[control] = 0;
        triggered[control] = false;
    }
    return false;
}

void UpdateSurviveAndVehiclePhysics() {
    static DWORD lastTick = GetTickCount();
    static float lastSpeed = 0.0f;
    DWORD now = GetTickCount();
    float dt = (now - lastTick) / 1000.0f;
    lastTick = now;
    if (dt > 0.5f) dt = 0.016f;

    Ped ped = PLAYER::PLAYER_PED_ID();
    if (!ENTITY::DOES_ENTITY_EXIST(ped) || ENTITY::IS_ENTITY_DEAD(ped)) return;

    // 1. Постепенный расход голода и жажды
    g_Player.hunger = std::max(0.0f, g_Player.hunger - 0.12f * dt);
    g_Player.thirst = std::max(0.0f, g_Player.thirst - 0.18f * dt);

    if (g_Player.hunger <= 0.0f || g_Player.thirst <= 0.0f) {
        static DWORD damageTimer = 0;
        if (now > damageTimer) {
            damageTimer = now + 3000;
            int hp = ENTITY::GET_ENTITY_HEALTH(ped);
            if (hp > 105) ENTITY::SET_ENTITY_HEALTH(ped, hp - 5);
            ShowRPNotify("~r~Вы голодаете или хотите пить! Откройте iPhone -> Доставка.");
        }
    }

    // 2. Физика транспорта (Топливо, Ремень безопасности, Вылет через лобовое, Поворотники)
    if (PED::IS_PED_IN_ANY_VEHICLE(ped, false)) {
        Vehicle veh = PED::GET_VEHICLE_PED_IS_IN(ped, false);
        if (!g_Player.vehicleFuel.count(veh)) g_Player.vehicleFuel[veh] = 100.0f;

        float speedKmh = ENTITY::GET_ENTITY_SPEED(veh) * 3.6f;

        // Резкое торможение об стену без ремня -> вылет через лобовое
        if (!g_Player.seatbelt && (lastSpeed - speedKmh) > 55.0f && lastSpeed > 65.0f) {
            PED::SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE(ped, 1);
            AI::TASK_LEAVE_VEHICLE(ped, veh, 4160); // Анимация вылета из авто
            ShowRPNotify("~r~Вы не были пристегнуты (B) и вылетели через лобовое!");
        }
        lastSpeed = speedKmh;

        // Расход топлива
        if (g_Player.engineOn && g_Player.vehicleFuel[veh] > 0.0f) {
            float burn = (0.04f + (speedKmh * 0.0025f)) * dt;
            g_Player.vehicleFuel[veh] = std::max(0.0f, g_Player.vehicleFuel[veh] - burn);
        }
        if (g_Player.vehicleFuel[veh] <= 0.0f) {
            VEHICLE::SET_VEHICLE_ENGINE_ON(veh, false, true, true);
        }

        // Быстрые клавиши авто на клавиатуре (когда не открыт телефон/меню)
        if (g_UIMode == UI_NONE) {
            if (IsKeyJustPressed('B')) {
                g_Player.seatbelt = !g_Player.seatbelt;
                ShowRPNotify(g_Player.seatbelt ? "~g~Ремень пристегнут" : "~y~Ремень отстегнут");
            }
            if (IsKeyJustPressed('Z')) {
                g_Player.engineOn = !g_Player.engineOn;
                VEHICLE::SET_VEHICLE_ENGINE_ON(veh, g_Player.engineOn, true, true);
            }
            if (IsKeyJustPressed('Q')) {
                g_Player.blinkerState = (g_Player.blinkerState == 1) ? 0 : 1;
                VEHICLE::SET_VEHICLE_INDICATOR_LIGHTS(veh, 1, g_Player.blinkerState == 1);
                VEHICLE::SET_VEHICLE_INDICATOR_LIGHTS(veh, 0, false);
            }
            if (IsKeyJustPressed('E')) {
                g_Player.blinkerState = (g_Player.blinkerState == 2) ? 0 : 2;
                VEHICLE::SET_VEHICLE_INDICATOR_LIGHTS(veh, 0, g_Player.blinkerState == 2);
                VEHICLE::SET_VEHICLE_INDICATOR_LIGHTS(veh, 1, false);
            }
        }
    } else {
        lastSpeed = 0.0f;
        g_Player.seatbelt = false;
    }
}

void ScriptMain() {
    LoadRPData();
    ShowRPNotify("~g~GTA 5 Enhanced RP загружен! ~w~iPhone: ~y~F3 / Hold D-Pad Up~w~ | Меню: ~y~M / Hold Back");

    while (true) {
        UpdateSurviveAndVehiclePhysics();
        DrawRPHUD();

        // Открытие / Закрытие iPhone 13 Pro (F3 или удержание D-Pad Up 400мс на Steam Deck)
        if (IsKeyJustPressed(VK_F3) || IsPadHoldTriggered(27, 400)) { // 27 = INPUT_PHONE
            g_UIMode = (g_UIMode == UI_PHONE) ? UI_NONE : UI_PHONE;
            g_CurrentApp = APP_HOME;
            g_PhoneCursor = 0;
        }

        // Открытие / Закрытие Меню/Инвентаря (M или I или удержание Back/Select 400мс)
        if (IsKeyJustPressed('M') || IsKeyJustPressed('I') || IsPadHoldTriggered(0, 400)) { // 0 = INPUT_NEXT_CAMERA (Back)
            g_UIMode = (g_UIMode == UI_MENU) ? UI_NONE : UI_MENU;
            g_MenuCursor = 0;
        }

        // АНТИ-КОНФЛИКТ: Блокируем стандартный телефон, смену оружия и паузу, пока открыт наш UI
        if (g_UIMode != UI_NONE) {
            CONTROLS::DISABLE_CONTROL_ACTION(0, 27, true);  // Стандартный телефон GTA
            CONTROLS::DISABLE_CONTROL_ACTION(0, 199, true); // Пауза P
            CONTROLS::DISABLE_CONTROL_ACTION(0, 200, true); // Пауза ESC / Start
            CONTROLS::DISABLE_CONTROL_ACTION(0, 24, true);  // Атака / Выстрел
            CONTROLS::DISABLE_CONTROL_ACTION(0, 25, true);  // Прицеливание
            CONTROLS::DISABLE_CONTROL_ACTION(0, 37, true);  // Колесо оружия
            CONTROLS::DISABLE_CONTROL_ACTION(0, 75, true);  // Выход из авто (F / Y)

            // Единое чтение навигации (Клавиатура + Геймпад Steam Deck)
            bool navUp    = IsKeyJustPressed(VK_UP)    || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 172);
            bool navDown  = IsKeyJustPressed(VK_DOWN)  || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 173);
            bool navLeft  = IsKeyJustPressed(VK_LEFT)  || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 174);
            bool navRight = IsKeyJustPressed(VK_RIGHT) || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 175);
            bool navSel   = IsKeyJustPressed(VK_RETURN)|| CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 176); // Enter / A
            bool navBack  = IsKeyJustPressed(VK_BACK)  || CONTROLS::IS_DISABLED_CONTROL_JUST_PRESSED(0, 177); // Backspace / B

            if (g_UIMode == UI_PHONE) {
                ProcessIPhone13Pro(navUp, navDown, navLeft, navRight, navSel, navBack);
            } else if (g_UIMode == UI_MENU) {
                ProcessRPMenu(navUp, navDown, navLeft, navRight, navSel, navBack);
            }
        }

        WAIT(0);
    }
}

BOOL APIENTRY DllMain(HMODULE hInstance, DWORD reason, LPVOID lpReserved) {
    switch (reason) {
        case DLL_PROCESS_ATTACH:
            scriptRegister(hInstance, ScriptMain);
            break;
        case DLL_PROCESS_DETACH:
            SaveRPData();
            scriptUnregister(hInstance);
            break;
    }
    return TRUE;
}
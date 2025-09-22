#pragma once
#include "json/include/nlohmann/json.hpp"
#include <fstream>
static const char* KeyNames[] = {
    "OFF",
    "VK_LBUTTON",
    "VK_RBUTTON",
    "VK_CANCEL",
    "VK_MBUTTON",
    "VK_XBUTTON1",
    "VK_XBUTTON2",
    "Unknown",
    "VK_BACK",
    "VK_TAB",
    "Unknown",
    "Unknown",
    "VK_CLEAR",
    "VK_RETURN",
    "Unknown",
    "Unknown",
    "VK_SHIFT",
    "VK_CONTROL",
    "VK_MENU",
    "VK_PAUSE",
    "VK_CAPITAL",
    "VK_KANA",
    "Unknown",
    "VK_JUNJA",
    "VK_FINAL",
    "VK_KANJI",
    "Unknown",
    "VK_ESCAPE",
    "VK_CONVERT",
    "VK_NONCONVERT",
    "VK_ACCEPT",
    "VK_MODECHANGE",
    "VK_SPACE",
    "VK_PRIOR",
    "VK_NEXT",
    "VK_END",
    "VK_HOME",
    "VK_LEFT",
    "VK_UP",
    "VK_RIGHT",
    "VK_DOWN",
    "VK_SELECT",
    "VK_PRINT",
    "VK_EXECUTE",
    "VK_SNAPSHOT",
    "VK_INSERT",
    "VK_DELETE",
    "VK_HELP",
    "0",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "A",
    "B",
    "C",
    "D",
    "E",
    "F",
    "G",
    "H",
    "I",
    "J",
    "K",
    "L",
    "M",
    "N",
    "O",
    "P",
    "Q",
    "R",
    "S",
    "T",
    "U",
    "V",
    "W",
    "X",
    "Y",
    "Z",
    "VK_LWIN",
    "VK_RWIN",
    "VK_APPS",
    "Unknown",
    "VK_SLEEP",
    "VK_NUMPAD0",
    "VK_NUMPAD1",
    "VK_NUMPAD2",
    "VK_NUMPAD3",
    "VK_NUMPAD4",
    "VK_NUMPAD5",
    "VK_NUMPAD6",
    "VK_NUMPAD7",
    "VK_NUMPAD8",
    "VK_NUMPAD9",
    "VK_MULTIPLY",
    "VK_ADD",
    "VK_SEPARATOR",
    "VK_SUBTRACT",
    "VK_DECIMAL",
    "VK_DIVIDE",
    "VK_F1",
    "VK_F2",
    "VK_F3",
    "VK_F4",
    "VK_F5",
    "VK_F6",
    "VK_F7",
    "VK_F8",
    "VK_F9",
    "VK_F10",
    "VK_F11",
    "VK_F12",
    "VK_F13",
    "VK_F14",
    "VK_F15",
    "VK_F16",
    "VK_F17",
    "VK_F18",
    "VK_F19",
    "VK_F20",
    "VK_F21",
    "VK_F22",
    "VK_F23",
    "VK_F24",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "VK_NUMLOCK",
    "VK_SCROLL",
    "VK_OEM_NEC_EQUAL",
    "VK_OEM_FJ_MASSHOU",
    "VK_OEM_FJ_TOUROKU",
    "VK_OEM_FJ_LOYA",
    "VK_OEM_FJ_ROYA",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "Unknown",
    "VK_LSHIFT",
    "VK_RSHIFT",
    "VK_LCONTROL",
    "VK_RCONTROL",
    "VK_LMENU",
    "VK_RMENU"
};
static const int KeyCodes[] = {
    0x0,  //Undefined
    0x01,
    0x02,
    0x03,
    0x04,
    0x05,
    0x06,
    0x07, //Undefined
    0x08,
    0x09,
    0x0A, //Reserved
    0x0B, //Reserved
    0x0C,
    0x0D,
    0x0E, //Undefined
    0x0F, //Undefined
    0x10,
    0x11,
    0x12,
    0x13,
    0x14,
    0x15,
    0x16, //IME On
    0x17,
    0x18,
    0x19,
    0x1A, //IME Off
    0x1B,
    0x1C,
    0x1D,
    0x1E,
    0x1F,
    0x20,
    0x21,
    0x22,
    0x23,
    0x24,
    0x25,
    0x26,
    0x27,
    0x28,
    0x29,
    0x2A,
    0x2B,
    0x2C,
    0x2D,
    0x2E,
    0x2F,
    0x30,
    0x31,
    0x32,
    0x33,
    0x34,
    0x35,
    0x36,
    0x37,
    0x38,
    0x39,
    0x3A, //Undefined
    0x3B, //Undefined
    0x3C, //Undefined
    0x3D, //Undefined
    0x3E, //Undefined
    0x3F, //Undefined
    0x40, //Undefined
    0x41,
    0x42,
    0x43,
    0x44,
    0x45,
    0x46,
    0x47,
    0x48,
    0x49,
    0x4A,
    0x4B,
    0x4C,
    0x4B,
    0x4E,
    0x4F,
    0x50,
    0x51,
    0x52,
    0x53,
    0x54,
    0x55,
    0x56,
    0x57,
    0x58,
    0x59,
    0x5A,
    0x5B,
    0x5C,
    0x5D,
    0x5E, //Rservered
    0x5F,
    0x60, //Numpad1
    0x61, //Numpad2
    0x62, //Numpad3
    0x63, //Numpad4
    0x64, //Numpad5
    0x65, //Numpad6
    0x66, //Numpad7
    0x67, //Numpad8
    0x68, //Numpad8
    0x69, //Numpad9
    0x6A,
    0x6B,
    0x6C,
    0x6D,
    0x6E,
    0x6F,
    0x70, //F1
    0x71, //F2
    0x72, //F3
    0x73, //F4
    0x74, //F5
    0x75, //F6
    0x76, //F7
    0x77, //F8
    0x78, //F9
    0x79, //F10
    0x7A, //F11
    0x7B, //F12
    0x7C, //F13
    0x7D, //F14
    0x7E, //F15
    0x7F, //F16
    0x80, //F17
    0x81, //F18
    0x82, //F19
    0x83, //F20
    0x84, //F21
    0x85, //F22
    0x86, //F23
    0x87, //F24
    0x88, //Unkown
    0x89, //Unkown
    0x8A, //Unkown
    0x8B, //Unkown
    0x8C, //Unkown
    0x8D, //Unkown
    0x8E, //Unkown
    0x8F, //Unkown
    0x90,
    0x91,
    0x92, //OEM Specific
    0x93, //OEM Specific
    0x94, //OEM Specific
    0x95, //OEM Specific
    0x96, //OEM Specific
    0x97, //Unkown
    0x98, //Unkown
    0x99, //Unkown
    0x9A, //Unkown
    0x9B, //Unkown
    0x9C, //Unkown
    0x9D, //Unkown
    0x9E, //Unkown 
    0x9F, //Unkown
    0xA0,
    0xA1,
    0xA2,
    0xA3,
    0xA4,
    0xA5
};

static void Hotkey(std::string text, int* k, const ImVec2& size_arg = ImVec2(0, 0))
{
    static std::unordered_map<int*, bool> waiting_for_key_map;
    static std::unordered_map<int*, int> old_key_map;

    bool& waitingforkey = waiting_for_key_map[k];
    int& old_key = old_key_map[k];

    ImGui::Text("%s", text.c_str());
    if (waitingforkey == false)
    {
        if (ImGui::Button(KeyNames[*k], size_arg))
        {
            waitingforkey = true;
            old_key = *k;
        }
    }
    else
    {
        ImGui::Button("...", size_arg);

        // Проверяем Escape для отмены
        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
        {
            *k = old_key;
            waitingforkey = false;
            return;
        }

        // Проверяем все возможные клавиши
        for (auto& Key : KeyCodes)
        {
            if (GetAsyncKeyState(Key) & 0x8000) // Дополнительная проверка через ImGui
            {
                *k = Key;
                waitingforkey = false;
                break;
            }
        }
    }
}

using json = nlohmann::json;

class c_menu {
public:
    static inline bool showMenu = false;

    struct s_vars {
        static inline bool a_enabled = true;
        static inline bool a_fov = true;
        static inline bool a_zombie = true;
        static inline bool a_players = true;
        static inline float a_fovsize = 150.f;
        static inline int a_bind = 0x02;

        static inline bool espBox = true;
        static inline bool headDot = true;
        static inline bool tracer = false;
        static inline bool skeletons = true;
        static inline bool showDistance = true;
        static inline bool showName = true;
        static inline bool showWeapon = true;
        static inline bool showHealth = true;

        static inline bool espBoxZ = true;
        static inline bool headDotZ = true;
        static inline bool tracerZ = false;
        static inline bool skeletonsZ = true;
        static inline bool showDistanceZ = true;
        static inline bool showNameZ = true;
        static inline bool showWeaponZ = true;
        static inline bool showHealthZ = true;

        static inline bool espBoxI = true;
        static inline bool tracerI = false;
        static inline bool showDistanceI = true;
        static inline bool showNameI = true;

        static inline bool showWeaponCrosshair = true;
        static inline bool noclip = false;
        static inline bool Fly = false;
        static inline bool freezeZombie = false;
        static inline float aspectratio = 1.f;
        static inline bool speedHack = false;
        static inline bool vacuum = false;
        static inline bool infStamina = true;

        static inline float speedHackValue = 1.f;

        static inline int vacZ = 0x79;
        static inline int vacL = 0x78;
    };

    static void save(const std::string& filename) {
        json j;

        // Aim settings
        j["a_enabled"] = s_vars::a_enabled;
        j["a_fov"] = s_vars::a_fov;
        j["a_zombie"] = s_vars::a_zombie;
        j["a_players"] = s_vars::a_players;
        j["a_fovsize"] = s_vars::a_fovsize;
        j["a_bind"] = s_vars::a_bind;

        // Player ESP
        j["espBox"] = s_vars::espBox;
        j["headDot"] = s_vars::headDot;
        j["tracer"] = s_vars::tracer;
        j["skeletons"] = s_vars::skeletons;
        j["showDistance"] = s_vars::showDistance;
        j["showName"] = s_vars::showName;
        j["showWeapon"] = s_vars::showWeapon;
        j["showHealth"] = s_vars::showHealth;

        // Zombie ESP
        j["espBoxZ"] = s_vars::espBoxZ;
        j["headDotZ"] = s_vars::headDotZ;
        j["tracerZ"] = s_vars::tracerZ;
        j["skeletonsZ"] = s_vars::skeletonsZ;
        j["showDistanceZ"] = s_vars::showDistanceZ;
        j["showNameZ"] = s_vars::showNameZ;
        j["showWeaponZ"] = s_vars::showWeaponZ;
        j["showHealthZ"] = s_vars::showHealthZ;

        // Item ESP
        j["espBoxI"] = s_vars::espBoxI;
        j["tracerI"] = s_vars::tracerI;
        j["showDistanceI"] = s_vars::showDistanceI;
        j["showNameI"] = s_vars::showNameI;

        // Other features
        j["showWeaponCrosshair"] = s_vars::showWeaponCrosshair;
        j["noclip"] = s_vars::noclip;
        j["Fly"] = s_vars::Fly;
        j["freezeZombie"] = s_vars::freezeZombie;
        j["aspectratio"] = s_vars::aspectratio;
        j["speedHack"] = s_vars::speedHack;
        j["vacuum"] = s_vars::vacuum;
        j["infStamina"] = s_vars::infStamina;
        j["speedHackValue"] = s_vars::speedHackValue;
        j["vacL"] = s_vars::vacL;
        j["vacZ"] = s_vars::vacZ;

        std::ofstream file(filename);
        if (file.is_open()) {
            file << j.dump(4);
            file.close();
        }
    }

    static void load(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return;

        try {
            json j;
            file >> j;

            // Aim settings
            s_vars::a_enabled = j.value("a_enabled", false);
            s_vars::a_fov = j.value("a_fov", false);
            s_vars::a_zombie = j.value("a_zombie", false);
            s_vars::a_players = j.value("a_players", false);
            s_vars::a_fovsize = j.value("a_fovsize", 150.f);
            s_vars::a_bind = j.value("a_bind", 0x02);

            // Player ESP
            s_vars::espBox = j.value("espBox", true);
            s_vars::headDot = j.value("headDot", true);
            s_vars::tracer = j.value("tracer", false);
            s_vars::skeletons = j.value("skeletons", true);
            s_vars::showDistance = j.value("showDistance", true);
            s_vars::showName = j.value("showName", true);
            s_vars::showWeapon = j.value("showWeapon", true);
            s_vars::showHealth = j.value("showHealth", true);

            // Zombie ESP
            s_vars::espBoxZ = j.value("espBoxZ", true);
            s_vars::headDotZ = j.value("headDotZ", true);
            s_vars::tracerZ = j.value("tracerZ", false);
            s_vars::skeletonsZ = j.value("skeletonsZ", true);
            s_vars::showDistanceZ = j.value("showDistanceZ", true);
            s_vars::showNameZ = j.value("showNameZ", true);
            s_vars::showWeaponZ = j.value("showWeaponZ", true);
            s_vars::showHealthZ = j.value("showHealthZ", true);

            // Item ESP
            s_vars::espBoxI = j.value("espBoxI", true);
            s_vars::tracerI = j.value("tracerI", false);
            s_vars::showDistanceI = j.value("showDistanceI", true);
            s_vars::showNameI = j.value("showNameI", true);

            // Other features
            s_vars::showWeaponCrosshair = j.value("showWeaponCrosshair", true);
            s_vars::noclip = j.value("noclip", false);
            s_vars::Fly = j.value("Fly", false);
            s_vars::freezeZombie = j.value("freezeZombie", false);
            s_vars::aspectratio = j.value("aspectratio", 1.f);
            s_vars::speedHack = j.value("speedHack", false);
            s_vars::vacuum = j.value("vacuum", false);
            s_vars::infStamina = j.value("infStamina", true);
            s_vars::vacL = j.value("vacL", 0x79);
            s_vars::vacZ = j.value("vacZ", 0x78);

        }
        catch (const std::exception& e) {
            // Обработка ошибок загрузки
        }
    }

    static void SetupImGuiStyle()
    {
        ImGuiStyle& style = ImGui::GetStyle();

        style.Alpha = 1.0f;
        style.DisabledAlpha = 1.0f;
        style.WindowPadding = ImVec2(12.0f, 12.0f);
        style.WindowBorderSize = 0.0f;
        style.WindowMinSize = ImVec2(20.0f, 20.0f);
        style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
        style.WindowMenuButtonPosition = ImGuiDir_Right;
        style.ChildRounding = 0.0f;
        style.ChildBorderSize = 1.0f;
        style.PopupRounding = 0.0f;
        style.PopupBorderSize = 1.0f;
        style.FramePadding = ImVec2(20.0f, 3.400000095367432f);
        style.FrameBorderSize = 0.0f;
        style.ItemSpacing = ImVec2(4.300000190734863f, 5.5f);
        style.ItemInnerSpacing = ImVec2(7.099999904632568f, 1.799999952316284f);
        style.CellPadding = ImVec2(12.10000038146973f, 9.199999809265137f);
        style.IndentSpacing = 0.0f;
        style.ColumnsMinSpacing = 4.900000095367432f;
        style.ScrollbarSize = 11.60000038146973f;
        style.ScrollbarRounding = 15.89999961853027f;
        style.GrabMinSize = 3.700000047683716f;
        style.TabRounding = 0.0f;
        style.TabBorderSize = 0.0f;
        style.TabMinWidthForCloseButton = 0.0f;
        style.ColorButtonPosition = ImGuiDir_Right;
        style.ButtonTextAlign = ImVec2(0.5f, 0.5f);
        style.SelectableTextAlign = ImVec2(0.0f, 0.0f);

        style.Colors[ImGuiCol_Text] = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
        style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.2745098173618317f, 0.3176470696926117f, 0.4509803950786591f, 1.0f);
        style.Colors[ImGuiCol_WindowBg] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
        style.Colors[ImGuiCol_ChildBg] = ImVec4(0.09250493347644806f, 0.100297249853611f, 0.1158798336982727f, 1.0f);
        style.Colors[ImGuiCol_PopupBg] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
        style.Colors[ImGuiCol_Border] = ImVec4(0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
        style.Colors[ImGuiCol_BorderShadow] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
        style.Colors[ImGuiCol_FrameBg] = ImVec4(0.1120669096708298f, 0.1262156516313553f, 0.1545064449310303f, 1.0f);
        style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
        style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
        style.Colors[ImGuiCol_TitleBg] = ImVec4(0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
        style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
        style.Colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
        style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.09803921729326248f, 0.105882354080677f, 0.1215686276555061f, 1.0f);
        style.Colors[ImGuiCol_ScrollbarBg] = ImVec4(0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
        style.Colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
        style.Colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.1568627506494522f, 0.168627455830574f, 0.1921568661928177f, 1.0f);
        style.Colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
        style.Colors[ImGuiCol_CheckMark] = ImVec4(0.9725490212440491f, 1.0f, 0.4980392158031464f, 1.0f);
        style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.971993625164032f, 1.0f, 0.4980392456054688f, 1.0f);
        style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(1.0f, 0.7953379154205322f, 0.4980392456054688f, 1.0f);
        style.Colors[ImGuiCol_Button] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
        style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.1821731775999069f, 0.1897992044687271f, 0.1974248886108398f, 1.0f);
        style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.1545050293207169f, 0.1545048952102661f, 0.1545064449310303f, 1.0f);
        style.Colors[ImGuiCol_Header] = ImVec4(0.1414651423692703f, 0.1629818230867386f, 0.2060086131095886f, 1.0f);
        style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.1072951927781105f, 0.107295036315918f, 0.1072961091995239f, 1.0f);
        style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
        style.Colors[ImGuiCol_Separator] = ImVec4(0.1293079704046249f, 0.1479243338108063f, 0.1931330561637878f, 1.0f);
        style.Colors[ImGuiCol_SeparatorHovered] = ImVec4(0.1568627506494522f, 0.1843137294054031f, 0.250980406999588f, 1.0f);
        style.Colors[ImGuiCol_SeparatorActive] = ImVec4(0.1568627506494522f, 0.1843137294054031f, 0.250980406999588f, 1.0f);
        style.Colors[ImGuiCol_ResizeGrip] = ImVec4(0.1459212601184845f, 0.1459220051765442f, 0.1459227204322815f, 1.0f);
        style.Colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.9725490212440491f, 1.0f, 0.4980392158031464f, 1.0f);
        style.Colors[ImGuiCol_ResizeGripActive] = ImVec4(0.999999463558197f, 1.0f, 0.9999899864196777f, 1.0f);
        style.Colors[ImGuiCol_Tab] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
        style.Colors[ImGuiCol_TabHovered] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
        style.Colors[ImGuiCol_TabActive] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
        style.Colors[ImGuiCol_TabUnfocused] = ImVec4(0.0784313753247261f, 0.08627451211214066f, 0.1019607856869698f, 1.0f);
        style.Colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.1249424293637276f, 0.2735691666603088f, 0.5708154439926147f, 1.0f);
        style.Colors[ImGuiCol_PlotLines] = ImVec4(0.5215686559677124f, 0.6000000238418579f, 0.7019608020782471f, 1.0f);
        style.Colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.03921568766236305f, 0.9803921580314636f, 0.9803921580314636f, 1.0f);
        style.Colors[ImGuiCol_PlotHistogram] = ImVec4(0.8841201663017273f, 0.7941429018974304f, 0.5615870356559753f, 1.0f);
        style.Colors[ImGuiCol_PlotHistogramHovered] = ImVec4(0.9570815563201904f, 0.9570719599723816f, 0.9570761322975159f, 1.0f);
        style.Colors[ImGuiCol_TableHeaderBg] = ImVec4(0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
        style.Colors[ImGuiCol_TableBorderStrong] = ImVec4(0.0470588244497776f, 0.05490196123719215f, 0.07058823853731155f, 1.0f);
        style.Colors[ImGuiCol_TableBorderLight] = ImVec4(0.0f, 0.0f, 0.0f, 1.0f);
        style.Colors[ImGuiCol_TableRowBg] = ImVec4(0.1176470592617989f, 0.1333333402872086f, 0.1490196138620377f, 1.0f);
        style.Colors[ImGuiCol_TableRowBgAlt] = ImVec4(0.09803921729326248f, 0.105882354080677f, 0.1215686276555061f, 1.0f);
        style.Colors[ImGuiCol_TextSelectedBg] = ImVec4(0.9356134533882141f, 0.9356129765510559f, 0.9356223344802856f, 1.0f);
        style.Colors[ImGuiCol_DragDropTarget] = ImVec4(0.4980392158031464f, 0.5137255191802979f, 1.0f, 1.0f);
        style.Colors[ImGuiCol_NavHighlight] = ImVec4(0.266094446182251f, 0.2890366911888123f, 1.0f, 1.0f);
        style.Colors[ImGuiCol_NavWindowingHighlight] = ImVec4(0.4980392158031464f, 0.5137255191802979f, 1.0f, 1.0f);
        style.Colors[ImGuiCol_NavWindowingDimBg] = ImVec4(0.196078434586525f, 0.1764705926179886f, 0.5450980663299561f, 0.501960813999176f);
        style.Colors[ImGuiCol_ModalWindowDimBg] = ImVec4(0.196078434586525f, 0.1764705926179886f, 0.5450980663299561f, 0.501960813999176f);
    }

    static void Tick()
    {
        if (showMenu)
        {
            c_menu::SetupImGuiStyle();
            ImGui::SetNextWindowSize(ImVec2(600, 400));

            ImGui::Begin("DD Internal [unknowncheats.me]", &showMenu, ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_NoResize);

            if (ImGui::BeginTabBar("MainTabs"))
            {
                if (ImGui::BeginTabItem("Aimbot"))
                {
                    ImGui::Spacing();
                    ImGui::Text("Aimbot Settings [ALL]");
                    ImGui::Spacing();

                    ImGui::Checkbox("Enabled", &s_vars::a_enabled);
                    ImGui::Checkbox("Show FOV", &s_vars::a_fov);
                    ImGui::Checkbox("Zombie Lock ?", &s_vars::a_zombie); ImGui::SameLine(); ImGui::Checkbox("Player Lock ?", &s_vars::a_players);
                    ImGui::SliderFloat("Fov Size", &s_vars::a_fovsize, 0.1f, 350.f);
                    Hotkey("Key to aim", &s_vars::a_bind);
                    

                    ImGui::EndTabItem();
                }
                if (ImGui::BeginTabItem("Player ESP"))
                {
                    ImGui::Spacing();
                    ImGui::Text("ESP Settings [Players]");
                    ImGui::Spacing();

                    ImGui::Checkbox("Show Name", &s_vars::showName);
                    ImGui::Checkbox("Box ESP", &s_vars::espBox);
                    ImGui::Checkbox("Show Health (%)", &s_vars::showHealth);
                    ImGui::Checkbox("Head Dot", &s_vars::headDot);
                    ImGui::Checkbox("Skeletons", &s_vars::skeletons);
                    ImGui::Checkbox("Tracers", &s_vars::tracer);
                    ImGui::Checkbox("Show Distance", &s_vars::showDistance);

                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("Zombie ESP"))
                {
                    ImGui::Spacing();
                    ImGui::Text("ESP Settings [ZOMBIE]");
                    ImGui::Spacing();

                    ImGui::Checkbox("Show Name", &s_vars::showNameZ);
                    ImGui::Checkbox("Box ESP", &s_vars::espBoxZ);
                    ImGui::Checkbox("Show Health (%)", &s_vars::showHealthZ);
                    ImGui::Checkbox("Head Dot", &s_vars::headDotZ);
                    ImGui::Checkbox("Skeletons", &s_vars::skeletonsZ);
                    ImGui::Checkbox("Tracers", &s_vars::tracerZ);
                    ImGui::Checkbox("Show Distance", &s_vars::showDistanceZ);

                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("Loot ESP"))
                {
                    ImGui::Spacing();
                    ImGui::Text("ESP Settings [LOOT]");
                    ImGui::Spacing();

                    ImGui::Checkbox("Show Name", &s_vars::showNameI);
                    ImGui::Checkbox("Box ESP", &s_vars::espBoxI);
                    ImGui::Checkbox("Tracers", &s_vars::tracerI);
                    ImGui::Checkbox("Show Distance", &s_vars::showDistanceI);

                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("Misc"))
                {
                    ImGui::Spacing();
                    ImGui::Text("Misc Settings");
                    ImGui::Spacing();
                    ImGui::Checkbox("Vacuum", &s_vars::vacuum);
                    if (s_vars::vacuum)
                    {
                        ImGui::TextColored(ImVec4(255, 0, 0, 255), "!!! WARRNING !!!");
                        ImGui::TextColored(ImVec4(255, 0, 0, 255), "This all only works in solo mod.\nDon't misuse it online.");
                        Hotkey("Vacuum Loot", & s_vars::vacL);
                        Hotkey("Vacuum Zombie", &s_vars::vacZ);
                    }
                    ImGui::Spacing();
                    ImGui::Checkbox("Speed Hack", &s_vars::speedHack);
                    ImGui::SliderFloat("Speed Hack Value", &c_menu::s_vars::speedHackValue, 5, 35);
                    ImGui::Checkbox("Noclip", &s_vars::noclip);
                    ImGui::Checkbox("Fly", &s_vars::Fly);
                    ImGui::Checkbox("Freeze Zombie", &s_vars::freezeZombie);
                    //ImGui::Checkbox("Inf. Stamina", &s_vars::infStamina);


                    ImGui::EndTabItem();
                }

                if (ImGui::BeginTabItem("Config"))
                {
                    ImGui::Spacing();
                    static char configName[128] = "default.cfg";
                    ImGui::InputText("Config Name", configName, sizeof(configName));

                    ImGui::Spacing();
                    if (ImGui::Button("Save Config", ImVec2(120, 30))) {
                        save(configName);
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Load Config", ImVec2(120, 30))) {
                        load(configName);
                    }
                    ImGui::EndTabItem();
                }

                ImGui::EndTabBar();
            }
            ImGui::End();
        }
    }
};
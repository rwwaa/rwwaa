#include <windows.h>
#include <tchar.h>
#include <memory>
#include <thread>
#include <functional>
#include <array>
#include <dwmapi.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <string>
#include <sstream>

#include "Imgui/imgui.h"

#pragma comment(lib,"d3d11.lib")
#pragma comment(lib,"dwmapi.lib")
#pragma comment(lib,"d3dcompiler") 

using namespace std;

#include <algorithm> // Для std::max
ImFont* Verdana, * DefaultFont;

typedef struct
{
	DWORD R;
	DWORD G;
	DWORD B;
	DWORD A;
}RGBA;

std::string string_To_UTF8(const std::string& str)
{
	int nwLen = ::MultiByteToWideChar(CP_ACP, 0, str.c_str(), -1, NULL, 0);
	wchar_t* pwBuf = new wchar_t[nwLen + 1];
	ZeroMemory(pwBuf, nwLen * 2 + 2);
	::MultiByteToWideChar(CP_ACP, 0, str.c_str(), str.length(), pwBuf, nwLen);
	int nLen = ::WideCharToMultiByte(CP_UTF8, 0, pwBuf, -1, NULL, NULL, NULL, NULL);
	char* pBuf = new char[nLen + 1];
	ZeroMemory(pBuf, nLen + 1);
	::WideCharToMultiByte(CP_UTF8, 0, pwBuf, nwLen, pBuf, nLen, NULL, NULL);
	std::string retStr(pBuf);
	delete[]pwBuf;
	delete[]pBuf;
	pwBuf = NULL;
	pBuf = NULL;
	return retStr;
}

auto DrawLine(const ImVec2& aPoint1, const ImVec2 aPoint2, ImU32 aColor, const FLOAT aLineWidth) -> VOID
{
	auto vList = ImGui::GetForegroundDrawList();
	vList->AddLine(aPoint1, aPoint2, aColor, aLineWidth);
}

void DrawHealthBar(ImDrawList* drawList, SDK::ABaseCharacter* pEntity, int x, int y, int height)
{
    if (!pEntity) return;

    float currentHealth = pEntity->GetHealth();
    float maxHealth = pEntity->GetMaxHealth();

    if (maxHealth <= 0.0f) return;
    currentHealth = std::clamp(currentHealth, 0.0f, maxHealth);

    float healthPercentage = currentHealth / maxHealth;

    float healthSegments = std::ceil(healthPercentage * 10.0f);

    float barWidth = 4.0f;
    float barX = x - 7 - height / 4.0f;
    float barY = y - 1;
    float segmentHeight = height / 10.0f;

    float hue = (12.0f / 360.0f) * (healthSegments - 1);
    ImColor healthColor = ImColor::HSV(hue, 1.0f, 1.0f);

    drawList->AddRectFilled(
        ImVec2(barX, barY),
        ImVec2(barX + barWidth, barY + height + 2),
        IM_COL32(80, 80, 80, 125)
    );

    drawList->AddRect(
        ImVec2(barX, barY),
        ImVec2(barX + barWidth, barY + height + 2),
        IM_COL32(0, 0, 0, 255)
    );

    float filledHeight = segmentHeight * healthSegments + 1;
    drawList->AddRectFilled(
        ImVec2(barX + 1, barY),
        ImVec2(barX + barWidth - 1, barY + filledHeight),
        healthColor
    );

    for (int i = 0; i < 10; i++)
    {
        float lineY = barY + i * segmentHeight;
        drawList->AddLine(
            ImVec2(barX, lineY),
            ImVec2(barX + barWidth, lineY),
            IM_COL32(0, 0, 0, 255)
        );
    }
}

void DrawOutlinedText(
    const std::string& text,
    const ImVec2& pos,
    ImU32 color,
    bool center,
    float distance = 0.0f,
    int lineNumber = 0,
    ImU32 outlineColor = IM_COL32_BLACK,  // Цвет контура
    float outlineThickness = 1.0f         // Толщина контура
)
{
    ImFont* pFont = ImGui::GetFont();
    if (!pFont) return;

    float fontSize = 14.0f;

    if (distance > 100.0f)
    {
        float scale = 1.0f - (distance - 100.0f) / 400.0f;
        scale = (scale > (9.0f / 14.0f)) ? scale : (9.0f / 14.0f);
        fontSize = 14.0f * scale;
    }

    std::stringstream stream(text);
    std::string line;
    float y = 0.0f;
    int index = 0;

    while (std::getline(stream, line))
    {
        ImVec2 textSize = pFont->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, line.c_str());
        float verticalOffset = textSize.y * (index + lineNumber);

        if (outlineThickness > 0.0f)
        {
            for (float x = -outlineThickness; x <= outlineThickness; x += outlineThickness)
            {
                for (float y = -outlineThickness; y <= outlineThickness; y += outlineThickness)
                {
                    if (x == 0.0f && y == 0.0f) continue;

                    ImVec2 outlinePos = center
                        ? ImVec2(pos.x - textSize.x / 2.0f + x, pos.y + verticalOffset + y)
                        : ImVec2(pos.x + x, pos.y + verticalOffset + y);

                    ImGui::GetForegroundDrawList()->AddText(
                        pFont, fontSize,
                        outlinePos,
                        outlineColor,
                        line.c_str()
                    );
                }
            }
        }

        if (center)
        {
            ImGui::GetForegroundDrawList()->AddText(
                pFont, fontSize,
                ImVec2(pos.x - textSize.x / 2.0f, pos.y + verticalOffset),
                color,
                line.c_str()
            );
        }
        else
        {
            ImGui::GetForegroundDrawList()->AddText(
                pFont, fontSize,
                ImVec2(pos.x, pos.y + verticalOffset),
                color,
                line.c_str()
            );
        }

        y = pos.y + textSize.y * (index + 1);
        index++;
    }
}

auto DrawCorneredBox(float X, float Y, float W, float H, const ImU32& color, float thickness, bool outline = true) -> VOID
{
    auto vList = ImGui::GetForegroundDrawList();
    const ImU32 outlineColor = IM_COL32(0, 0, 0, 255);

    float lineW = (W / 5);
    float lineH = (H / 5);

    if (outline)
    {
        vList->AddLine(ImVec2(X - 1, Y - 1), ImVec2(X - 1, Y + lineH - 1), outlineColor, thickness); // top left vertical
        vList->AddLine(ImVec2(X - 1, Y - 1), ImVec2(X + lineW - 1, Y - 1), outlineColor, thickness);  // top left horizontal

        vList->AddLine(ImVec2(X + W - lineW + 1, Y - 1), ImVec2(X + W + 1, Y - 1), outlineColor, thickness); // top right horizontal
        vList->AddLine(ImVec2(X + W + 1, Y - 1), ImVec2(X + W + 1, Y + lineH - 1), outlineColor, thickness);  // top right vertical

        vList->AddLine(ImVec2(X - 1, Y + H - lineH + 1), ImVec2(X - 1, Y + H + 1), outlineColor, thickness); // bottom left vertical
        vList->AddLine(ImVec2(X - 1, Y + H + 1), ImVec2(X + lineW - 1, Y + H + 1), outlineColor, thickness);  // bottom left horizontal

        vList->AddLine(ImVec2(X + W - lineW + 1, Y + H + 1), ImVec2(X + W + 1, Y + H + 1), outlineColor, thickness); // bottom right horizontal
        vList->AddLine(ImVec2(X + W + 1, Y + H - lineH + 1), ImVec2(X + W + 1, Y + H + 1), outlineColor, thickness); // bottom right vertical
    }

    // Основные линии
    vList->AddLine(ImVec2(X, Y), ImVec2(X, Y + lineH), color, thickness); // top left vertical
    vList->AddLine(ImVec2(X, Y), ImVec2(X + lineW, Y), color, thickness);  // top left horizontal

    vList->AddLine(ImVec2(X + W - lineW, Y), ImVec2(X + W, Y), color, thickness); // top right horizontal
    vList->AddLine(ImVec2(X + W, Y), ImVec2(X + W, Y + lineH), color, thickness);  // top right vertical

    vList->AddLine(ImVec2(X, Y + H - lineH), ImVec2(X, Y + H), color, thickness); // bottom left vertical
    vList->AddLine(ImVec2(X, Y + H), ImVec2(X + lineW, Y + H), color, thickness);  // bottom left horizontal

    vList->AddLine(ImVec2(X + W - lineW, Y + H), ImVec2(X + W, Y + H), color, thickness); // bottom right horizontal
    vList->AddLine(ImVec2(X + W, Y + H - lineH), ImVec2(X + W, Y + H), color, thickness); // bottom right vertical
}

auto DrawCircle(const ImVec2& aPoint, const FLOAT aR, ImU32 aColor, const FLOAT aLineWidth) -> VOID
{
	auto vList = ImGui::GetForegroundDrawList();
	vList->AddCircle(aPoint, aR, aColor, 120, aLineWidth);
}
auto DrawCircle(float x, float y, float radius, ImVec4 color, int segments) -> VOID
{
	auto vList = ImGui::GetForegroundDrawList();
	vList->AddCircle(ImVec2(x, y), radius, ImGui::ColorConvertFloat4ToU32(color), segments);
}

auto DrawFilledCircle(const ImVec2& aPoint, const FLOAT aR, ImU32 aColor) -> VOID
{
	auto vList = ImGui::GetForegroundDrawList();
	vList->AddCircleFilled(aPoint, aR, aColor, 120);
}
auto DrawFilledCircle(float x, float y, float radius, ImVec4 color, int segments) -> VOID
{
	auto vList = ImGui::GetForegroundDrawList();
	vList->AddCircleFilled(ImVec2(x, y), radius, ImGui::ColorConvertFloat4ToU32(color), segments);
}
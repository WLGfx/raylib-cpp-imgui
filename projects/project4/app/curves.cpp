#include "curves.hpp"
#include <imgui.h>

#include <cmath>

namespace wl
{
std::vector<CurveTexture> curve_textures;

CurveTexture::CurveTexture(CurveType t, int width, int height)
    : type(t)
{
    // Generate the curve texture based on the curve type
    Image image = GenImageColor(width, height, BLANK);
    for (int x = 0; x < width; ++x)
    {
        if ((int)type < 8)
        {
            float normalizedX = static_cast<float>(x) / (width - 1);
            float yValue = 0.0f;
            switch (type)
            {
            case CurveType::CURVE_01:
                yValue = curve_01(normalizedX * 2.0f - 1.0f, 1.0f);
                break;
            case CurveType::CURVE_02:
                yValue = curve_02(normalizedX * 2.0f - 1.0f, 1.0f);
                break;
            case CurveType::CURVE_03:
                yValue = curve_03(normalizedX * 2.0f - 1.0f, 1.0f);
                break;
            case CurveType::CURVE_04:
                yValue = curve_04(normalizedX * 2.0f - 1.0f, 1.0f);
                break;
            case CurveType::CURVE_05:
                yValue = curve_05(normalizedX * 2.0f - 1.0f, 1.0f);
                break;
            case CurveType::CURVE_06:
                yValue = curve_06(normalizedX * 2.0f - 1.0f, 1.0f);
                break;
            case CurveType::CURVE_07:
                yValue = curve_07(normalizedX * 2.0f - 1.0f, 1.0f);
                break;
            default:
                break;
            }
            int y = static_cast<int>((1.0f - yValue) * (height - 1));
            ImageDrawPixel(&image, x, y, WHITE);
        }
        else {
            // handle easing functions
            float normalizedX = static_cast<float>(x) / (width - 1);
            float yValue = 0.0f;
            switch (type)
            {
            case CurveType::EASE_IN_SINE:
                yValue = easeInSine(normalizedX);
                break;
            case CurveType::EASE_OUT_SINE:
                yValue = easeOutSine(normalizedX);
                break;
            case CurveType::EASE_IN_OUT_SINE:
                yValue = easeInOutSine(normalizedX);
                break;
            case CurveType::EASE_IN_QUAD:
                yValue = easeInQuad(normalizedX);
                break;
            case CurveType::EASE_OUT_QUAD:
                yValue = easeOutQuad(normalizedX);
                break;
            case CurveType::EASE_IN_OUT_QUAD:
                yValue = easeInOutQuad(normalizedX);
                break;
            case CurveType::EASE_IN_CUBIC:
                yValue = easeInCubic(normalizedX);
                break;
            case CurveType::EASE_OUT_CUBIC:
                yValue = easeOutCubic(normalizedX);
                break;
            case CurveType::EASE_IN_OUT_CUBIC:
                yValue = easeInOutCubic(normalizedX);
                break;
            case CurveType::EASE_IN_QUART:
                yValue = easeInQuart(normalizedX);
                break;
            case CurveType::EASE_OUT_QUART:
                yValue = easeOutQuart(normalizedX);
                break;
            case CurveType::EASE_IN_OUT_QUART:
                yValue = easeInOutQuart(normalizedX);
                break;
            case CurveType::EASE_IN_QUINT:
                yValue = easeInQuint(normalizedX);
                break;
            case CurveType::EASE_OUT_QUINT:
                yValue = easeOutQuint(normalizedX);
                break;
            case CurveType::EASE_IN_OUT_QUINT:
                yValue = easeInOutQuint(normalizedX);
                break;
            case CurveType::EASE_IN_EXPO:
                yValue = easeInExpo(normalizedX);
                break;
            case CurveType::EASE_OUT_EXPO:
                yValue = easeOutExpo(normalizedX);
                break;
            case CurveType::EASE_IN_OUT_EXPO:
                yValue = easeInOutExpo(normalizedX);
                break;
            case CurveType::EASE_IN_CIRC:
                yValue = easeInCirc(normalizedX);
                break;
            case CurveType::EASE_OUT_CIRC:
                yValue = easeOutCirc(normalizedX);
                break;
            case CurveType::EASE_IN_OUT_CIRC:
                yValue = easeInOutCirc(normalizedX);
                break;
            case CurveType::EASE_IN_BACK:
                yValue = easeInBack(normalizedX);
                break;
            case CurveType::EASE_OUT_BACK:
                yValue = easeOutBack(normalizedX);
                break;
            case CurveType::EASE_IN_OUT_BACK:
                yValue = easeInOutBack(normalizedX);
                break;
            case CurveType::EASE_IN_ELASTIC:
                yValue = easeInElastic(normalizedX);
                break;
            case CurveType::EASE_OUT_ELASTIC:
                yValue = easeOutElastic(normalizedX);
                break;
            case CurveType::EASE_IN_OUT_ELASTIC:
                yValue = easeInOutElastic(normalizedX);
                break;
            case CurveType::EASE_IN_BOUNCE:
                yValue = easeInBounce(normalizedX);
                break;
            case CurveType::EASE_OUT_BOUNCE:
                yValue = easeOutBounce(normalizedX);
                break;
            case CurveType::EASE_IN_OUT_BOUNCE:
                yValue = easeInOutBounce(normalizedX);
                break;
            default:
                break;
            }
            int y = static_cast<int>((1.0f - yValue) * (height - 1));
            ImageDrawPixel(&image, x, y, WHITE);
        }
    }
    texture = LoadTextureFromImage(image);
    UnloadImage(image);
}

// destructor
CurveTexture::~CurveTexture()
{
    UnloadTexture(texture);
}

void GenerateCurveTextures(int width, int height)
{
    curve_textures.clear();
    curve_textures.reserve((int)CurveType::COUNT);
    for (int i = 0; i < (int)CurveType::COUNT; ++i)
    {
        curve_textures.emplace_back(static_cast<CurveType>(i), width, height);
    }
}

void DrawCurveTexture(CurveType type, int x, int y)
{
    for (const auto& curveTexture : curve_textures)
    {
        if (curveTexture.type == type)
        {
            DrawTexture(curveTexture.texture, x, y, WHITE);
            break;
        }
    }
}

// Draw a UI element to select a curve type with text labels next to the texture previews
void DrawCurveUIType(CurveType& type, const char* label, int x, int y, int width, int height)
{
    ImGui::BeginGroup();
    for (int i = 0; i < (int)CurveType::COUNT; ++i)
    {
        CurveType currentType = static_cast<CurveType>(i);
        ImGui::PushID(i);
        if (ImGui::Selectable(curve_names[i], type == currentType, 0, ImVec2(width, height)))
        {
            type = currentType;
        }
        DrawCurveTexture(currentType, ImGui::GetItemRectMin().x, ImGui::GetItemRectMin().y);
        ImGui::PopID();
    }
    ImGui::EndGroup();
}

/*
    Curve functions (advanced)
*/

// input -1 > x < 1 , y > 0
float curve_01(float x, float y)
{
    return 1.0f - pow(fabs(x), y);
}

float curve_02(float x, float y)
{
    return pow(cos(PI * x / 2.0f), y);
}

float curve_03(float x, float y)
{
    return 1.0f - pow(fabs(sin(PI * x / 2.0f)), y);
}

float curve_04(float x, float y)
{
    return pow(fmin(cos(PI * x / 2.0f), 1.0 - fabs(x)), y);
}

float curve_05(float x, float y)
{
    return 1.0f - pow(fmax(0.0f, fabs(x) * 2.0f - 1.0f), y);
}

float curve_06(float x, float y)
{
    return pow(sin(PI * x / 2.0f), y);
}

float curve_07(float x, float y)
{
    return 1.0f - pow(cos(PI * x / 2.0f), y);
}

// Easing functions

// input 0 > x < 1
float easeInSine(float x)
{
    return 1.0f - cos((x * PI) / 2.0f);
}

float easeOutSine(float x)
{
    return sin((x * PI) / 2.0f);
}

float easeInOutSine(float x)
{
    return -(cos(PI * x) - 1.0f) / 2.0f;
}

float easeInQuad(float x)
{
    return x * x;
}

float easeOutQuad(float x)
{
    return 1.0f - (1.0f - x) * (1.0f - x);
}

float easeInOutQuad(float x)
{
    return x < 0.5f ? 2.0f * x * x : 1.0f - pow(-2.0f * x + 2.0f, 2.0f) / 2.0f;
}

float easeInCubic(float x)
{
    return x * x * x;
}

float easeOutCubic(float x)
{
    return 1.0f - pow(1.0f - x, 3.0f);
}

float easeInOutCubic(float x)
{
    return x < 0.5f ? 4.0f * x * x * x : 1.0f - pow(-2.0f * x + 2.0f, 3.0f) / 2.0f;
}

float easeInQuart(float x)
{
    return x * x * x * x;
}

float easeOutQuart(float x)
{
    return 1.0f - pow(1.0f - x, 4.0f);
}

float easeInOutQuart(float x)
{
    return x < 0.5f ? 8.0f * x * x * x * x : 1.0f - pow(-2.0f * x + 2.0f, 4.0f) / 2.0f;
}

float easeInQuint(float x)
{
    return x * x * x * x * x;
}

float easeOutQuint(float x)
{
    return 1.0f - pow(1.0f - x, 5.0f);
}

float easeInOutQuint(float x)
{
    return x < 0.5f ? 16.0f * x * x * x * x * x : 1.0f - pow(-2.0f * x + 2.0f, 5.0f) / 2.0f;
}

float easeInExpo(float x)
{
    return x <= 0.0f ? 0.0f : pow(2.0f, 10.0f * x - 10.0f);
}

float easeOutExpo(float x)
{
    return x >= 1.0f ? 1.0f : 1.0f - pow(2.0f, -10.0f * x);
}

float easeInOutExpo(float x)
{
    if (x <= 0.0f || x >= 1.0f)
        return x;
    if (x < 0.5f)
        return pow(2.0f, 20.0f * x - 10.0f) / 2.0f;
    return (2.0f - pow(2.0f, -20.0f * x + 10.0f)) / 2.0f;
}

float easeInCirc(float x)
{
    return 1.0f - sqrt(1.0f - x * x);
}

float easeOutCirc(float x)
{
    return sqrt((2.0f - x) * x);
}

float easeInOutCirc(float x)
{
    return x < 0.5f ? (1.0f - sqrt(1.0f - 4.0f * x * x)) / 2.0f : (sqrt(-2.0f * x * x + 4.0f * x - 1.0f) + 1.0f) / 2.0f;
}

float easeInBack(float x)
{
    return 2.70158f * x * x * x - 1.70158f * x * x;
}

float easeOutBack(float x)
{
    return 1.0f + 2.70158f * pow(x - 1.0f, 3.0f) + 1.70158f * pow(x - 1.0f, 2.0f);
}

float easeInOutBack(float x)
{
    return x < 0.5f ? (pow(2.0f * x, 2.0f) * (7.189819f * x - 2.594909f)) / 2.0f : (pow(2.0f * x - 2.0f, 2.0f) * (7.189819f * x - 4.594909f) + 2.0f) / 2.0f;
}

float easeInElastic(float x)
{
    if (x <= 0.0f || x >= 1.0f)
        return x;
    float c4 = (2.0f * PI) / 3.0f;
    return -pow(2.0f, 10.0f * x - 10.0f) * sin((x * 10.0f - 10.75f) * c4);
}

float easeOutElastic(float x)
{
    if (x <= 0.0f || x >= 1.0f)
        return x;
    float c4 = (2.0f * PI) / 3.0f;
    return pow(2.0f, -10.0f * x) * sin((x * 10.0f - 0.75f) * c4) + 1.0f;
}

float easeInOutElastic(float x)
{
    if (x <= 0.0f || x >= 1.0f)
        return x;
    float c5 = (2.0f * PI) / 4.5f;
    if (x < 0.5f)
        return -(pow(2.0f, 20.0f * x - 10.0f) * sin((20.0f * x - 11.125f) * c5)) / 2.0f;
    return (pow(2.0f, -20.0f * x + 10.0f) * sin((20.0f * x - 11.125f) * c5)) / 2.0f + 1.0f;
}

float easeOutBounce(float x)
{
    float n1 = 7.5625f;
    float d1 = 2.75f;

    if (x < 1.0f / d1)
    {
        return n1 * x * x;
    }
    else if (x < 2.0f / d1)
    {
        return n1 * (x - 1.5f / d1) * (x - 1.5f / d1) + 0.75f;
    }
    else if (x < 2.5f / d1)
    {
        return n1 * (x - 2.25f / d1) * (x - 2.25f / d1) + 0.9375f;
    }
    else
    {
        return n1 * (x - 2.625f / d1) * (x - 2.625f / d1) + 0.984375f;
    }
}

float easeInOutBounce(float x)
{
    if (x < 0.5f)
    {
        return (1.0f - easeOutBounce(1.0f - 2.0f * x)) / 2.0f;
    }
    else
    {
        return (1.0f + easeOutBounce(2.0f * x - 1.0f)) / 2.0f;
    }
}

float easeInBounce(float x)
{
    return 1.0f - easeOutBounce(1.0f - x);
}

/*
    All the functions that use sqrt():

        easInCirc, easOutCirc, easInOutCirc

*/

const char* curve_names[38] = {
    "None",

    "Curve 01",
    "Curve 02",
    "Curve 03",
    "Curve 04",
    "Curve 05",
    "Curve 06",
    "Curve 07",

    "Ease In Sine",
    "Ease Out Sine",
    "Ease In Out Sine",

    "Ease In Quad",
    "Ease Out Quad",
    "Ease In Out Quad",

    "Ease In Cubic",
    "Ease Out Cubic",
    "Ease In Out Cubic",

    "Ease In Quart",
    "Ease Out Quart",
    "Ease In Out Quart",

    "Ease In Quint",
    "Ease Out Quint",
    "Ease In Out Quint",

    "Ease In Expo",
    "Ease Out Expo",
    "Ease In Out Expo",

    "Ease In Circ",
    "Ease Out Circ",
    "Ease In Out Circ",

    "Ease In Back",
    "Ease Out Back",
    "Ease In Out Back",

    "Ease In Elastic",
    "Ease Out Elastic",
    "Ease In Out Elastic",

    "Ease In Bounce",
    "Ease Out Bounce",
    "Ease In Out Bounce"
};
}
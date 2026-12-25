#ifndef CURVES_HPP
#define CURVES_HPP

#include <raylib.h>

#include <vector>

namespace wl
{
#define PI 3.14159265358979323846f

enum class CurveType : unsigned char
{
    NONE = 0,

    // output values between 0 and 1

    CURVE_01, // 7 variations 0.5 to 3.5 (steps of 0.5)
    CURVE_02, // input values -1 to 1
    CURVE_03,
    CURVE_04,
    CURVE_05,
    CURVE_06,
    CURVE_07,

    EASE_IN_SINE, // input values 0 to 1
    EASE_OUT_SINE,
    EASE_IN_OUT_SINE,
    EASE_IN_QUAD,
    EASE_OUT_QUAD,
    EASE_IN_OUT_QUAD,
    EASE_IN_CUBIC,
    EASE_OUT_CUBIC,
    EASE_IN_OUT_CUBIC,
    EASE_IN_QUART,
    EASE_OUT_QUART,
    EASE_IN_OUT_QUART,
    EASE_IN_QUINT,
    EASE_OUT_QUINT,
    EASE_IN_OUT_QUINT,
    EASE_IN_EXPO,
    EASE_OUT_EXPO,
    EASE_IN_OUT_EXPO,
    EASE_IN_CIRC,
    EASE_OUT_CIRC,
    EASE_IN_OUT_CIRC,
    EASE_IN_BACK,
    EASE_OUT_BACK,
    EASE_IN_OUT_BACK,
    EASE_IN_ELASTIC,
    EASE_OUT_ELASTIC,
    EASE_IN_OUT_ELASTIC,
    EASE_IN_BOUNCE,
    EASE_OUT_BOUNCE,
    EASE_IN_OUT_BOUNCE,

    COUNT
};

// input -1 > x < 1 , y > 0

float curve_01(float x, float y);
float curve_02(float x, float y);
float curve_03(float x, float y);
float curve_04(float x, float y);
float curve_05(float x, float y);
float curve_06(float x, float y);
float curve_07(float x, float y);

// 10 easing functions with 3 variations (in, out, in-out) (input 0 to 1)

float easeInSine(float x);
float easeOutSine(float x);
float easeInOutSine(float x);

float easeInQuad(float x);
float easeOutQuad(float x);
float easeInOutQuad(float x);

float easeInCubic(float x);
float easeOutCubic(float x);
float easeInOutCubic(float x);

float easeInQuart(float x);
float easeOutQuart(float x);
float easeInOutQuart(float x);

float easeInQuint(float x);
float easeOutQuint(float x);
float easeInOutQuint(float x);

float easeInExpo(float x);
float easeOutExpo(float x);
float easeInOutExpo(float x);

float easeInCirc(float x);
float easeOutCirc(float x);
float easeInOutCirc(float x);

float easeInBack(float x);
float easeOutBack(float x);
float easeInOutBack(float x);

float easeInElastic(float x);
float easeOutElastic(float x);
float easeInOutElastic(float x);

float easeInBounce(float x);
float easeOutBounce(float x);
float easeInOutBounce(float x);

struct CurveTexture
{
    CurveType type;
    Texture2D texture;
    CurveTexture(CurveType t, int width, int height);
    ~CurveTexture();
};

extern std::vector<CurveTexture> curve_textures;

void GenerateCurveTextures(int width, int height);
void DrawCurveTexture(CurveType type, int x, int y);
void DrawCurveUIType(CurveType& type, const char* label, int x, int y, int width, int height);

extern const char* curve_names[38];

} // namespace wl

#endif // CURVES_HPP
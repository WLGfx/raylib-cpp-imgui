#include "App.h"
#include <imgui.h>

namespace wl {

void App::Defaults::init()
{
    cleanup();
    for (auto& img : preview) {
        img = GenImageColor(preview_size, preview_size, BLACK);
        textures[&img - preview] = LoadTextureFromImage(img);
    }
}

void App::Defaults::cleanup()
{
    for (auto& img : preview) {
        if (IsImageValid(img)) {
            UnloadImage(img);
            img.data = nullptr;
        }
    }
    for (auto& tex : textures) {
        if (IsTextureValid(tex)) {
            UnloadTexture(tex);
            tex.id = 0;
        }
    }
}


void App::Defaults::draw_image_curve(Image &img, CurveInfo &info)
{
    ImageDrawRectangle(&img, 0, 0, preview_size, preview_size, BLACK);
    for (int x = 0; x < preview_size; x++) {
        float t = 2.0f / preview_size * x - 1.0f;
        float value = 0;
        switch (info.type) {
            case CurveType::CURVE_01:
                value = curve_01(t, info.scale);
                break;
            case CurveType::CURVE_02:
                value = curve_02(t, info.scale);
                break;
            case CurveType::CURVE_03:
                value = curve_03(t, info.scale);
                break;
            case CurveType::CURVE_04:
                value = curve_04(t, info.scale);
                break;
            case CurveType::CURVE_05:
                value = curve_05(t, info.scale);
                break;
            case CurveType::CURVE_06:
                value = curve_06(t, info.scale);
                break;
            case CurveType::CURVE_07:
                value = curve_07(t, info.scale);
                break;

            default:
                break;
        }
        int y = (int)(value * preview_size);
        ImageDrawLine(&img, x, preview_size, x, preview_size - y, WHITE);
    }
}

// TODO: fix this bit for later
void App::Defaults::draw_image_ease(Image &img, CurveInfo &info)
{
    ImageDrawRectangle(&img, 0, 0, preview_size, preview_size, BLACK);
    for (int x = 0; x < preview_size; x++) {
        float t = (float)x / preview_size;
        float value = 0;
        switch (info.type) {
            case CurveType::EASE_IN_SINE:
                value = easeInSine(t);
                break;
            case CurveType::EASE_OUT_SINE:
                value = easeOutSine(t);
                break;
            case CurveType::EASE_IN_OUT_SINE:
                value = easeInOutSine(t);
                break;
            case CurveType::EASE_IN_QUAD:
                value = easeInQuad(t);
                break;
            case CurveType::EASE_OUT_QUAD:
                value = easeOutQuad(t);
                break;
            case CurveType::EASE_IN_OUT_QUAD:
                value = easeInOutQuad(t);
                break;
            case CurveType::EASE_IN_CUBIC:
                value = easeInCubic(t);
                break;
            case CurveType::EASE_OUT_CUBIC:
                value = easeOutCubic(t);
                break;
            case CurveType::EASE_IN_OUT_CUBIC:
                value = easeInOutCubic(t);
                break;
            case CurveType::EASE_IN_QUART:
                value = easeInQuart(t);
                break;
            case CurveType::EASE_OUT_QUART:
                value = easeOutQuart(t);
                break;
            case CurveType::EASE_IN_OUT_QUART:
                value = easeInOutQuart(t);
                break;
            case CurveType::EASE_IN_QUINT:
                value = easeInQuint(t);
                break;
            case CurveType::EASE_OUT_QUINT:
                value = easeOutQuint(t);
                break;
            case CurveType::EASE_IN_OUT_QUINT:
                value = easeInOutQuint(t);
                break;
            case CurveType::EASE_IN_EXPO:
                value = easeInExpo(t);
                break;
            case CurveType::EASE_OUT_EXPO:
                value = easeOutExpo(t);
                break;
            case CurveType::EASE_IN_OUT_EXPO:
                value = easeInOutExpo(t);
                break;
            case CurveType::EASE_IN_CIRC:
                value = easeInCirc(t);
                break;
            case CurveType::EASE_OUT_CIRC:
                value = easeOutCirc(t);
                break;
            case CurveType::EASE_IN_OUT_CIRC:
                value = easeInOutCirc(t);
                break;
            case CurveType::EASE_IN_BACK:
                value = easeInBack(t);
                break;
            case CurveType::EASE_OUT_BACK:
                value = easeOutBack(t);
                break;
            case CurveType::EASE_IN_OUT_BACK:
                value = easeInOutBack(t);
                break;
            case CurveType::EASE_IN_ELASTIC:
                value = easeInElastic(t);
                break;
            case CurveType::EASE_OUT_ELASTIC:
                value = easeOutElastic(t);
                break;
            case CurveType::EASE_IN_OUT_ELASTIC:
                value = easeInOutElastic(t);
                break;
            case CurveType::EASE_IN_BOUNCE:
                value = easeInBounce(t);
                break;
            case CurveType::EASE_OUT_BOUNCE:
                value = easeOutBounce(t);
                break;
            case CurveType::EASE_IN_OUT_BOUNCE:
                value = easeInOutBounce(t);
                break;

            default:
                break;
        }
        int y = (int)((value + 1.0f) * preview_size / 2.0f);
        ImageDrawLine(&img, x, preview_size, x, preview_size - y, WHITE);
    }
}

void App::Defaults::_ui_show_curve_previews(MapInfo &map)
{
    if (!show_preview) return;
    
    if (previews_dirty)
    {
        if (map.curve.x.type <= CurveType::CURVE_07) draw_image_curve(preview[0], map.curve.x);
        else draw_image_ease(preview[0], map.curve.x);
        if (map.curve.y.type <= CurveType::CURVE_07) draw_image_curve(preview[1], map.curve.y);
        else draw_image_ease(preview[1], map.curve.y);
        if (map.curve.z.type <= CurveType::CURVE_07) draw_image_curve(preview[2], map.curve.z);
        else draw_image_ease(preview[2], map.curve.z);
        
        // Update textures
        textures[0] = LoadTextureFromImage(preview[0]);
        textures[1] = LoadTextureFromImage(preview[1]);
        textures[2] = LoadTextureFromImage(preview[2]);
        
        previews_dirty = false;
    }
    
    ImGui::Begin("Curve Previews");
    ImGui::Image((ImTextureID)textures[0].id, ImVec2(preview_size, preview_size));
    ImGui::Image((ImTextureID)textures[1].id, ImVec2(preview_size, preview_size));
    ImGui::Image((ImTextureID)textures[2].id, ImVec2(preview_size, preview_size));
    ImGui::End();
}

}
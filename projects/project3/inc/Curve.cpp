#include "App.h"

#include <cmath>
#include <imgui.h>

namespace wl
{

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
        
        ImGui::Begin("Curve Previews",NULL, ImGuiWindowFlags_AlwaysAutoResize);
        
        ImGui::Image((ImTextureID)textures[0].id, ImVec2(preview_size, preview_size));
        ImGui::SameLine();
        ImGui::Image((ImTextureID)textures[1].id, ImVec2(preview_size, preview_size));
        ImGui::SameLine();
        ImGui::Image((ImTextureID)textures[2].id, ImVec2(preview_size, preview_size));
        
        ImGui::End();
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

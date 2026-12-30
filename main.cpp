#define ImTextureID ImU64
#include <imgui.h>
#include <reshade.hpp>
#include <cstring>

using namespace reshade::api;

static const char *const FX = "ElJefeStefanosVisuals.fx";

struct Slider { const char *uniform, *label; float min, max, def; };
static const Slider sliders[] = {
    { "Dehaze",     "Reducere ceata",      0.0f, 1.0f, 0.35f },
    { "ShadowLift", "Umbre mai deschise",  0.0f, 1.0f, 0.45f },
    { "Contrast",   "Contrast",            0.8f, 1.3f, 1.05f },
    { "Saturation", "Saturatie",           0.0f, 2.0f, 1.10f },
    { "Sharpness",  "Claritate",           0.0f, 1.0f, 0.30f },
};

static void draw_menu(effect_runtime *runtime)
{
    const ImVec4 black(0.04f, 0.02f, 0.02f, 1.0f), dark(0.16f, 0.03f, 0.05f, 1.0f);
    const ImVec4 red(0.88f, 0.11f, 0.18f, 1.0f), white(1.0f, 1.0f, 1.0f, 1.0f);

    ImGui::PushStyleColor(ImGuiCol_ChildBg, black);
    ImGui::PushStyleColor(ImGuiCol_Border, red);
    ImGui::PushStyleColor(ImGuiCol_Text, white);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, dark);
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, dark);
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, dark);
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, red);
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, white);
    ImGui::PushStyleColor(ImGuiCol_CheckMark, red);
    ImGui::PushStyleColor(ImGuiCol_Button, dark);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, red);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, red);

    if (ImGui::BeginChild("eljefe", ImVec2(0, 340), true))
    {
        ImGui::TextColored(red, "EL JEFE STEFANOS VISUALS");
        ImGui::Separator();
        ImGui::Spacing();

        effect_technique technique = { 0 };
        runtime->enumerate_techniques(FX, [&](effect_runtime *, effect_technique t) { technique = t; });

        if (technique.handle == 0)
        {
            ImGui::TextWrapped("Nu gasesc %s. Pune-l in reshade-shaders\\Shaders si apasa Reload.", FX);
        }
        else
        {
            bool changed = false;
            bool enabled = runtime->get_technique_state(technique);
            if (ImGui::Checkbox("Activat", &enabled))
            {
                runtime->set_technique_state(technique, enabled);
                changed = true;
            }
            ImGui::Spacing();

            const bool reset = ImGui::Button("Resetare");

            runtime->enumerate_uniform_variables(FX, [&](effect_runtime *, effect_uniform_variable var) {
                char name[64] = "";
                runtime->get_uniform_variable_name(var, name);
                for (const Slider &s : sliders)
                {
                    if (std::strcmp(name, s.uniform) != 0)
                        continue;
                    float value = s.def;
                    runtime->get_uniform_value_float(var, &value, 1);
                    bool edited = ImGui::SliderFloat(s.label, &value, s.min, s.max, "%.2f");
                    if (reset) { value = s.def; edited = true; }
                    if (edited)
                    {
                        runtime->set_uniform_value_float(var, &value, 1);
                        changed = true;
                    }
                }
            });

            if (changed)
                runtime->save_current_preset();
        }
    }
    ImGui::EndChild();
    ImGui::PopStyleColor(12);
}

extern "C" __declspec(dllexport) const char *NAME = "El Jefe Stefanos Visuals";
extern "C" __declspec(dllexport) const char *DESCRIPTION = "Meniu pentru efectul El Jefe Stefanos Visuals.";

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        if (!reshade::register_addon(module))
            return FALSE;
        reshade::register_overlay("El Jefe Stefanos Visuals", draw_menu);
    }
    else if (reason == DLL_PROCESS_DETACH)
    {
        reshade::unregister_addon(module);
    }
    return TRUE;
}

#include "WindowPatterns.h"

#include "Patterns.h"
#include "LightGroupDatas.h"
#include "Globals.h"
#include "Localization.h"

#include <map>

static std::map<std::string, bool> selected; // id do pattern -> marcado

static void LoadOptions(LightGroup* lightGroup)
{
    selected.clear();
    for (auto pattern : Patterns::GetCompatiblePatterns(lightGroup->points.size()))
    {
        auto it = lightGroup->patterns.find(pattern->id);
        selected[pattern->id] = it != lightGroup->patterns.end() && it->second;
    }
}

static void ApplyOptions(LightGroup* lightGroup)
{
    lightGroup->Update();

    for (auto& option : selected) lightGroup->patterns[option.first] = option.second;

    LightGroupDatas::DeleteLightGroupRerefences(lightGroup);

    auto vehicle = Globals::GetPlayerVehicle();
    if (vehicle)
    {
        vehicle->Update(0);
        vehicle->SetGiroflexEnabled(true);
    }
}

static void CreateSelectPatterns(Window* parent, LightGroup* lightGroup)
{
    auto window = Menu::AddWindow("select_patterns", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window, lightGroup]()
    {
        ApplyOptions(lightGroup);
        window->GoToPrevWindow();
    };

    for (auto& option : selected) window->AddCheckbox("", &option.second)->customText = option.first;
}

void WindowPatterns::Create(Window* parent, LightGroup* lightGroup)
{
    auto window = Menu::AddWindow("patterns", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]() { window->GoToPrevWindow(); };

    LoadOptions(lightGroup);

    auto selectPatterns = window->AddButton("select_patterns");
    selectPatterns->getText = []() { return "> " + Localization::Get("select_patterns"); };
    selectPatterns->onClick = [window, lightGroup]() { CreateSelectPatterns(window, lightGroup); };

    auto itemInfo = window->AddText("");
    itemInfo->getText = []() {
        int count = 0;
        for (auto& option : selected) count += option.second ? 1 : 0;
        return Localization::Get("selected_patterns", count, (int)selected.size());
    };
}

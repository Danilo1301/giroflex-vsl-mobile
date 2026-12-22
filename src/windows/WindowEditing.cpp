#include "WindowEditing.h"

#include "WindowMain.h"

#include "../Input.h"

bool WindowEditing::FreezeLights = false;
bool WindowEditing::ShowCurrentEditingLightGroup = false;
float WindowEditing::MoveLightsSpeed = 1.0f;
LightGroup* WindowEditing::LightGroupToShow = NULL;

void WindowEditing::Create(Window* parent, LightGroup* lightGroup)
{
    LightGroupToShow = lightGroup;

    //auto modelId = WindowMain::m_ModelId;

    auto window = Menu::AddWindow("edit_options", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    window->AddCheckbox("freeze_lights", &FreezeLights);
    window->AddCheckbox("show_only_this", &ShowCurrentEditingLightGroup);
    window->AddFloatRange("move_speed", &MoveLightsSpeed, 0.0f, 2.0f, 0.01f);
}
#include "WindowPointLight.h"

void WindowPointLight::Create(Window* parent, LightGroup* lightGroup)
{
    auto window = Menu::AddWindow("reflection", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    window->AddCheckbox("reflection", &lightGroup->renderPointLight);

    window->AddFloatRange("reflection_distance", &lightGroup->pointLightDistance, 0.0f, 100.0f, 0.2f);

    window->AddFloatRange("reflection_intensity", &lightGroup->pointLightIntensity, 0.0f, 1.0f, 0.01f);
}
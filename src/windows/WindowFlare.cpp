#include "WindowFlare.h"

void WindowFlare::Create(Window* parent, LightGroup* lightGroup)
{
    auto window = Menu::AddWindow("flare", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    window->AddCheckbox("flare", &lightGroup->useFlare);

    window->AddFloatRange("flare_distance", &lightGroup->flareDistance, 10.0f, 1000.0f, 0.2f);

    window->AddFloatRange("flare_intensity", &lightGroup->flareIntensity, 0, 1, 0.01f);

    auto flareTexture = window->AddIntRange("texture", &lightGroup->flareTexture, 1, 2, 1);
    flareTexture->holdToChange = false;
}
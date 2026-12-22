#include "WindowLed.h"

void WindowLed::Create(Window* parent, LightGroup* lightGroup)
{
    auto window = Menu::AddWindow("leds", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    window->AddCheckbox("enable_siren_leds", &lightGroup->useLightbarLEDs);

    auto lightbarLEDStartIndex = window->AddIntRange("lightbar_led_id", &lightGroup->lightbarLEDStartIndex, 1, 10000, 1);
    lightbarLEDStartIndex->holdToChange = false;
    
    window->AddCheckbox("enable_normal_leds", &lightGroup->useNormalLEDs);

    auto normalLEDStartIndex = window->AddIntRange("normal_led_id", &lightGroup->normalLEDStartIndex, 1, 10000, 1);
    normalLEDStartIndex->holdToChange = false;

    auto color = window->AddButton("led_edit_color");
    color->onClick = [lightGroup, window]() {
        CreateColor(window, lightGroup);
    };
}

void WindowLed::CreateColor(Window* parent, LightGroup* lightGroup)
{
    auto window = Menu::AddWindow("leds", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    auto colorEnabled1 = window->AddButton("color1");
    colorEnabled1->AddColorIndicator(&lightGroup->ledColor1Enabled);
    colorEnabled1->onClick = [lightGroup, window]() {
        Menu::AddColorMenu(window, &lightGroup->ledColor1Enabled);
    };

    auto colorEnabled2 = window->AddButton("color2");
    colorEnabled2->AddColorIndicator(&lightGroup->ledColor2Enabled);
    colorEnabled2->onClick = [lightGroup, window]() {
        Menu::AddColorMenu(window, &lightGroup->ledColor2Enabled);
    };

    auto colorEnabled3 = window->AddButton("color3");
    colorEnabled3->AddColorIndicator(&lightGroup->ledColor3Enabled);
    colorEnabled3->onClick = [lightGroup, window]() {
        Menu::AddColorMenu(window, &lightGroup->ledColor3Enabled);
    };

    auto colorDisabled = window->AddButton("color_off");
    colorDisabled->AddColorIndicator(&lightGroup->ledColorDisabled);
    colorDisabled->onClick = [lightGroup, window]() {
        Menu::AddColorMenu(window, &lightGroup->ledColorDisabled);
    };
}


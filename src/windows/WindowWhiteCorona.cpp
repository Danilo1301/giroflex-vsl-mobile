#include "WindowWhiteCorona.h"

#include "WindowMain.h"

#include "../Input.h"

void WindowWhiteCorona::Create(Window* parent, LightGroup* lightGroup)
{
    auto window = Menu::AddWindow("white_inside", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    window->AddCheckbox("white_inside", &lightGroup->useSmallWhiteCorona);

    window->AddFloatRange("size", &lightGroup->smallWhiteCoronaScale, 0.0f, 3.0f, 0.005f);

    auto coronaType = window->AddIntRange("texture", &lightGroup->smallWhiteCoronaTexture, 0, 9, 1);
    coronaType->holdToChange = false;

    auto button_color = window->AddButton("color");
    button_color->AddColorIndicator(&lightGroup->smallWhiteCoronaColor);
    button_color->onClick = [lightGroup, window]() {
        Menu::AddColorMenu(window, &lightGroup->smallWhiteCoronaColor);
    };
}
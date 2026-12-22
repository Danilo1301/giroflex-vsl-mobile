#include "WindowMain.h"

#include "WindowLightGroups.h"
#include "WindowSettings.h"

#include "ModConfig.h"

#include "Log.h"

Window* WindowMain::m_Window = NULL;
Vehicle* WindowMain::m_Vehicle = NULL;
int WindowMain::m_ModelId = 0;

void WindowMain::Create(Vehicle* vehicle)
{
    if (m_Window) return;

    m_Vehicle = vehicle;
    m_ModelId = vehicle->modelId;

    auto modelId = m_ModelId;

    Log::Level(LOG_LEVEL::LOG_BOTH) << "WindowMain: Create for modelId " << modelId << std::endl;

    auto window = m_Window = Menu::AddWindow("about");
    window->position = CVector2D(80, 200);

    auto text_id = window->AddText("vehicle_id");
    text_id->text->num1 = m_ModelId;

    /*
    for (int i = 0; i < 3; i++)
    {
        auto btn = window->AddCheckbox("r", NULL);
        btn->onValueChange = [btn]() {
            bool &value = btn->tmpCheckBoxBool;
            Menu::ShowPopup("value", value ? 1 : 0, 0, 1000);
        };
    }
    */

    auto button_add = window->AddButton("giroflex");
    button_add->onClick = [window]()
    {
        WindowLightGroups::Create(window);
    };

    auto button_settings = window->AddButton("options");
    button_settings->onClick = [window]()
    {
        WindowSettings::Create(window);
    };

    auto button_close = window->AddButton("close", CRGBA(170, 70, 70));
    button_close->onClick = []()
    {
        WindowMain::Remove();
    };
}

void WindowMain::Remove()
{
    m_Window->RemoveThisWindow();
    m_Window = NULL;
    m_ModelId = 0;

    ModConfig::Save();
}
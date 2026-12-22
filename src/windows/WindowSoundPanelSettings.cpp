#include "WindowSoundPanelSettings.h"

#include "WindowSoundPanel.h"

#include "ModConfig.h"
#include "Globals.h"

Window* WindowSoundPanelSettings::m_Window = NULL;
bool WindowSoundPanelSettings::m_RadioEnabled = false;

void WindowSoundPanelSettings::Create()
{
    if (m_Window) return;

    auto window = m_Window = Menu::AddWindow("about");
    window->position = CVector2D(200, 100);
    window->showPageControls = true;

    auto style = window->AddIntRange("style", &WindowSoundPanel::m_style, 1, 4, 1);
    style->holdToChange = false;
    style->onValueChange = []() { WindowSoundPanel::RecreateButtons(); };

    auto vehicle = Globals::GetPlayerVehicle();

    int count = 0;

    if (vehicle) count = vehicle->sirenSystem->radioAudios.size();

    auto radio_options = window->AddOptions("radio");
    radio_options->AddOption("off", 0, 0);
    for (int i = 0; i < count; i++) { radio_options->AddOption("value", i, 0); }
    radio_options->onValueChange = [radio_options, vehicle]()
    {
        auto index = radio_options->optionsValue;

        if (vehicle)
        {
            if (index == 0) { vehicle->sirenSystem->ToggleRadio(false); }
            else
            {
                vehicle->sirenSystem->ChangeRadio(index - 1);
                vehicle->sirenSystem->ToggleRadio(true);
            }
        }
    };

    auto volume_radio = window->AddFloatRange("radio_volume", &SirenSystem::m_VolumeRadio, 0.0f, 5.0f, 0.05f);

    auto volume_sirens = window->AddFloatRange("siren_volume", &SirenSystem::m_VolumeSirens, 0.0f, 5.0f, 0.05f);

    auto showOnEnterVehicle = window->AddCheckbox("always_active", &WindowSoundPanel::m_showOnEnterVehicle);
    showOnEnterVehicle->onValueChange = []() { WindowSoundPanel::Toggle(WindowSoundPanel::m_showOnEnterVehicle); };

    window->AddCheckbox("show_lights_button", &WindowSoundPanel::m_showButtonToggleLights);

    window->AddCheckbox("siren_off_on_exit", &WindowSoundPanel::m_turnOffSirenWhenLeaveCar);

    auto button_position = window->AddButton("edit_position");
    button_position->onClick = [window]()
    {
        Menu::AddPosition2DWindow(
            window, &WindowSoundPanel::m_position, -10000.0f, 10000.0f, 0.5f, []() { WindowSoundPanel::RecreateButtons(); });
    };

    /*
	for (int i = 0; i < WindowSoundPanel::AudioButtons.size(); i++)
	{
		auto audioButton = WindowSoundPanel::AudioButtons[i];

		auto volume = window->AddFloatRange("auto", &audioButton->volume, 0.0f, 1.0f, 0.01f);
		volume->label->num1 = i + 1;
	}

	
	auto size = window->AddFloatRange("move_speed", &WindowSoundPanel::ButtonSize, 0.0f, 100.0f, 0.05f);
	size->onValueChange = []() {
		WindowSoundPanel::RecreateButtons();
	};
	*/

    auto button_color = window->AddButton("color");
    button_color->AddColorIndicator(&WindowSoundPanel::m_buttonDefaultColor);
    button_color->onClick = [window]()
    { Menu::AddColorMenu(window, &WindowSoundPanel::m_buttonDefaultColor, []() { WindowSoundPanel::RecreateButtons(); }); };

    auto button_active_color = window->AddButton("color_active");
    button_active_color->AddColorIndicator(&WindowSoundPanel::m_buttonActiveColor);
    button_active_color->onClick = [window]()
    { Menu::AddColorMenu(window, &WindowSoundPanel::m_buttonActiveColor, []() { WindowSoundPanel::RecreateButtons(); }); };

    auto button_outline_color = window->AddButton("color_outline");
    button_outline_color->AddColorIndicator(&WindowSoundPanel::m_buttonOutlineColor);
    button_outline_color->onClick = [window]()
    { Menu::AddColorMenu(window, &WindowSoundPanel::m_buttonOutlineColor, []() { WindowSoundPanel::RecreateButtons(); }); };

    auto size = window->AddFloatRange("size", &WindowSoundPanel::m_buttonSize, 1.0f, 100.0f, 0.05f);
    size->onValueChange = []() { WindowSoundPanel::RecreateButtons(); };

    //auto allow_multiple_sounds = window->AddCheckbox("multiple_audios", &WindowSoundPanel::m_allowMultipleSounds);

    auto button_close = window->AddButton("close", CRGBA(170, 70, 70));
    button_close->onClick = []()
    {
        Remove();
        ModConfig::SaveSettings();
    };
}

void WindowSoundPanelSettings::Remove()
{
    if (!m_Window) return;

    m_Window->RemoveThisWindow();
    m_Window = NULL;
}
#include "WindowSettings.h"

#include "../Input.h"
#include "../ModConfig.h"
#include "../Patterns.h"

#include "WindowPanel.h"

bool WindowSettings::EditScreenModeEnabled = false;

extern void SaveCfg();

void WindowSettings::ToggleEditScreenPos(bool enabled)
{
	EditScreenModeEnabled = enabled;
}

void WindowSettings::Create(Window* parent)
{
	auto window = Menu::AddWindow("options", parent);
	window->showPageControls = true;
	window->btnBack->onClick = [window]()
	{
		window->GoToPrevWindow();
	};

	auto style = window->AddIntRange("style", &Menu::m_StyleId, 0, 1, 1);
	style->holdToChange = false;
	style->onValueChange = [window, parent]() {
		window->RemoveThisWindow();
		Create(parent);
	};

	/*
	auto options_fpscorona = window->AddOptions("remove_confirm");
	options_fpscorona->optionsValue = Mod::CoronaFixFPS;
	options_fpscorona->AddOption("duplicate_confirm", 30, 0);
	options_fpscorona->AddOption("duplicate_confirm", 45, 0);
	options_fpscorona->AddOption("duplicate_confirm", 60, 0);
	options_fpscorona->AddOption("delete", 0, 0);
	options_fpscorona->onValueChange = [options_fpscorona]() {
		Mod::CoronaFixFPS = (eCoronaFixFPS)options_fpscorona->optionsValue;
		Mod::SaveCfg();
	};
	*/

	window->AddCheckbox("show_debug", &Menu::m_DrawCursor);
	
    auto time_between_patterns = window->AddIntRange("pattern_time", &Patterns::m_TimeBetweenPatterns, 1, 100000, 10);
	time_between_patterns->onValueChange = []() {
		SaveCfg();
	};

	window->AddCheckbox("lights_with_siren", &ModConfig::TurnOnLightsWithSiren);

	auto numSlots = window->AddIntRange("panel_slots", &WindowPanel::NumOfSlots, 1, 20, 1);
	numSlots->holdToChange = false;

	auto test_button = window->AddButton("test");
	test_button->text->num1 = 1;
	test_button->onClick = [window]() {

		Menu::ShowPopup("", 0, 0, 400);

		Menu::ShowCredits("about", 3000);
	};
}

void WindowSettings::Update(int dt)
{
	if (!EditScreenModeEnabled) return;

	float speed = 0.05f;

    if (Input::GetTouchIdState(3))
	{
		Menu::m_MenuOffset.x -= speed * dt;
	}

	if (Input::GetTouchIdState(9))
	{
		Menu::m_MenuOffset.x += speed * dt;
	}
}

void WindowSettings::Draw()
{
	if (!EditScreenModeEnabled) return;

	auto screenSize = Input::GetGTAScreenSize();
	auto btnSize = CVector2D(150, 150);

	Draw::DrawBoxWithText("place_center", 0, 0, CVector2D(0, 0), screenSize, CRGBA(0, 0, 20, 230), CRGBA(255, 255, 255));

	Draw::DrawBoxWithText("arrow_left", 0, 0, CVector2D(0, screenSize.y - btnSize.y), btnSize, CRGBA(0, 0, 100, 255), CRGBA(255, 255, 255));

	Draw::DrawBoxWithText("arrow_right", 0, 0, CVector2D(screenSize.x - btnSize.x, screenSize.y - btnSize.y), btnSize, CRGBA(0, 0, 100, 255), CRGBA(255, 255, 255));
}
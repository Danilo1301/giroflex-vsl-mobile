#include "WindowLightGroups.h"

#include "WindowMain.h"
#include "WindowEditing.h"
#include "WindowWhiteCorona.h"
#include "WindowShadow.h"
#include "WindowPointLight.h"
#include "WindowFlare.h"
#include "WindowRotate.h"
#include "WindowLed.h"
#include "WindowPanel.h"
#include "WindowPatterns.h"

#include "ModelInfos.h"
#include "LightGroupDatas.h"
#include "Globals.h"
#include "Vehicles.h"
#include "Log.h"
#include "RotateObjectManager.h"

void WindowLightGroups::Create(Window* parent)
{
    Log::Level(LOG_LEVEL::LOG_BOTH) << "WindowLightGroups: Create" << std::endl;

    auto modelId = WindowMain::m_ModelId;

    auto window = Menu::AddWindow("about", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    int numLightgroups = 0;
    if(ModelInfos::HasModelInfo(modelId))
    {
        numLightgroups = ModelInfos::GetModelInfo(modelId)->lightGroups.size();
    }

    auto text_lightgroups = window->AddText("amount");
    text_lightgroups->text->num1 = numLightgroups;

    auto button_add = window->AddButton("add");
    button_add->onClick = [modelId, window, parent]() {



        if (!ModelInfos::HasModelInfo(modelId))
        {
            ModelInfos::CreateModelInfo(modelId);
        }

        auto lightGroup = new LightGroup();
        lightGroup->AddPoint();
        lightGroup->AddPoint();
        //lightGroup->type = eLightGroupType::TWO_LIGHTS;
        //lightGroup3->usePointPositionInsteadOfIndex = true;
        lightGroup->offset.z = 1.0f;
        //lightGroup->MakeLightGroup();
        ModelInfos::GetModelInfo(modelId)->AddLightGroup(lightGroup);

        //enable all lights
        auto vehicle = Globals::GetPlayerVehicle();
        if (vehicle)
        {
            vehicle->Update(0);
            vehicle->SetGiroflexEnabled(true);
        }

        window->RemoveThisWindow();
        Create(parent);
    };

    if (ModelInfos::HasModelInfo(modelId))
    {
        int i = 0;
        for (auto lightGroup : ModelInfos::GetModelInfo(modelId)->lightGroups)
        {
            auto button_edit = window->AddButton("edit_item", Menu::GetStyle()->COLOR_BUTTON_SECONDARY);
            button_edit->text->num1 = i+1;

            button_edit->AddColorIndicator(&lightGroup->color3);
            button_edit->AddColorIndicator(&lightGroup->color2);
            button_edit->AddColorIndicator(&lightGroup->color1);

            button_edit->onClick = [window, lightGroup]() {
                CreateEditLightGroup(window, lightGroup);
            };

            i++;
        }
    }
}


void WindowLightGroups::CreateEditLightGroup(Window* parent, LightGroup* lightGroup)
{
    auto modelId = WindowMain::m_ModelId;

    auto window = Menu::AddWindow("about", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    auto option_giroflex = window->AddOptions("siren_type");
    option_giroflex->optionsValue = (int)lightGroup->points.size();
    for(int i = 0; i <= 50; i++)
    {
        option_giroflex->AddOption("lights_count", i, 0);
    }
    option_giroflex->onValueChange = [option_giroflex, lightGroup]() {
        //LightGroupDatas::DeleteLightGroupRerefences(lightGroup);

        lightGroup->SetNumberOfPoints(option_giroflex->optionsValue);

        //reset lightGroupData
        for (auto pair : Vehicles::m_Vehicles)
        {
            if (pair.second->modelId != WindowMain::m_ModelId) continue;
            LightGroupDatas::RemoveLightGroupDataFromVehicle(pair.second->hVehicle);
        }

        //enable again
        auto vehicle = Globals::GetPlayerVehicle();
        if (vehicle)
        {
            vehicle->Update(0);
            vehicle->SetGiroflexEnabled(true);
        }
    };

    auto edit_poits = window->AddButton("edit_points");
    edit_poits->onClick = [window, lightGroup]()
    {
        CreateEditPoints(window, lightGroup);
    };

    window->AddFloatRange("size", &lightGroup->radius, 0.0f, 5.0f, 0.01f);

    auto button_position = window->AddButton("edit_position");
    button_position->onClick = [lightGroup, window]() {
        /*
        MoveLightsSpeed from 
        * 0.01
        0.0f  0.00
        1.0f  0.01
        2.0f  0.02
        */
        float moveSpeed = WindowEditing::MoveLightsSpeed * 0.01f;

        auto posWindow = Menu::AddPositionWindow(window, &lightGroup->offset, -1000.0f, 1000.0f, moveSpeed, []() {}, []() {});

        posWindow->width += 40.0f;

        auto distance = posWindow->AddFloatRange("distance", &lightGroup->distance, -10.0f, 10.0f, moveSpeed);
        distance->onValueChange = [lightGroup]() {
            /*
            lightGroup->MakeLightGroup();

            auto vehicle = Mod::GetPlayerVehicle();
            if (vehicle)
            {
                vehicle->Update(0);
                vehicle->SetGiroflexEnabled(true);
            }
            */
        };

        auto curve = posWindow->AddFloatRange("curve", &lightGroup->curve, -1.0f, 1.0f, 0.0005f);
        curve->onValueChange = [lightGroup]() {
            /*
            lightGroup->MakeLightGroup();

            auto vehicle = Mod::GetPlayerVehicle();
            if (vehicle)
            {
                vehicle->Update(0);
                vehicle->SetGiroflexEnabled(true);
            }
            */
        };
    };

    auto button_editing_options = window->AddButton("edit_options");
    button_editing_options->onClick = [lightGroup, window]() {
        WindowEditing::Create(window, lightGroup);
    };

    auto button_white_corona = window->AddButton("white_inside");
    button_white_corona->onClick = [lightGroup, window]() {
        WindowWhiteCorona::Create(window, lightGroup);
    };

    auto button_leds = window->AddButton("leds");
    button_leds->onClick = [lightGroup, window]() {
        WindowLed::Create(window, lightGroup);
    };

    auto patterns = window->AddButton("patterns");
    patterns->onClick = [window, lightGroup]() {
        WindowPatterns::Create(window, lightGroup);
    };

    //auto lightIdOffset = window->AddIntRange("test", &Vehicle::m_LightIdOffset, -100000, 100000, 1);

    auto patternOffset = window->AddIntRange("pattern_offset", &lightGroup->patternOffset, 0, 10, 1);
    patternOffset->holdToChange = false;
    patternOffset->onValueChange = [lightGroup]() {
        LightGroupDatas::DeleteLightGroupRerefences(lightGroup);

        auto vehicle = Globals::GetPlayerVehicle();
        if (vehicle)
        {
            vehicle->Update(0);
            vehicle->SetGiroflexEnabled(true);
        }
    };

    auto lights_direction = window->AddOptions("lights_direction");
    lights_direction->optionsValue = (int)lightGroup->direction;
    lights_direction->AddOption("front", 0, 0);
    lights_direction->AddOption("default", 0, 0);
    lights_direction->AddOption("rear", 0, 0);
    lights_direction->AddOption("sides", 0, 0);
    lights_direction->onValueChange = [lights_direction, lightGroup]() {
        lightGroup->direction = (eSirenDirection)lights_direction->optionsValue;
    };

    window->AddFloatRange("near_clip", &lightGroup->nearClip, -2.0f, 5.0f, 0.01f);

    auto coronaTexture = window->AddIntRange("corona_texture", &lightGroup->coronaTexture, 0, 9, 1);
    coronaTexture->holdToChange = false;

    auto lightSlotId = window->AddIntRange("panel_slot_id", &lightGroup->lightSlotId, 0, WindowPanel::NumOfSlots-1, 1);
    lightSlotId->holdToChange = false;

    auto button_shadow = window->AddButton("shadow");
    button_shadow->onClick = [lightGroup, window]() {
        WindowShadow::Create(window, lightGroup);
    };

    auto button_pointLight = window->AddButton("reflection");
    button_pointLight->onClick = [lightGroup, window]() {
        WindowPointLight::Create(window, lightGroup);
    };

    auto button_color1 = window->AddButton("color1");
    button_color1->AddColorIndicator(&lightGroup->color1);
    button_color1->onClick = [lightGroup, window]() {
        Menu::AddColorMenu(window, &lightGroup->color1);
    };

    auto button_color2 = window->AddButton("color2");
    button_color2->AddColorIndicator(&lightGroup->color2);
    button_color2->onClick = [lightGroup, window]() {
        Menu::AddColorMenu(window, &lightGroup->color2);
    };

    auto button_color3 = window->AddButton("color3");
    button_color3->AddColorIndicator(&lightGroup->color3);
    button_color3->onClick = [lightGroup, window]() {
        Menu::AddColorMenu(window, &lightGroup->color3);
    };

    auto button_flare = window->AddButton("flare");
    button_flare->onClick = [lightGroup, window]() {
        WindowFlare::Create(window, lightGroup);
    };

    auto button_rotate = window->AddButton("rotate");
    button_rotate->onClick = [lightGroup, window]() {
        WindowRotate::Create(window, lightGroup);
    };

    window->AddCheckbox("always_on", &lightGroup->alwaysEnabled);

    window->AddCheckbox("freeze_lights", &lightGroup->freezeLights);

    window->AddCheckbox("activate_with_lights", &lightGroup->enableWithLights);

    //window->AddCheckbox("lights_with_siren", &lightGroup->enableOnSpawn);

    auto button_duplicate = window->AddButton("duplicate");
    button_duplicate->onClick = [window, lightGroup, modelId]()
    {
        Menu::AddConfirmWindow(window, "duplicate_confirm", [lightGroup, modelId]() {
            ModelInfos::GetModelInfo(WindowMain::m_ModelId)->DuplicateLightGroup(lightGroup);

            //reset lightGroupData
            for (auto pair : Vehicles::m_Vehicles)
            {
                if (pair.second->modelId != WindowMain::m_ModelId) continue;

                LightGroupDatas::RemoveLightGroupDataFromVehicle(pair.second->hVehicle);
            }

            //enable again
            auto vehicle = Globals::GetPlayerVehicle();
            if (vehicle)
            {
                vehicle->Update(0);
                vehicle->SetGiroflexEnabled(true);
            }

            Menu::RemoveAllWindows();

            WindowMain::Remove();
            WindowMain::Create(vehicle);
        }, []() {

        });
    };

    auto button_delete = window->AddButton("delete", CRGBA(170, 70, 70));
    button_delete->onClick = [window, lightGroup, modelId]()
    {
        Menu::AddConfirmWindow(window, "remove_confirm", [lightGroup, modelId]() {
            ModelInfos::GetModelInfo(WindowMain::m_ModelId)->RemoveLightGroup(lightGroup);

            

            //idk if this works
            if (ModelInfos::GetModelInfo(WindowMain::m_ModelId)->lightGroups.size() == 0)
            {
                ModelInfos::RemoveModelInfo(WindowMain::m_ModelId);
            }

            //enable lights again
            auto vehicle = Globals::GetPlayerVehicle();
            if (vehicle)
            {
                vehicle->Update(0);
                vehicle->SetGiroflexEnabled(true);
            }

            //clear rotate data for all vehicle
            RotateObjectManager::ClearDataForAllVehicles();

            Menu::RemoveAllWindows();

            WindowMain::Remove();
            WindowMain::Create(vehicle);
        }, []() {

        });
    };
}

void WindowLightGroups::CreateEditPoints(Window* parent, LightGroup* lightGroup)
{
    auto window = Menu::AddWindow("edit_points", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    for(int i = 0; i < lightGroup->points.size(); i++)
    {
        auto point = lightGroup->points[i];

        auto button_edit = window->AddButton("edit_item", CRGBA(96, 125, 219));
        button_edit->text->num1 = i+1;

        if(point->useCustomColor)
            button_edit->AddColorIndicator(&point->customColor);

        button_edit->onClick = [window, lightGroup, point]() {
            CreateEditPoint(window, lightGroup, point);
        };
    }
}

void WindowLightGroups::CreateEditPoint(Window* parent, LightGroup* lightGroup, Point* point)
{
    auto window = Menu::AddWindow("edit_points", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    auto button_position = window->AddButton("edit_position");
    button_position->onClick = [point, window]() {
        float moveSpeed = WindowEditing::MoveLightsSpeed * 0.01f;

        auto posWindow = Menu::AddPositionWindow(window, &point->customOffset, -1000.0f, 1000.0f, moveSpeed, []() {}, []() {});

        posWindow->width += 40.0f;
    };

    window->AddCheckbox("use_custom_color", &point->useCustomColor);

    auto button_color = window->AddButton("color");
    button_color->AddColorIndicator(&point->customColor);
    button_color->onClick = [point, window]() {
        Menu::AddColorMenu(window, &point->customColor);
    };

    auto button_colorLedOn = window->AddButton("led_color_on");
    button_colorLedOn->AddColorIndicator(&point->customLedColor_on);
    button_colorLedOn->onClick = [point, window]() {
        Menu::AddColorMenu(window, &point->customLedColor_on);
    };

    auto button_colorLedOff = window->AddButton("led_color_off");
    button_colorLedOff->AddColorIndicator(&point->customLedColor_off);
    button_colorLedOff->onClick = [point, window]() {
        Menu::AddColorMenu(window, &point->customLedColor_off);
    };

    //

    auto lights_direction = window->AddOptions("lights_direction");
    lights_direction->optionsValue = (int)point->customDirection;
    lights_direction->AddOption("front", 0, 0);
    lights_direction->AddOption("default", 0, 0);
    lights_direction->AddOption("rear", 0, 0);
    lights_direction->AddOption("sides", 0, 0);
    lights_direction->onValueChange = [lights_direction, lightGroup, point]() {
        point->customDirection = (eSirenDirection)lights_direction->optionsValue;
    };

    //

    auto rotateObject = window->AddButton("rotate");
    rotateObject->onClick = [window, lightGroup, point]() {
        WindowRotate::CreatePointRotate(window, lightGroup, point);
    };
}
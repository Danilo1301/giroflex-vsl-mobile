#include "WindowRotate.h"

#include "WindowMain.h"

#include "VehicleDummy.h"
#include "Localization.h"

void WindowRotate::Create(Window* parent, LightGroup* lightGroup)
{
    auto window = Menu::AddWindow("rotate", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]()
    {
        window->GoToPrevWindow();
    };

    window->AddCheckbox("rotate", &lightGroup->rotate);

    window->AddFloatRange("distance", &lightGroup->rotateDistance, 0.0f, 1000.0f, 0.01f);

    window->AddFloatRange("speed", &lightGroup->rotateSpeed, 0.0f, 50.0f, 0.1f);

    window->AddCheckbox("invert_rotation", &lightGroup->rotateInverse);
}


static std::vector<std::string> selectObjectStrVec;

static void CreateSelectObject(Window* parent, Point* point)
{
    auto window = Menu::AddWindow("select_object", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]() { window->GoToPrevWindow(); };

    for (const auto& name : selectObjectStrVec)
    {
        auto item = window->AddButton("");
        item->customText = name;
        item->onClick = [window, point, name]() {
            point->rotateObject.object = name;
            window->GoToPrevWindow();
        };
    }
}

void WindowRotate::CreatePointRotate(Window* parent, LightGroup* lightGroup, Point* point)
{
    auto window = Menu::AddWindow("point_rotate", parent);
    window->showPageControls = true;
    window->btnBack->onClick = [window]() { window->GoToPrevWindow(); };
    
    selectObjectStrVec.clear();
    selectObjectStrVec.push_back("[none]");
    auto pVehicle = WindowMain::m_Vehicle->pVehicle;
    auto atomics = VehicleDummy::RpClumpGetAllAtomics(pVehicle->m_pRwClump);
	for (auto atomic : atomics)
	{
		if (!atomic->geometry) continue;

		auto frameAtomic = GetObjectParent((RwObject*)atomic);
		auto name = VehicleDummy::GetFrameName(frameAtomic);

        selectObjectStrVec.push_back(name);
    }

    auto selectObject = window->AddButton("select_object");
    selectObject->getText = [point]() { return Localization::Get("object") + ": " + point->rotateObject.object; };
    selectObject->onClick = [window, point]() { CreateSelectObject(window, point); };

    auto speed = window->AddFloatRange("speed", &point->rotateObject.speed, -100.0f, 100.0f, 0.5f);
    speed->holdToChange = true;

    auto axis = window->AddOptions("axis");
    axis->AddRawOption("X"); // mesma ordem do eRotateObjectAxis
    axis->AddRawOption("Y");
    axis->AddRawOption("Z");
    axis->optionsValue = (int)point->rotateObject.axis;
    axis->onValueChange = [axis, point]() {
        auto vehicle = WindowMain::m_Vehicle;
        vehicle->ResetObjectRotation(point->rotateObject.object);

        point->rotateObject.axis = (eRotateObjectAxis)axis->optionsValue;
    };

    window->AddCheckbox("rotate_always", &point->rotateObject.rotateAlways);
    window->AddCheckbox("show_direction", &Vehicle::m_ShowRotatePointDirection);

    auto rotationFix = window->AddFloatRange("direction_fix", &point->rotateObject.directionFix, -3.14f, 3.14f, 0.1f);
}

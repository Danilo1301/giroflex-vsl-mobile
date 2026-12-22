#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>

#include "Log.h"
#include "Mod.h"
#include "ModelInfos.h"
#include "Patterns.h"
#include "ModConfig.h"
#include "Globals.h"
#include "Vehicles.h"
#include "VehicleDummy.h"

#include "windows/WindowSettings.h"

#include "Driver.h"
#include "Localization.h"
#include "menuSZK/mszk.h"
#include "menu/Menu.h"

// ---------------------------------------

MYMODCFG(net.danilo1301.giroflexVSL, GiroflexVSL, MOD_VERSION, Danilo1301) // versao em version.txt

// ---------------------------------------

// SAUtils 1.6 (but it says 1.5.2)
#include "isautils.h"
ISAUtils* sautils = NULL;

#include "IModPolicia.h"
IModPolicia* modPolicia = NULL;

#include "IMultiSiren.h"
IMultiSiren* multiSiren = NULL;

#include "GiroflexVSL.h"

// ---------------------------------------

CVector2D* m_vecCachedPos;

int (*ScreenGetWidth)();
int (*ScreenGetHeight)();
int (*GetVehicleRef)(void*);
void* (*GetVehicleFromRef)(int);
void (*RegisterCorona)(uintptr_t id,
    void* attachTo,
    unsigned char red,
    unsigned char green,
    unsigned char blue,
    unsigned char alpha,
    CVector const& posn,
    float radius,
    float farClip,
    int coronaType,
    int flaretype,
    bool enableReflection,
    bool checkObstacles,
    int _param_not_used,
    float angle,
    bool longDistance,
    float nearClip,
    unsigned char fadeState,
    float fadeSpeed,
    bool onlyFromBelow,
    bool reflectionDelay);

char* (*GetFrameNodeName)(RwFrame* frame);
RwReal (*RwV3dNormalize)(RwV3d* out, const RwV3d* in);
void (*CMatrix_CopyToRwMatrix)(CMatrix*, RwMatrix* matrix);

void (*DrawSprite)(CSprite2d*, CRect const&, CRGBA const&);

CCamera* camera;

uint32_t* m_snTimeInMilliseconds;

// ---------------------------------------

ConfigEntry* cfgMenuOffsetX = NULL;
ConfigEntry* cfgTimeBetweenPatterns = NULL;

void SaveCfg()
{
    cfgMenuOffsetX->SetInt((int)Menu::m_MenuOffset.x);
    cfgTimeBetweenPatterns->SetInt(Patterns::m_TimeBetweenPatterns);

    cfg->Save();
}

//

void FindAndCacheDummies(CVehicle* vehicle)
{
    Log::Level(LOG_LEVEL::LOG_UPDATE) << "Cacheando os dummies do veiculo" << std::endl;

    auto atomics = VehicleDummy::RpClumpGetAllAtomics(vehicle->m_pRwClump);

    for (auto atomic : atomics)
    {
        if (!atomic->geometry) continue;

        atomic->geometry->flags |= rpGEOMETRYMODULATEMATERIALCOLOR;

        auto frameAtomic = GetObjectParent((RwObject*)atomic);
        auto name = VehicleDummy::GetFrameName(frameAtomic);

        Log::Level(LOG_LEVEL::LOG_UPDATE) << name << std::endl;
    }

    Log::Level(LOG_LEVEL::LOG_UPDATE) << "TestFindDummies end" << std::endl;
}

DECL_HOOKv(Vehicle_SetModelIndex, CVehicle* vehicle, int modelIndex)
{
    Vehicle_SetModelIndex(vehicle, modelIndex);

    FindAndCacheDummies(vehicle);
}

DECL_HOOKv(RenderVehicle, void* self)
{
    //Log::Level(LOG_LEVEL::LOG_UPDATE) << "RenderVehicle" << std::endl;

    CVehicle* vehicle = (CVehicle*)self;

    Vehicles::RenderBefore(vehicle);
    RenderVehicle(self);
    Vehicles::RenderAfter(vehicle);

    //Log::Level(LOG_LEVEL::LOG_UPDATE) << "RenderVehicle end" << std::endl;
}

std::string CheckModVersion(std::vector<std::string> GUIDs, std::vector<std::string> versions)
{
    for (int ii = GUIDs.size() - 1; ii >= 0; ii--)
    {
        auto GUID = GUIDs[ii];

        for (int i = versions.size() - 1; i >= 0; i--)
        {
            std::string version = versions[i];

            Log::Level(LOG_LEVEL::LOG_BOTH) << "Checking " << GUID << " " << version << "..." << std::endl;

            if (aml->HasModOfVersion(GUID.c_str(), version.c_str())) return version;
        }
    }
    return "";
}

//---------------------------------------------------------------------------------------------------
//test

const char* optionsGiroflexEditMode[] = { "OFF", "ON" }; // trocados pelo idioma no OnModLoad
void OnGiroflexEditModeChanged(int oldVal, int newVal, void* data)
{
    Log::Level(LOG_LEVEL::LOG_BOTH) << "OnGiroflexEditModeChanged - changed to " << newVal << std::endl;

    if (newVal == 1) { WindowSettings::ToggleEditScreenPos(true); }
    else
    {
        WindowSettings::ToggleEditScreenPos(false);

        SaveCfg();
    }
}

//---------------------------------------------------------------------------------------------------

// o .csa antigo chama opcodes que nao existem mais
static void WarnOldScript()
{
    const std::string data = aml->GetAndroidDataPath();
    const std::string paths[] = {
        data + "/GiroflexVSL.csa", data + "/cleo/GiroflexVSL.csa", "/storage/emulated/0/cleo/sa/GiroflexVSL.csa"
    };

    for (const auto& path : paths)
    {
        if (!ModConfig::FileExists(path)) continue;

        Log::Level(LOG_LEVEL::LOG_BOTH) << "Old script found: " << path << std::endl;
        menuSZK->LogOnScreen(Localization::Get("delete_old_script") + " (" + path + ")", ScreenLogType::Special, 15000);
    }
}

void LoadSymbols()
{
    //void* hGTASA = aml->GetLibHandle("libGTASA.so"); crashes the game
    //void* pGameHandle = aml->GetLibHandle("libGTASA.so");

    void* hGTASA = dlopen("libGTASA.so", RTLD_LAZY);

    SET_TO(camera, aml->GetSym(hGTASA, "TheCamera"));
    SET_TO(m_snTimeInMilliseconds, aml->GetSym(hGTASA, "_ZN6CTimer22m_snTimeInMillisecondsE"));

    SET_TO(ScreenGetWidth, aml->GetSym(hGTASA, "_Z17OS_ScreenGetWidthv"));
    SET_TO(ScreenGetHeight, aml->GetSym(hGTASA, "_Z18OS_ScreenGetHeightv"));
    SET_TO(GetVehicleRef, aml->GetSym(hGTASA, "_ZN6CPools13GetVehicleRefEP8CVehicle"));
    SET_TO(GetVehicleFromRef, aml->GetSym(hGTASA, "_ZN6CPools10GetVehicleEi"));
    // o ID e "unsigned int" (j) no 32 bits e "unsigned long" (y/m) no 64
#ifdef AML64
    SET_TO(RegisterCorona, aml->GetSym(hGTASA, "_ZN8CCoronas14RegisterCoronaEyP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb"));
#else
    SET_TO(RegisterCorona, aml->GetSym(hGTASA, "_ZN8CCoronas14RegisterCoronaEjP7CEntityhhhhRK7CVectorffhhhhhfbfbfbb"));
#endif
    SET_TO(GetFrameNodeName, aml->GetSym(hGTASA, "_Z16GetFrameNodeNameP7RwFrame"));
    SET_TO(RwV3dNormalize, aml->GetSym(hGTASA, "_Z14RwV3dNormalizeP5RwV3dPKS_"));
    SET_TO(CMatrix_CopyToRwMatrix, aml->GetSym(hGTASA, "_ZNK7CMatrix14CopyToRwMatrixEP11RwMatrixTag"));
    SET_TO(DrawSprite, aml->GetSym(hGTASA, "_ZN9CSprite2d4DrawERK5CRectRK5CRGBA"));

    //

    HOOK(RenderVehicle, aml->GetSym(hGTASA, "_ZN8CVehicle6RenderEv"));

    HOOK(Vehicle_SetModelIndex, aml->GetSym(hGTASA, "_ZN8CVehicle13SetModelIndexEj"));

    Driver::Init(hGTASA);
    Localization::InstallHook(hGTASA);

    //HOOK(CHud_Draw, aml->GetSym(hGTASA, "_ZN4CHud4DrawEv"));

    //

    Log::Level(LOG_LEVEL::LOG_BOTH) << "ScreenGetWidth: " << ScreenGetWidth() << std::endl;
    Log::Level(LOG_LEVEL::LOG_BOTH) << "ScreenGetHeight: " << ScreenGetHeight() << std::endl;
    Log::Level(LOG_LEVEL::LOG_BOTH) << "RegisterCorona: " << (void*)RegisterCorona << std::endl;
}

extern "C" void OnModPreLoad()
{
    logger->SetTag("GiroflexVSL-PSDK"); // adb logcat -s GiroflexVSL-PSDK

    ModConfig::MakePaths();

    char logPath[512];
    snprintf(logPath, sizeof(logPath), "%s/", ModConfig::GetConfigFolder().c_str());
    Log::Open(logPath, "giroflexVSL");
    ModConfig::MigrateOldFolder();

    Log::Level(LOG_LEVEL::LOG_BOTH) << "AML headers: 1.1" << std::endl;

    auto date = Log::FormatDate("%d/%m/%Y");

    Log::Level(LOG_LEVEL::LOG_BOTH) << "Date: " << date << std::endl;

    Log::Level(LOG_LEVEL::LOG_BOTH) << "Registering interface 'GiroflexVSL'..." << std::endl;

    RegisterInterface("GiroflexVSL", giroflexVSL);
}

extern "C" void OnModLoad()
{
    cfgMenuOffsetX = cfg->Bind("menu_offset_x", -195, "General");
    cfgTimeBetweenPatterns = cfg->Bind("time_between_patterns", Patterns::m_TimeBetweenPatterns, "General");

    Menu::m_MenuOffset.x = (float)cfgMenuOffsetX->GetInt();
    Patterns::m_TimeBetweenPatterns = cfgTimeBetweenPatterns->GetInt();

    cfg->Bind("Author", "", "About")->SetString("Danilo1301");
    cfg->ClearLast();
    cfg->Bind("Discord", "", "About")->SetString("https://discord.gg/mkCDRf4zJA");
    cfg->ClearLast();
    cfg->Bind("GitHub", "", "About")->SetString("https://github.com/Danilo1301/GTASA_libGiroflexVSL");
    cfg->ClearLast();
    //cfg->Save();

    SaveCfg();

    //MenuSZK
    menuSZK = (mszk::IMenuSZK*)GetInterface("menuSZK_v2");
    if (!menuSZK)
    {
        Log::Level(LOG_LEVEL::LOG_BOTH) << "MenuSZK (menuSZK_v2) was not found" << std::endl;
        return;
    }

    //Mod Policia
    Log::Level(LOG_LEVEL::LOG_BOTH) << "Loading ModPolicia..." << std::endl;
    modPolicia = (IModPolicia*)GetInterface("ModPolicia");
    if (modPolicia)
        Log::Level(LOG_LEVEL::LOG_BOTH) << "ModPolicia loaded" << std::endl;
    else
        Log::Level(LOG_LEVEL::LOG_BOTH) << "ModPolicia was not loaded" << std::endl;

    //Multi Siren
    Log::Level(LOG_LEVEL::LOG_BOTH) << "Loading MultiSiren..." << std::endl;
    multiSiren = (IMultiSiren*)GetInterface("MultiSiren");
    if (multiSiren)
        Log::Level(LOG_LEVEL::LOG_BOTH) << "MultiSiren loaded" << std::endl;
    else
        Log::Level(LOG_LEVEL::LOG_BOTH) << "MultiSiren was not loaded" << std::endl;

    if (multiSiren) { Globals::m_UsingMultiSiren = true; }

    //SAUtils
    Log::Level(LOG_LEVEL::LOG_BOTH) << "Loading SAUtils..." << std::endl;
    if (!(sautils = (ISAUtils*)GetInterface("SAUtils"))) { Log::Level(LOG_LEVEL::LOG_BOTH) << "SAUtils was not loaded" << std::endl; }
    else
    {
        Log::Level(LOG_LEVEL::LOG_BOTH) << "SAUtils loaded" << std::endl;

        // o SAUtils guarda os ponteiros: precisam ser static
        static std::string editModeLabel = Localization::Get("edit_mode");
        static std::string offLabel = Localization::Get("off"), onLabel = Localization::Get("on");
        optionsGiroflexEditMode[0] = offLabel.c_str();
        optionsGiroflexEditMode[1] = onLabel.c_str();

        sautils->AddClickableItem(eTypeOfSettings::SetType_Mods,
            editModeLabel.c_str(),
            0,
            0,
            (int)(sizeof(optionsGiroflexEditMode) / sizeof(optionsGiroflexEditMode[0])) - 1,
            optionsGiroflexEditMode,
            OnGiroflexEditModeChanged);

        if (aml->HasModOfVersion("net.rusjj.gtasa.utils", "1.4.0"))
        {
            /*
            sautils->AddOnRWInitListener([]() {
                Log::Level(LOG_LEVEL::LOG_BOTH) << "RWInit" << std::endl;

                std::string imageFile = std::string(aml->GetConfigPath()) + "/giroflex/textures/1.png";

                Log::Level(LOG_LEVEL::LOG_BOTH) << "Loading texture: " << imageFile << std::endl;

                //its returning 0x0 for some reason
                auto texture = sautils->LoadRwTextureFromPNG(imageFile.c_str());

                Log::Level(LOG_LEVEL::LOG_BOTH) << "Texture: " << texture << std::endl;
            });
            */
        }
        else
        {
            Log::Level(LOG_LEVEL::LOG_BOTH) << "SAUtils 1.4 or superior not found" << std::endl;
        }
    }

    //

    std::string sautilsVersion =
        CheckModVersion({ "net.rusjj.gtasa.utils" }, { "1.1", "1.2", "1.2.1", "1.3.0", "1.3.1", "1.4", "1.4.1", "1.5.1", "1.6 " });

    std::string amlVersion = CheckModVersion({ "net.rusjj.aml" },
        { "1.0.0.0",
            "1.0.0.1",
            "1.0.0.2",
            "1.0.0.3",
            "1.0.0.4",
            "1.0.0.5",
            "1.0.0.6",
            "1.0.1",
            "1.0.2",
            "1.0.2.1",
            "1.0.2.2",
            "1.0.3",
            "1.0.3.1",
            "1.1",
            "1.2",
            "1.2.1",
            "1.2.2",
            "1.2.3",
            "1.2.4" });

    Log::Level(LOG_LEVEL::LOG_BOTH) << "----------------------------" << std::endl;
    Log::Level(LOG_LEVEL::LOG_BOTH) << "Game: " << aml->GetCurrentGame() << std::endl;
    Log::Level(LOG_LEVEL::LOG_BOTH) << "GiroflexVSL: " << Mod::m_Version << std::endl;
    Log::Level(LOG_LEVEL::LOG_BOTH) << "SAUtils version: " << sautilsVersion << " (recommended 1.3.1)" << std::endl;
    Log::Level(LOG_LEVEL::LOG_BOTH) << "AML version: " << amlVersion << " (recommended 1.2.4)" << std::endl;
    Log::Level(LOG_LEVEL::LOG_BOTH) << "----------------------------" << std::endl;
    Log::Level(LOG_LEVEL::LOG_BOTH) << "Config: " << aml->GetConfigPath() << std::endl;

    //

    LoadSymbols();

    ModConfig::ProcessVersionChanges_PreConfigLoad();

    Log::Level(LOG_LEVEL::LOG_BOTH) << "Mod Load" << std::endl;

    ModConfig::Load();

    Log::Level(LOG_LEVEL::LOG_BOTH) << "Mod End Load" << std::endl;

    if (Patterns::m_Patterns.size() == 0) { Patterns::CreateDefaultPatterns(); }

    ModConfig::ProcessVersionChanges_PostConfigLoad();

    /*
    if(!ModelInfos::HasModelInfo(522))
    {
        auto modelInfo = ModelInfos::CreateModelInfo(522);

        auto lightGroup = new LightGroup();
        lightGroup->offset = CVector(0, 0, 2);
        lightGroup->AddPoint();
        lightGroup->AddPoint();
        lightGroup->AddPoint();
        lightGroup->AddPoint();

        modelInfo->AddLightGroup(lightGroup);
    }
    */

    ModConfig::Save();

    for (auto p : ModelInfos::m_ModelInfos)
    {
        auto modelInfo = p.second;

        for (auto lightGroup : modelInfo->lightGroups) { lightGroup->Update(); }
    }

    // um tick por frame, dentro dos scripts do jogo (era o loop do .csa)
    menuSZK->onScriptProcess->Add([](unsigned int) { Driver::Process(); });
    menuSZK->AddCellphoneScript(Localization::Get("cellphone_menu"), ModConfig::GetConfigFolder() + "/assets/cellphone_icon.png", [] { Mod::OpenMainMenu(); });
    menuSZK->LogOnScreen("GiroflexVSL " + std::string(Mod::m_Version) + " (by Danilo1301)");
    WarnOldScript();
}

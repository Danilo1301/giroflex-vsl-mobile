// Substitui o script GiroflexVSL.csa. A ordem dos parametros em Command<> e a ordem
// binaria do opcode (nem sempre e a ordem em que o Sanny Builder escreve).
#include <mod/amlmod.h>

#include "Driver.h"
#include "Localization.h"
#include "pch.h"
#include "OpcodeCaller_fixed.h"

#include "Log.h"
#include "Mod.h"
#include "Input.h"
#include "Widgets.h"
#include "Vehicles.h"
#include "Globals.h"
#include "menu/Draw.h"
#include "menu/Menu.h"

#include "aml-psdk/game_sa/engine/OS.h"

extern CVector2D* m_vecCachedPos;
extern uint32_t* m_snTimeInMilliseconds;
extern int (*ScreenGetWidth)();
extern int (*ScreenGetHeight)();
extern void (*RegisterCorona)(uintptr_t id, void* attachTo, unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha, CVector const& posn, float radius, float farClip, int coronaType, int flaretype, bool enableReflection, bool checkObstacles, int _param_not_used, float angle, bool longDistance, float nearClip, unsigned char fadeState, float fadeSpeed, bool onlyFromBelow, bool reflectionDelay);

static bool (*s_isWidgetTouched)(int widgetId, CVector2D* out, int frames) = nullptr;

static CVector2D s_touchPos(0.0f, 0.0f);
static int s_deltaTime = 0;
static uint32_t s_prevClock = 0;
static uint32_t s_prevUpdate = 0;

void Driver::Init(void* hGTASA)
{
    // o menu antigo lia CTouchInterface::m_vecCachedPos; aqui vem dos dedos do OS
    m_vecCachedPos = &s_touchPos;

    uintptr_t addr = aml->GetSym(hGTASA, "_ZN15CTouchInterface9IsTouchedENS_9WidgetIDsEP9CVector2Di");
    s_isWidgetTouched = (bool (*)(int, CVector2D*, int))addr;
    if (!addr) Log::Level(LOG_LEVEL::LOG_BOTH) << "Driver: CTouchInterface::IsTouched not found (horn widget off)" << std::endl;
}

static int GetPlayerPed()
{
    int ped = 0;
    if (!Command<0x0256>(0)) return 0; // player defined
    Command<0x01F5>(0, &ped);          // player, out ped
    if (ped <= 0 || !Command<0x056D>(ped)) return 0;
    return ped;
}

static bool FingerDown(int i)
{
    return Points[i].state == OSPS_ButtonPressed || Points[i].state == OSPS_ButtonDown;
}

// Opcode 0DE0: os "toques" 1..9 sao zonas 3x3 da tela, numeradas por coluna
static void SendTouch(int ped)
{
    if (ped && s_isWidgetTouched && Command<0x00DF>(ped)) // ator dirigindo
    {
        Widgets::SetWidgetState(7, s_isWidgetTouched(7, nullptr, 1));
    }

    static const int kZones[3][3] = { { 1, 4, 7 }, { 2, 5, 8 }, { 3, 6, 9 } }; // [linha][coluna], 0 = topo
    const float w = (float)ScreenGetWidth();
    const float h = (float)ScreenGetHeight();

    bool pressed[10] = {};
    for (int i = 8; i >= 0; i--)
    {
        if (!FingerDown(i)) continue;

        const float x = (float)Points[i].x, y = (float)Points[i].y;
        const int col = std::clamp((int)(x * 3.0f / w), 0, 2);
        const int row = std::clamp((int)(y * 3.0f / h), 0, 2);
        pressed[kZones[row][col]] = true;
        s_touchPos = CVector2D(x, y);
    }

    for (int id = 1; id <= 9; id++) Input::SetTouchState(id, pressed[id]);
}

static void SendPlayerPos(int ped)
{
    if (!ped) return;
    float x = 0, y = 0, z = 0;
    Command<0x04C4>(ped, 0.0f, 0.0f, 0.0f, &x, &y, &z); // ator, offset, out pos
    Globals::m_PlayerPos = CVector(x, y, z);
}

static void SendCurrentCar(int ped)
{
    int car = 0;
    if (ped) Command<0x0811>(ped, &car); // ator, out carro

    int modelId = -1;
    if (car > 0 && Command<0x056E>(car)) Command<0x0441>(car, &modelId);

    Globals::hPlayerVehicle = car;
    if (car > 0)
    {
        Globals::hPrevUsedPlayerVehicle = car;
        Vehicles::TryCreateVehicle(car, modelId);
    }
}

static void UpdateCars()
{
    for (auto& pair : Vehicles::m_Vehicles)
    {
        const int car = pair.first;
        if (car <= 0 || !Command<0x056E>(car)) continue; // removido em TryFindNewVehicles

        auto vehicle = pair.second;

        float x = 0, y = 0, z = 0;
        Command<0x0407>(car, 0.0f, 0.0f, 0.0f, &x, &y, &z); // carro, offset, out pos
        vehicle->position = CVector(x, y, z);

        Command<0x06A2>(car, &x, &y, &z); // velocidade
        vehicle->velocity = CVector(x, y, z);
    }
}

static void UpdateMod()
{
    const uint32_t now = *m_snTimeInMilliseconds;

    if (now != s_prevClock)
    {
        s_deltaTime = (int)(now - s_prevClock);
        s_prevClock = now;
    }

    const int dt = (int)(now - s_prevUpdate);
    s_prevUpdate = now;

    Mod::m_DeltaTime = dt;
    Mod::Update(dt);
}

static void CheckNewVehicles()
{
    for (int car : Vehicles::m_NewVehiclesRef)
    {
        if (car <= 0 || !Command<0x056E>(car)) continue;

        int modelId = 0;
        Command<0x0441>(car, &modelId);
        Vehicles::TryCreateVehicle(car, modelId);
    }
}

static void RenderCoronaOf(const RenderCorona& c, const CVector& position)
{
    if (c.useFlare)
    {
        float distScale = 1.0f - (DistanceBetween(Globals::m_PlayerPos, position) / c.flareDistance);
        distScale *= c.flareIntensity;

        RegisterCorona(c.id + 1, nullptr, c.color.r, c.color.g, c.color.b, ucharIntensity(c.color.a, distScale),
                       position, 0.0f, 1000.0f, c.coronaTexture, c.flareTexture,
                       true, false, 0, 0.0f, false, c.nearClip, 0, 200.0f, false, false);
    }

    // presa na viatura: a posicao e o offset local
    RegisterCorona(c.id, c.pVehicle, c.color.r, c.color.g, c.color.b, c.color.a,
                   c.offset, c.radius, 1000.0f, c.coronaTexture, 0,
                   true, false, 0, 0.0f, false, c.nearClip, 0, 10000.0f, false, false);
}

static void RenderCoronas()
{
    for (const RenderCorona& c : Vehicles::m_CoronasToRender)
    {
        const int car = c.car;
        if (car <= 0 || !Command<0x056E>(car)) continue;

        float x = 0, y = 0, z = 0;

        if (c.renderShadow)
        {
            Command<0x0407>(car, c.offset.x + c.shadowOffsetX, c.offset.y + c.shadowOffsetY, c.offset.z, &x, &y, &z);

            // compensa a velocidade para a sombra nao ficar para tras
            if (s_deltaTime > 0)
            {
                const float fixScale = 1000.0f / (float)s_deltaTime;
                float vx = 0, vy = 0, vz = 0;
                Command<0x06A2>(car, &vx, &vy, &vz);
                x += vx / fixScale;
                y += vy / fixScale;
                z += vz / fixScale;
            }

            float rotation = c.shadowRotation;
            if (c.shadowFlipTextures && fabsf(c.offset.x) > 0.15f)
            {
                rotation += c.shadowRotation + (c.offset.x > 0 ? 3.1415f : 0.0f);
            }

            float angle = 0;
            Command<0x0174>(car, &angle);
            rotation += angle / 57.09f;

            Command<0x016F>((int)c.shadowTexture, x, y, z, rotation, (float)c.shadowSize, 255,
                            (int)ucharIntensity(c.color.r, c.shadowIntensity),
                            (int)ucharIntensity(c.color.g, c.shadowIntensity),
                            (int)ucharIntensity(c.color.b, c.shadowIntensity));
        }

        Command<0x0407>(car, c.offset.x, c.offset.y, c.offset.z, &x, &y, &z);

        if (c.renderPointLight)
        {
            Command<0x09E5>(x, y, z,
                            (int)ucharIntensity(c.color.r, c.pointLightIntensity),
                            (int)ucharIntensity(c.color.g, c.pointLightIntensity),
                            (int)ucharIntensity(c.color.b, c.pointLightIntensity),
                            (float)c.pointLightDistance);
        }

        if (RegisterCorona) RenderCoronaOf(c, CVector(x, y, z));
    }
}

static void DrawItems()
{
    // os opcodes de desenho usam 640 de largura centralizados: a borda esquerda fica num x negativo
    const float left = (640.0f - Input::GetGTAScreenSize().x) / 2.0f;

    for (const DrawItem* item : Draw::m_DrawItems)
    {
        float x = left + item->pos.x + item->size.x / 2.0f;
        float y = item->pos.y + item->size.y / 2.0f;
        const int r = item->color.r, g = item->color.g, b = item->color.b, a = item->color.a;

        if (item->type == eDrawType::BOX)
        {
            Command<0x03F0>(1);
            Command<0x038E>(x, y, item->size.x, item->size.y, r, g, b, a);
        }
        else if (item->type == eDrawType::TEXT && !item->key.empty())
        {
            const char* key = Localization::GameTextKey(item->key);

            Command<0x03E4>(item->textAlign == eTextAlign::TEXT_ALIGN_RIGHT ? 1 : 0);
            Command<0x0342>(item->textAlign == eTextAlign::TEXT_ALIGN_CENTER ? 1 : 0);
            Command<0x060D>(0, 0, 0, 0, 255); // sombra
            Command<0x03F0>(1);
            Command<0x0341>(0);               // justify off
            Command<0x0340>(r, g, b, a);
            Command<0x033F>(0.3f, 1.9f);      // tamanho da letra
            Command<0x0343>(640.0f);          // largura da linha
            Command<0x045B>(x, y - 10.0f, key, item->num1, item->num2);
        }
    }
}

void Driver::Process()
{
    static bool firstTick = true;
    if (firstTick)
    {
        firstTick = false;
        Log::Level(LOG_LEVEL::LOG_BOTH) << "Driver: first script tick" << std::endl;
    }

    for (auto& pair : Vehicles::m_Vehicles) pair.second->OnUpdateGameLogic();

    const int ped = GetPlayerPed();

    SendTouch(ped);
    SendPlayerPos(ped);
    SendCurrentCar(ped);
    UpdateCars();
    UpdateMod();
    CheckNewVehicles();
    RenderCoronas();
    DrawItems();
}

#pragma once
// Tipos do jogo (aml-psdk) e pequenos helpers, para 32 e 64 bits.
#include <stdint.h>
#include <cfloat>
#include <cmath>
#include <mod/amlmod.h>

#include "aml-psdk/game_sa/plugin.h"
#include "aml-psdk/gta_base/Vector.h"
#include "aml-psdk/gta_base/RGBA.h"
#include "aml-psdk/gta_base/Rect.h"
#include "aml-psdk/game_sa/entity/Placeable.h"
#include "aml-psdk/game_sa/entity/Ped.h"
#include "aml-psdk/game_sa/entity/Vehicle.h"
#include "aml-psdk/game_sa/entity/Camera.h"
#include "aml-psdk/game_sa/entity/Object.h"
#include "aml-psdk/game_sa/engine/Sprite2d.h"
#include "aml-psdk/game_sa/engine/Font.h"
#include "aml-psdk/game_sa/engine/RsGlobal.h"
#include "aml-psdk/game_sa/engine/ModelInfo.h"
#include "aml-psdk/game_sa/other/Pools.h"
#include "aml-psdk/game_sa/engine/OS.h"
#include "aml-psdk/renderware/RpGeometry.h"
#include "aml-psdk/renderware/RpAtomic.h"
#include "aml-psdk/renderware/RpClump.h"
#include "aml-psdk/renderware/RwFrame.h"
#include "aml-psdk/renderware/RwMatrix.h"
#include "aml-psdk/renderware/RwTexture.h"
#include "aml-psdk/renderware/RwRaster.h"

struct IntVector2D // nao original
{
    int32_t x, y;
};

// Equivalentes dos helpers do SimpleGTA.h de 32 bits
inline CVector* Game_GetPosSA(CPlaceable* p)
{
    if (p->m_matrix) return &p->m_matrix->pos;
    return &p->m_placement.m_vPosn;
}
inline CMatrix* Game_GetMatSA(CPlaceable* p) { return p->m_matrix; }

// Helpers do SimpleGTA.h de 32 bits que o codigo do Giroflex usa
inline RwFrame* GetObjectParent(RwObject* obj) { return reinterpret_cast<RwFrame*>(obj->parent); }
#ifndef RwFrameGetParent
inline RwFrame* RwFrameGetParent(RwFrame* f) { return reinterpret_cast<RwFrame*>(f->object.parent); }
#endif

// RwTextureSetFilterMode: o aml-psdk nao declara. Wrapper seguro (se o simbolo faltar, nao faz nada).
enum RwTextureFilterModeCompat {
    rwFILTERNAFILTERMODE = 0, rwFILTERNEAREST = 1, rwFILTERLINEAR = 2, rwFILTERMIPNEAREST = 3,
    rwFILTERMIPLINEAR = 4, rwFILTERLINEARMIPNEAREST = 5, rwFILTERLINEARMIPLINEAR = 6
};
inline RwTexture* RwTextureSetFilterMode(RwTexture* tex, int mode)
{
    static auto fn = GetMainLibrarySymbol<RwTexture* (*)(RwTexture*, int)>("_Z22RwTextureSetFilterModeP9RwTexture19RwTextureFilterMode");
    return fn ? fn(tex, mode) : tex;
}

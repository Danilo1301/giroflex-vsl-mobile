#include "menuSZK/mszk.h"

#include "OldMenu.h"
#include "Menu.h"
#include "../Input.h"

#include <cmath>
#include <vector>

extern CVector2D* m_vecCachedPos; // toque em pixels da tela

namespace
{
    // um container por caixa, reaproveitados na mesma ordem (quem vem depois fica por cima)
    std::vector<mszk::IContainer*> s_cells;
    size_t s_used = 0;

    std::string Px(float value) { return std::to_string((int)std::lround(value)) + "px"; }
}

// Tela de 448 de altura, escala igual nos dois eixos e o ajuste horizontal Menu::m_MenuOffset
void OldMenu::GetScreenRect(CVector2D pos, CVector2D size, CVector2D& screenPos, CVector2D& screenSize)
{
    const CVector2D screen = Input::GetScreenSize();
    const float scale = screen.y / 448.0f;

    screenPos = CVector2D((pos.x + Menu::m_MenuOffset.x - 320.0f) * scale + screen.x / 2.0f, pos.y * scale);
    screenSize = CVector2D(size.x * scale, size.y * scale);
}

bool OldMenu::IsTouched(CVector2D pos, CVector2D size)
{
    CVector2D screenPos, screenSize;
    GetScreenRect(pos, size, screenPos, screenSize);
    return Input::IsPointInsideRect(*m_vecCachedPos, screenPos, screenSize);
}

void OldMenu::Begin() { s_used = 0; }

void OldMenu::Box(CVector2D pos, CVector2D size, CRGBA color)
{
    Box(pos, size, color, "", CRGBA(255, 255, 255));
}

void OldMenu::Box(CVector2D pos, CVector2D size, CRGBA color, const std::string& text, CRGBA textColor, eTextAlign align)
{
    if (!menuSZK) return;

    if (s_used == s_cells.size())
    {
        auto cell = menuSZK->GetMainContainer()->AddChild_I("giro_cell");
        cell->hideWhenPaused = true;
        // o menuSZK_v2 ordena por prioridade (sort instavel): uma por caixa mantem a ordem
        cell->SetPriority(100 + (int)s_cells.size());
        cell->fontStyle.size = 1.5f;
        cell->fontStyle.dropShadowPosition = 0;
        s_cells.push_back(cell);
    }

    auto cell = s_cells[s_used++];

    // o menuSZK_v2 desenha numa tela de 2400x1080 esticada para a tela inteira
    const CVector2D screen = Input::GetScreenSize();
    const float toMenuX = 2400.0f / screen.x, toMenuY = 1080.0f / screen.y;

    CVector2D screenPos, screenSize;
    GetScreenRect(pos, size, screenPos, screenSize);

    cell->visible = true;
    cell->style.left = Px(screenPos.x * toMenuX);
    cell->style.top = Px(screenPos.y * toMenuY);
    cell->style.width = Px(screenSize.x * toMenuX);
    cell->style.height = Px(screenSize.y * toMenuY);
    cell->style.backgroundColor = color;
    cell->style.backgroundColorClicked = color;

    cell->text = text;
    cell->fontStyle.color = textColor;

    if (align == eTextAlign::TEXT_ALIGN_LEFT)
    {
        cell->style.textHorizontalAlign = mszk::HorizontalAlign::Left;
        cell->fontStyle.align = mszk::ALIGN_LEFT;
    }
    else
    {
        cell->style.textHorizontalAlign = mszk::HorizontalAlign::Middle;
        cell->fontStyle.align = mszk::ALIGN_CENTER;
    }
}

void OldMenu::End()
{
    for (size_t i = s_used; i < s_cells.size(); i++) s_cells[i]->visible = false;
}

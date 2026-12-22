#pragma once

#include "Draw.h"

#include <string>

// Visual do menu antigo (CLEO) feito com containers do menuSZK_v2.
// Posicoes e tamanhos na escala do menu antigo (tela de 448 de altura).
namespace OldMenu
{
	// retangulo em pixels da tela, igual para desenho e toque
	void GetScreenRect(CVector2D pos, CVector2D size, CVector2D& screenPos, CVector2D& screenSize);
	bool IsTouched(CVector2D pos, CVector2D size);

	void Begin(); // chamar antes de desenhar; o que nao for desenhado ate o End some
	void Box(CVector2D pos, CVector2D size, CRGBA color);
	// caixa com texto; a caixa pode ser transparente (alpha 0)
	void Box(CVector2D pos, CVector2D size, CRGBA color, const std::string& text, CRGBA textColor, eTextAlign align = eTextAlign::TEXT_ALIGN_CENTER);
	void End();
}

#include "Draw.h"

#include "Log.h"

std::vector<DrawItem*> Draw::m_DrawItems;

void Draw::DrawBox(CVector2D pos, CVector2D size, CRGBA color)
{
    DrawItem* item = new DrawItem(eDrawType::BOX);
	//item->type = eDrawType::BOX;
	item->pos = pos;
	item->color = color;
	item->size = size;

	//Log::file << "Draw: DrawBox at (" << pos.x << ", " << pos.y << "), size " << size.x << ", " << size.y << ")" << std::endl;

	m_DrawItems.push_back(item);
}

void Draw::DrawBoxWithText(const std::string& key, int num1, int num2, CVector2D pos, CVector2D boxSize, CRGBA boxColor, CRGBA textColor, eTextAlign align)
{
	Draw::DrawBox(pos, boxSize, boxColor);

	CVector2D textPos = pos;
	textPos.y += boxSize.y / 2;

	if (align == eTextAlign::TEXT_ALIGN_CENTER)
	{
		textPos.x += boxSize.x / 2;
	}

	if (align == eTextAlign::TEXT_ALIGN_RIGHT)
	{
		textPos.x += boxSize.x;
		
	}

	Draw::DrawText(key, num1, num2, textPos, textColor, align);
}

void Draw::DrawBoxWithText(const std::string& key, int num1, int num2, CVector2D pos, CVector2D boxSize, CRGBA boxColor, CRGBA textColor)
{
	Draw::DrawBoxWithText(key, num1, num2, pos, boxSize, boxColor, textColor, eTextAlign::TEXT_ALIGN_CENTER);
}

void Draw::DrawText(const std::string& key, int num1, int num2, CVector2D pos, CRGBA color, eTextAlign align)
{
	DrawItem* item = new DrawItem(eDrawType::TEXT);
	//item->type = eDrawType::TEXT;
	item->textAlign = align;
	item->key = key;
	item->num1 = num1;
	item->num2 = num2;
	item->pos = pos;
	item->color = color;

	//Log::file << "Draw: DrawText " << key << ", nums " << num1 << " and " << num2 << ", at (" << pos.x << ", " << pos.y << ")" << std::endl;

	m_DrawItems.push_back(item);
}

void Draw::DrawText(const std::string& key, int num1, int num2, CVector2D pos, CRGBA color)
{
	DrawText(key, num1, num2, pos, color, eTextAlign::TEXT_ALIGN_CENTER);
}

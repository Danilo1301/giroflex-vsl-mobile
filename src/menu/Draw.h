#pragma once

#include <string>
#include <vector>

#include "pch.h"


#include "menu/MenuStructs.h"

enum eDrawType {
	BOX,
	TEXT
};

enum eTextAlign {
	TEXT_ALIGN_LEFT,
	TEXT_ALIGN_CENTER,
	TEXT_ALIGN_RIGHT
};

class DrawItem {
public:
	eDrawType type = eDrawType::BOX;
	eTextAlign textAlign = eTextAlign::TEXT_ALIGN_CENTER;
	std::string key; // chave de texto (Localization)
	int num1 = 0;
	int num2 = 0;
	CVector2D pos = { 0, 0 };
	CVector2D size = { 0, 0 };
	CRGBA color = { 255, 255, 255, 255 };

	DrawItem(eDrawType type)
	{
		this->type = type;
	}

	~DrawItem() {};
};

class Draw {
public:
	static std::vector<DrawItem*> m_DrawItems;

    static void DrawBox(CVector2D pos, CVector2D size, CRGBA color);
	static void DrawText(const std::string& key, int num1, int num2, CVector2D pos, CRGBA color, eTextAlign align);
	static void DrawText(const std::string& key, int num1, int num2, CVector2D pos, CRGBA color);
	static void DrawBoxWithText(const std::string& key, int num1, int num2, CVector2D pos, CVector2D boxSize, CRGBA boxColor, CRGBA textColor, eTextAlign align);
	static void DrawBoxWithText(const std::string& key, int num1, int num2, CVector2D pos, CVector2D boxSize, CRGBA boxColor, CRGBA textColor);
};
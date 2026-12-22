#pragma once

#include "Draw.h"

#include <functional>
#include <string>
#include <vector>

enum eItemType_old {
	ITEM_TEXT_old,
	ITEM_BUTTON_old,
	ITEM_OPTIONS_old,
	ITEM_INT_RANGE_old,
	ITEM_FLOAT_RANGE_old,
	CHECKBOX_old
};

struct Option_old
{
	std::string key;
	int num1 = 0;
	int num2 = 0;
	std::string customText; // texto sem traducao (nome de pattern, objeto...)
};

struct ColorIndicator_old
{
	CRGBA* color;
};

template<class T>
class ValueRange {
public:
	T* value = NULL;
	T min = 0;
	T max = 255;
	T addBy = 1;
};

// Descricao de um item; a janela desenha e trata o toque (ver Window.cpp)
class Item {
public:
	DrawItem* box = new DrawItem(eDrawType::BOX);
	DrawItem* text = new DrawItem(eDrawType::TEXT);
	DrawItem* label = new DrawItem(eDrawType::TEXT);

	std::vector<Option_old> options;
	std::vector<ColorIndicator_old> colorIndicators;

	int optionsValue = 0;

	ValueRange<int> intValueRange;
	ValueRange<float> floatValueRange;

	bool* pCheckBoxBool = NULL;
	bool tmpCheckBoxBool = false;

	bool holdToChange = false;

	eItemType_old type;

	std::function<void()> onClick;
	std::function<void()> onValueChange;

	std::string customText;             // texto sem traducao (vazio = usa a chave)
	std::function<std::string()> getText; // texto dinamico (tem prioridade)

	CVector2D position = { 0, 0 };
	bool useFullWidth = false;

	Item(eItemType_old type) : type(type) {}

	void AddColorIndicator(CRGBA* color) { colorIndicators.push_back({ color }); }

	void AddOption(const std::string& key, int num1 = 0, int num2 = 0) { options.push_back({ key, num1, num2, "" }); }
	void AddRawOption(const std::string& str) { options.push_back({ "", 0, 0, str }); }

	std::string GetDisplayText() const;
};

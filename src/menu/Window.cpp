// Janelas do menu de adaptacao: mesmas posicoes, cores e toque do menu antigo,
// desenhadas com containers do menuSZK_v2 (OldMenu).
#include "Menu.h"
#include "OldMenu.h"
#include "../Input.h"
#include "../Localization.h"

#include <algorithm>
#include <cmath>

CVector2D Window::m_DefaultWindowPosition = CVector2D(200, 200);
float Window::m_DefaultWindowWidth = 320.0f;

static constexpr float kTitleHeight = 20.0f;
static constexpr float kPadding = 2.0f;
static constexpr float kArrowWidth = 50.0f;

static const CRGBA kWhite(255, 255, 255);
static const CRGBA kBlack(0, 0, 0);

std::string Item::GetDisplayText() const
{
	if (getText) return getText();
	if (!customText.empty()) return customText;

	const bool usesText = type == eItemType_old::ITEM_BUTTON_old || type == eItemType_old::ITEM_TEXT_old;
	const DrawItem* d = usesText ? text : label;
	return Localization::Get(d->key, d->num1, d->num2);
}

static bool IsRange(const Item* item)
{
	return item->type == eItemType_old::ITEM_OPTIONS_old
		|| item->type == eItemType_old::ITEM_INT_RANGE_old
		|| item->type == eItemType_old::ITEM_FLOAT_RANGE_old;
}

Window::Window()
{
	width = m_DefaultWindowWidth;

	btnLeft->onClick = [this]() { page = std::max(page - 1, 0); };
	btnRight->onClick = [this]() { page = std::min(page + 1, GetMaxPages() - 1); };

	// evita clicar sem querer num item da janela que acabou de abrir
	waitingForTouchRelease = Input::isTouchPressed;
}

Item* Window::AddItem(Item* item)
{
	items.push_back(item);
	return item;
}

Item* Window::AddButton(const std::string& key, int num1, int num2, CRGBA color)
{
	Item* item = new Item(eItemType_old::ITEM_BUTTON_old);
	item->text->key = key;
	item->text->num1 = num1;
	item->text->num2 = num2;
	item->box->color = color;
	item->box->size = { 200, 35 };
	item->useFullWidth = true;
	return AddItem(item);
}

Item* Window::AddButton(const std::string& key) { return AddButton(key, 0, 0, Menu::GetStyle()->COLOR_BUTTON_DEFAULT); }
Item* Window::AddButton(const std::string& key, int num1, int num2) { return AddButton(key, num1, num2, Menu::GetStyle()->COLOR_BUTTON_DEFAULT); }
Item* Window::AddButton(const std::string& key, CRGBA color) { return AddButton(key, 0, 0, color); }

Item* Window::AddCheckbox(const std::string& key, bool* value)
{
	Item* item = new Item(eItemType_old::CHECKBOX_old);
	item->label->key = key;
	item->pCheckBoxBool = value ? value : &item->tmpCheckBoxBool;
	item->box->size = { 200, 35 };
	item->useFullWidth = true;
	item->onClick = [item]() {
		*item->pCheckBoxBool = !*item->pCheckBoxBool;
		if (item->onValueChange) item->onValueChange();
	};
	return AddItem(item);
}

Item* Window::AddText(const std::string& key, int num1, int num2, CRGBA color)
{
	Item* item = new Item(eItemType_old::ITEM_TEXT_old);
	item->text->key = key;
	item->text->num1 = num1;
	item->text->num2 = num2;
	item->text->color = color;
	item->box->size = { 200, 25 };
	item->useFullWidth = true;
	return AddItem(item);
}

Item* Window::AddText(const std::string& key) { return AddText(key, 0, 0, CRGBA(255, 255, 255)); }

Item* Window::AddOptions(const std::string& key)
{
	Item* item = new Item(eItemType_old::ITEM_OPTIONS_old);
	item->label->key = key;
	item->box->color = CRGBA(120, 120, 120);
	item->box->size = { 178, 35 };
	return AddItem(item);
}

Item* Window::AddFloatRange(const std::string& key, float* value, float min, float max, float addBy)
{
	Item* item = new Item(eItemType_old::ITEM_FLOAT_RANGE_old);
	item->label->key = key;
	item->floatValueRange = { value, min, max, addBy };
	item->holdToChange = true;
	item->box->color = CRGBA(120, 120, 120);
	item->box->size = { 150, 35 };
	return AddItem(item);
}

Item* Window::AddIntRange(const std::string& key, int* value, int min, int max, int addBy)
{
	Item* item = new Item(eItemType_old::ITEM_INT_RANGE_old);
	item->label->key = key;
	item->intValueRange = { value, min, max, addBy };
	item->holdToChange = true;
	item->box->color = CRGBA(120, 120, 120);
	item->box->size = { 150, 35 };
	return AddItem(item);
}

int Window::GetMaxPages() const
{
	return std::max((int)std::ceil((float)items.size() / (float)maxItemsPerPage), 1);
}

// botoes ao lado da janela: paginas e fechar
bool Window::GetSideButton(const Item* button, CVector2D& pos, CVector2D& size) const
{
	if (!showPageControls) return false;

	size = CVector2D(40, 40);
	if (button == btnLeft)
	{
		pos = CVector2D(position.x - 20.0f - size.x, position.y + 20.0f);
		return page > 0;
	}

	if (button == btnRight)
	{
		pos = CVector2D(position.x + width + 20.0f, position.y + 20.0f);
		return page < GetMaxPages() - 1;
	}

	size = CVector2D(80, 40);
	pos = CVector2D(position.x + width + 20.0f, position.y + 80.0f);
	return parentWindow != NULL;
}

// posiciona os itens da pagina atual (usado no toque e no desenho)
std::vector<Item*> Window::LayoutItems()
{
	std::vector<Item*> pageItems;

	float y = position.y + kTitleHeight;
	const size_t start = (size_t)(page * maxItemsPerPage);

	for (size_t i = start; i < items.size() && i < start + (size_t)maxItemsPerPage; i++)
	{
		Item* item = items[i];

		if (item->useFullWidth) item->box->size.x = width - kPadding * 2;

		item->position = CVector2D(position.x + width - item->box->size.x - kPadding, y + kPadding);
		y += item->box->size.y + kPadding * 2;

		pageItems.push_back(item);
	}

	return pageItems;
}

static void UpdateRange(Item* item)
{
	const CVector2D arrow(kArrowWidth, item->box->size.y);
	const CVector2D right(item->position.x + item->box->size.x - arrow.x, item->position.y);

	const bool touching = item->holdToChange ? Input::isTouchPressed : Input::hasTouchBeenPressedThisFrame;
	if (!touching) return;

	int direction = 0;
	if (OldMenu::IsTouched(item->position, arrow)) direction = -1;
	if (OldMenu::IsTouched(right, arrow)) direction = 1;
	if (!direction) return;

	bool changed = false;

	if (item->type == eItemType_old::ITEM_FLOAT_RANGE_old)
	{
		auto& r = item->floatValueRange;
		const float prev = *r.value;
		*r.value = std::clamp(*r.value + r.addBy * direction, r.min, r.max);
		changed = *r.value != prev;
	}
	else
	{
		const bool isOptions = item->type == eItemType_old::ITEM_OPTIONS_old;
		auto& r = item->intValueRange;
		int* value = isOptions ? &item->optionsValue : r.value;
		const int min = isOptions ? 0 : r.min;
		const int max = isOptions ? (int)item->options.size() - 1 : r.max;
		const int add = isOptions ? 1 : r.addBy;
		if (max < min) return;

		const int prev = *value;
		*value = std::clamp(*value + add * direction, min, max);
		changed = *value != prev;
	}

	if (changed && item->onValueChange) item->onValueChange();
}

void Window::Update()
{
	if (!visible || canBeRemoved) return;

	if (waitingForTouchRelease)
	{
		if (!Input::isTouchPressed && !Input::hasTouchBeenReleasedThisFrame) waitingForTouchRelease = false;
		return;
	}

	const bool released = Input::hasTouchBeenReleasedThisFrame;

	for (Item* button : { btnLeft, btnRight, btnBack })
	{
		CVector2D pos, size;
		if (!released || !GetSideButton(button, pos, size) || !OldMenu::IsTouched(pos, size)) continue;

		if (button == btnBack && !button->onClick) GoToPrevWindow();
		else if (button->onClick) button->onClick();
		return;
	}

	for (Item* item : LayoutItems())
	{
		if (IsRange(item)) UpdateRange(item);
		else if (released && item->onClick && OldMenu::IsTouched(item->position, item->box->size))
		{
			item->onClick();
			return;
		}
	}
}

static std::string RangeValueText(const Item* item)
{
	if (item->type == eItemType_old::ITEM_INT_RANGE_old) return std::to_string(*item->intValueRange.value);

	// o menu antigo mostrava os decimais multiplicados por 100
	if (item->type == eItemType_old::ITEM_FLOAT_RANGE_old)
		return std::to_string((int)std::floor(*item->floatValueRange.value * 100.0f));

	if (item->optionsValue < 0 || item->optionsValue >= (int)item->options.size()) return "";

	const auto& o = item->options[item->optionsValue];
	return o.customText.empty() ? Localization::Get(o.key, o.num1, o.num2) : o.customText;
}

static void DrawCells(const Item* item)
{
	const CVector2D pos = item->position;
	const CVector2D size = item->box->size;

	if (item->type == eItemType_old::ITEM_BUTTON_old)
	{
		CRGBA color = item->box->color;
		if (Input::isTouchPressed && OldMenu::IsTouched(pos, size)) color = CRGBA(50, 50, 50);

		OldMenu::Box(pos, size, color, item->GetDisplayText(), item->text->color);
	}
	else if (item->type == eItemType_old::ITEM_TEXT_old)
	{
		OldMenu::Box(pos, size, CRGBA(0, 0, 0, 0), item->GetDisplayText(), item->text->color);
	}
	else if (IsRange(item))
	{
		const CVector2D arrow(kArrowWidth, size.y);

		OldMenu::Box(pos, size, item->box->color, RangeValueText(item), kBlack);
		OldMenu::Box(pos, arrow, kWhite, "<", kBlack);
		OldMenu::Box(CVector2D(pos.x + size.x - arrow.x, pos.y), arrow, kWhite, ">", kBlack);
	}

	// quadradinhos de cor e checkbox, da direita para a esquerda
	const float side = size.y - kPadding * 2;
	CVector2D square(pos.x + size.x - side - kPadding, pos.y + kPadding);

	for (const auto& indicator : item->colorIndicators)
	{
		OldMenu::Box(square, CVector2D(side, side), *indicator.color);
		square.x -= side + kPadding;
	}

	if (item->type == eItemType_old::CHECKBOX_old)
	{
		OldMenu::Box(square, CVector2D(side, side), kBlack);
		OldMenu::Box(square + CVector2D(2, 2), CVector2D(side - 4, side - 4),
			*item->pCheckBoxBool ? kWhite : CRGBA(51, 51, 51));
	}
}

void Window::Draw()
{
	if (!visible || canBeRemoved) return;

	auto style = Menu::GetStyle();

	OldMenu::Box(position, CVector2D(width, kTitleHeight), style->COLOR_TITLE_BOX,
		Localization::Get(titleKey), kWhite, eTextAlign::TEXT_ALIGN_LEFT);

	for (Item* button : { btnLeft, btnRight, btnBack })
	{
		CVector2D pos, size;
		if (!GetSideButton(button, pos, size)) continue;

		const std::string text = button == btnLeft ? "<" : button == btnRight ? ">" : Localization::Get("close");
		OldMenu::Box(pos, size, style->COLOR_BACKGROUND, text, kWhite);
	}

	for (Item* item : LayoutItems())
	{
		OldMenu::Box(CVector2D(position.x, item->position.y - kPadding),
			CVector2D(width, item->box->size.y + kPadding * 2), style->COLOR_BACKGROUND);

		// botoes e textos escrevem dentro da propria caixa; os outros tem o nome a esquerda
		if (item->type != eItemType_old::ITEM_BUTTON_old && item->type != eItemType_old::ITEM_TEXT_old)
		{
			OldMenu::Box(CVector2D(position.x, item->position.y), CVector2D(width, item->box->size.y),
				CRGBA(0, 0, 0, 0), item->GetDisplayText(), item->label->color, eTextAlign::TEXT_ALIGN_LEFT);
		}

		DrawCells(item);
	}
}

void Window::GoToPrevWindow()
{
	if (!parentWindow) return;
	parentWindow->visible = true;
	RemoveThisWindow();
}

void Window::RemoveThisWindow()
{
	canBeRemoved = true;
}

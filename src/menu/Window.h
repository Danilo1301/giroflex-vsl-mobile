#pragma once

#include "Item.h"


// Mesma API e layout do menu antigo (ver Window.cpp e OldMenu).
// position/width estao na escala do menu antigo.
class Window {
public:
	static CVector2D m_DefaultWindowPosition;
	static float m_DefaultWindowWidth;

	std::vector<Item*> items;

	float width;

	std::string titleKey;
	CVector2D position = { 0, 0 };

	Window* parentWindow = NULL;

	Item* btnLeft = new Item(eItemType_old::ITEM_BUTTON_old);
	Item* btnRight = new Item(eItemType_old::ITEM_BUTTON_old);
	Item* btnBack = new Item(eItemType_old::ITEM_BUTTON_old);

	int page = 0;
	bool waitingForTouchRelease = false;

	bool visible = true;

	int maxItemsPerPage = 5; // limite de itens por pagina
	bool showPageControls = false;

	bool canBeRemoved = false;

	Window();

	Item* AddItem(Item* item);
	// os textos sao chaves de traducao; para texto sem traducao use item->customText
	Item* AddButton(const std::string& key, int num1, int num2, CRGBA color);
	Item* AddButton(const std::string& key);
	Item* AddButton(const std::string& key, int num1, int num2);
	Item* AddButton(const std::string& key, CRGBA color);
	Item* AddCheckbox(const std::string& key, bool* value);
	Item* AddText(const std::string& key, int num1, int num2, CRGBA color);
	Item* AddText(const std::string& key);
	Item* AddOptions(const std::string& key);
	Item* AddFloatRange(const std::string& key, float* value, float min, float max, float addBy);
	Item* AddIntRange(const std::string& key, int* value, int min, int max, int addBy);

	void Update(); // toque
	void Draw();

	void GoToPrevWindow();
	void RemoveThisWindow();

private:
	int GetMaxPages() const;
	bool GetSideButton(const Item* button, CVector2D& pos, CVector2D& size) const;
	std::vector<Item*> LayoutItems();
};

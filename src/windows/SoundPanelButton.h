#pragma once

#include "../pch.h"
#include "../menu/Draw.h"

namespace mszk { struct IWidget; struct IContainer; }

class SoundPanelButton
{
public:
	CVector2D position = { 0, 0 };
	CVector2D size = { 50.0f, 50.0f };

	int priority = 2; // maior fica por cima
	int image = 0; // 1..8 = assets/panel/gtxdN.png; 0 = caixa colorida
	DrawItem text = DrawItem(eDrawType::TEXT);

	CRGBA color = CRGBA(255, 255, 255);
	CRGBA activeColor = CRGBA(255, 0, 0);

	CRGBA outlineColor = CRGBA(255, 0, 0);
	bool drawOutline = false;

	bool isPointerOver = false;
	bool isPressed = false;

	bool canBeActivated = true;
	bool isActive = false;
	bool prevIsActive = false;

	bool activeOnHold = false;

	bool blinkOnActive = false;

	bool blink = false;
	float blinkState = 0.0f;

	std::function<void()> onClick;
	std::function<void()> onPressBegin;
	std::function<void()> onPressEnd;
	std::function<void(bool isActive)> onIsActiveChange;

	SoundPanelButton();

	void Update(int dt);
	void Sync(bool visible); // cria/atualiza o widget do menuSZK_v2
	void Destroy();

private:
	mszk::IWidget* widget = nullptr;
	mszk::IContainer* fill = nullptr;  // miolo da caixa com contorno
	mszk::IContainer* label = nullptr; // texto por cima (ex: numero da sirene)
};
#include "menuSZK/mszk.h"

#include "SoundPanelButton.h"

#include "../Localization.h"
#include "../ModConfig.h"
#include "../menu/OldMenu.h"

#include "../Input.h"

SoundPanelButton::SoundPanelButton()
{

}

void SoundPanelButton::Update(int dt)
{
	//input
	isPointerOver = OldMenu::IsTouched(position, size);

	if (isPointerOver)
	{
		if (Input::hasTouchBeenReleasedThisFrame)
		{
			if (canBeActivated && !activeOnHold)
			{
				isActive = !isActive;
			}

			if (onClick) onClick();
		}

		if (Input::isTouchPressed)
		{
			if (!isPressed)
			{
				isPressed = true;
				if (onPressBegin) onPressBegin();
			}
		}

		if (activeOnHold) isActive = Input::isTouchPressed;
	}

	if (!isPointerOver && activeOnHold)
	{
		isActive = false;
	}

	if (!isPointerOver || !Input::isTouchPressed)
	{
		if (isPressed)
		{
			isPressed = false;
			if (onPressEnd) onPressEnd();
		}
	}

	//


	//
	if (blinkOnActive) blink = isActive;

	//blink
	blinkState += 0.004f * dt;
	if (blinkState >= 1.0f) blinkState = 0.0f;

	if (prevIsActive != isActive)
	{
		if (onIsActiveChange) onIsActiveChange(isActive);
	}
	prevIsActive = isActive;
}

static std::string Px(float value) { return std::to_string((int)std::lround(value)) + "px"; }

static void SetRect(mszk::IContainer* c, float x, float y, float w, float h)
{
	c->style.left = Px(x);
	c->style.top = Px(y);
	c->style.width = Px(w);
	c->style.height = Px(h);
}

void SoundPanelButton::Sync(bool visible)
{
	if (!menuSZK) return;

	if (!widget)
	{
		if (!visible) return;

		const std::string file = image ? "gtxd" + std::to_string(image) : "box";
		widget = menuSZK->CreateWidget(0, 0, size.x, ModConfig::GetConfigFolder() + "/assets/panel/" + file + ".png", "");

		auto root = widget->GetContainer();
		root->SetPriority(priority);
		if (drawOutline) fill = root->AddChild_I("giro_fill");

		label = root->AddChild_I("giro_text");
		label->style.width = "100%";
		label->style.height = "100%";
		label->style.textHorizontalAlign = mszk::HorizontalAlign::Middle;
		label->fontStyle.align = mszk::ALIGN_CENTER;
	}

	widget->SetVisible(visible);
	if (!visible) return;

	// o menuSZK_v2 desenha numa tela de 2400x1080 esticada para a tela inteira
	const CVector2D screen = Input::GetScreenSize();
	const float toMenuX = 2400.0f / screen.x, toMenuY = 1080.0f / screen.y;

	CVector2D pos, rect;
	OldMenu::GetScreenRect(position, size, pos, rect);
	const float w = rect.x * toMenuX, h = rect.y * toMenuY;

	auto root = widget->GetContainer();
	SetRect(root, pos.x * toMenuX, pos.y * toMenuY, w, h);

	const CRGBA bgColor = isActive ? activeColor : color;

	if (fill)
	{
		CRGBA outline = outlineColor;
		if (blink)
		{
			outline = CRGBA(
				ucharIntensity(outline.r, blinkState),
				ucharIntensity(outline.g, blinkState),
				ucharIntensity(outline.b, blinkState)
			);
		}

		const float border = 3.0f * screen.y / 448.0f; // 3 unidades do jogo, em pixels
		const float bx = border * toMenuX, by = border * toMenuY;
		root->style.imageColor = outline;
		SetRect(fill, bx, by, w - bx * 2, h - by * 2);
		fill->style.backgroundColor = bgColor;
		fill->style.backgroundColorClicked = bgColor;
	}
	else
	{
		root->style.imageColor = bgColor;
	}

	label->text = text.key.empty() || text.color.a == 0 ? "" : Localization::Get(text.key, text.num1, text.num2);
	label->fontStyle.color = text.color;
}

void SoundPanelButton::Destroy()
{
	if (!widget) return;

	widget->SetVisible(false);
	widget->Destroy();

	widget = nullptr;
	fill = nullptr;
	label = nullptr;
}

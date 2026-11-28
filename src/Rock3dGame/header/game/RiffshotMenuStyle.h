#pragma once

#include "game/Menu.h"
#include "graph/Engine.h"
#include "gui/GUI.h"

namespace r3d
{

namespace game
{

namespace riffshotui
{

const D3DXCOLOR cBackground = D3DXCOLOR(0xff080b19);
const D3DXCOLOR cPanel = D3DXCOLOR(0xee10131f);
const D3DXCOLOR cPanelSelected = D3DXCOLOR(0xff401322);
const D3DXCOLOR cAccent = D3DXCOLOR(0xffff315a);
const D3DXCOLOR cText = D3DXCOLOR(0xffd8dce6);
const D3DXCOLOR cTextSelected = D3DXCOLOR(0xffffffff);
const D3DXCOLOR cMuted = D3DXCOLOR(0xff8792a8);

inline void SetSolidMaterial(gui::Material* material, const D3DXCOLOR& color)
{
	if (!material)
		return;

	material->GetSampler().SetTex(NULL);
	material->SetBlending(gui::Material::bmTransparency);
	material->SetColor(color);
}

inline void StylePanel(gui::PlaneFon* panel, const D3DXCOLOR& color = cPanel)
{
	if (panel)
		SetSolidMaterial(&panel->GetMaterial(), color);
}

inline void StyleButton(gui::Button* button)
{
	if (!button)
		return;

	SetSolidMaterial(button->GetOrCreateFon(), cPanel);
	SetSolidMaterial(button->GetOrCreateSel(), cPanelSelected);
	button->SetStyle(gui::Button::bsSelAnim);
	button->GetOrCreateTextMaterial()->SetColor(cText);
	button->GetOrCreateTextSelMaterial()->SetColor(cTextSelected);
}

inline void StyleStepper(Menu* menu, gui::StepperBox* stepper)
{
	if (!menu || !stepper)
		return;

	SetSolidMaterial(stepper->GetOrCreateBg(), cPanel);
	SetSolidMaterial(stepper->GetOrCreateArrow(), cPanel);
	SetSolidMaterial(stepper->GetOrCreateArrowSel(), cAccent);
	stepper->GetOrCreateText()->SetColor(cText);
	stepper->SetFont(menu->GetFont("Small"));

	gui::Button* left = stepper->GetLeft();
	gui::Button* right = stepper->GetRight();
	StyleButton(left);
	StyleButton(right);
	if (left)
	{
		left->SetFont(menu->GetFont("Header"));
		left->SetText("<");
	}
	if (right)
	{
		right->SetFont(menu->GetFont("Header"));
		right->SetText(">");
	}
}

inline void StyleVolumeBar(Menu* menu, gui::VolumeBar* volumeBar)
{
	if (!menu || !volumeBar)
		return;

	SetSolidMaterial(&volumeBar->GetBack(), cPanel);
	SetSolidMaterial(&volumeBar->GetFront(), cAccent);
	SetSolidMaterial(volumeBar->GetOrCreateArrow(), cPanel);
	SetSolidMaterial(volumeBar->GetOrCreateArrowSel(), cAccent);

	gui::Button* left = volumeBar->GetLeft();
	gui::Button* right = volumeBar->GetRight();
	StyleButton(left);
	StyleButton(right);
	if (left)
	{
		left->SetFont(menu->GetFont("Header"));
		left->SetText("-");
	}
	if (right)
	{
		right->SetFont(menu->GetFont("Header"));
		right->SetText("+");
	}
}

inline void StyleScrollButton(Menu* menu, gui::Button* button, bool up)
{
	if (!menu || !button)
		return;

	StyleButton(button);
	button->SetFont(menu->GetFont("Header"));
	button->SetText(up ? "^" : "v");
}

}

}

}

#pragma once

namespace DisplayFont
{
	const enFontType TYPE = enFontType::Rounded;
	const float SCALE = 0.5f;

	void Apply(FontRender& font, const wchar_t* text, float scale);
	float MeasureWidth(const wchar_t* text, float scale);
	float MeasureCenterX(const wchar_t* text, float scale);
}

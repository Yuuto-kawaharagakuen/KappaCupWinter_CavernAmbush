#include "stdafx.h"
#include "DisplayFont.h"
#include <fstream>
#include <unordered_map>

namespace
{
	const char* const FONT_PATH = "Assets/font/myfile_rounded.spritefont";
	const char FONT_MAGIC[] = "DXTKfont";

	struct GlyphMetrics
	{
		float xOffset;
		float width;
		float xAdvance;
	};

	const std::unordered_map<wchar_t, GlyphMetrics>& GetGlyphs()
	{
		static std::unordered_map<wchar_t, GlyphMetrics> glyphs;
		static bool isLoaded = false;
		if (isLoaded) {
			return glyphs;
		}
		isLoaded = true;
		std::ifstream file(FONT_PATH, std::ios::binary);
		char magic[8] = {};
		file.read(magic, sizeof(magic));
		if (!file || memcmp(magic, FONT_MAGIC, sizeof(magic)) != 0) {
			return glyphs;
		}
		uint32_t count = 0;
		file.read(reinterpret_cast<char*>(&count), sizeof(count));
		for (uint32_t i = 0; i < count && file; i++) {
			uint32_t character = 0;
			int32_t rect[4] = {};
			float offsets[3] = {};
			file.read(reinterpret_cast<char*>(&character), sizeof(character));
			file.read(reinterpret_cast<char*>(rect), sizeof(rect));
			file.read(reinterpret_cast<char*>(offsets), sizeof(offsets));
			glyphs[static_cast<wchar_t>(character)] = { offsets[0], static_cast<float>(rect[2] - rect[0]), offsets[2] };
		}
		return glyphs;
	}
}

namespace DisplayFont
{
	void Apply(FontRender& font, const wchar_t* text, float scale)
	{
		font.SetFontType(TYPE);
		font.SetText(text);
		font.SetScale(scale);
	}

	float MeasureWidth(const wchar_t* text, float scale)
	{
		const auto& glyphs = GetGlyphs();
		float x = 0.0f;
		float right = 0.0f;
		for (const wchar_t* c = text; *c != L'\0'; c++) {
			if (*c == L'\n') {
			x = 0.0f;
			continue;
		}
		auto it = glyphs.find(*c);
			if (it == glyphs.end()) {
				continue;
			}
			x = max(0.0f, x + it->second.xOffset);
			right = max(right, x + it->second.width);
			x += it->second.width + it->second.xAdvance;
		}
		return right * scale;
	}

	float MeasureCenterX(const wchar_t* text, float scale)
	{
		return -MeasureWidth(text, scale) * 0.5f;
	}
}

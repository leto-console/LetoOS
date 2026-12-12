/**
 * @brief GlyphFont.hpp
 * @date Dec 12, 2026
 * @author Rakhimov T.
 */

#pragma once

#include "LetoOSExport.h"

#include <stdint.h>

#include <LetoAPI_V1/LetoAPI_V1_Def.h>
#include <LetoAPI_V1/Font/LetoFont_V1_Types.h>
#include <Data/StaticList.hpp>

#include <LetoOS/Graphics/GlyphData.hpp>

enum GLYPH_FONT_PLACE : uint8_t
{
	GFP_NONE = 0,
	GFP_BUILD_IN,	///< Built-in font
	GFP_IMPORTED	///< Imported font
};

constexpr size_t TABLE_ASCII_SIZE = 16 * 6;
constexpr size_t TABLE_RUS_SIZE = 16 * 4 + 2;

class LETO_OS_EXPORT GlyphFont : public LetoHandleImpl<GlyphFont, LetoFont_V1>
{
public:
	constexpr GlyphFont(uint8_t height, uint8_t type, uint8_t place,
		const GlyphData (&ascii)[TABLE_ASCII_SIZE],
		const GlyphData (&russian)[TABLE_RUS_SIZE]) 
		: height{ height }, type{ type }, place{ place }, ascii{ ascii }, russian{ russian } 
	{
	}

	static const GlyphFont* Find(uint8_t height, uint8_t type)
	{
		// TODO: Add sorting and binary search
		for (const GlyphFont* font : GlobalFonts())
		{
			if (font->height == height &&
				font->type == type)
				return font;
		}
		return nullptr;
	}

	void Init() const
	{
		if (place == GFP_BUILD_IN)
			GlobalFonts().push_back(this);
	}

	uint8_t GetHeight() const { return height; }
	uint8_t GetType() const { return type; }

	GlyphData GetUTF8(uint8_t symbol1, uint8_t symbol2 = 0) const
	{
		if (symbol2)
		{
			switch (symbol1)
			{
			case 208:
			{
				if (symbol2 >= 144 && symbol2 <= 191)
					return russian[symbol2-144];
				if (symbol2 == 129)
					return russian[64];
				break;
			}
			case 209:
			{
				if (symbol2 >= 128 && symbol2 <= 143)
					return russian[0x30 + (symbol2-128)];
				if (symbol2 == 145)
					return russian[65];
				break;
			}
			default:
				break;
			}
		}
		else if (symbol1 >= 32 && symbol1 <= 126)
		{
			return ascii[symbol1-32];
		}

		return GlyphData{};
	}

protected:
	static StaticList<const GlyphFont*, 16>& GlobalFonts()
	{
		static StaticList<const GlyphFont*, 16> global_fonts;
		return global_fonts;
	}

	const uint8_t height, type, place;

	const GlyphData (&ascii)[TABLE_ASCII_SIZE];
	const GlyphData (&russian)[TABLE_RUS_SIZE];
};

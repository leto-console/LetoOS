#include "Make.hpp"

#include <cstdio>
#include <cstdarg>

// ====================================================================================================

#include <Graphics/DefaultFont.hpp>
#include <Graphics/Fonts/mono_6x6/mono_6x6_font.hpp>

static const GlyphFont& default_font = Mono_6x6_Font;

static const LetoFont_V1* GetFont(uint32_t width, uint32_t height, uint32_t type)
{
    if (width == 8 && height == 8) return IFont::ToHandle(&Default_Font_8x8);
    if (width == 7 && height == 7) return IFont::ToHandle(type == 1 ? &Default_Font_7x7_small : &Default_Font_7x7);

    // Шрифт по умолчанию, если шрифт не найден
    return IFont::ToHandle(&Default_Font_8x8);
}

static const LetoFont_V1* FindFont(uint8_t height, LetoFont_V1_Type type)
{
    const GlyphFont* find_font = GlyphFont::Find(height, type);
    
    return GlyphFont::ToHandle(find_font ? find_font : &default_font);
}

static uint8_t GetHeight(const LetoFont_V1* font)
{
    const GlyphFont& impl_font = font ? *GlyphFont::FromHandle(font) : default_font;    
    return impl_font.GetHeight();
}

static uint8_t GetType(const LetoFont_V1* font)
{
    const GlyphFont& impl_font = font ? *GlyphFont::FromHandle(font) : default_font;    
    return impl_font.GetType();
}

static const LetoFont_V1* GetDefaultFont()
{
    return GlyphFont::ToHandle(&default_font);
}

// ====================================================================================================

const FontAPI_V1* Make_FontAPI()
{
    static const FontAPI_V1 api
    {
        &GetFont,
        &FindFont,
        &GetHeight,
        &GetType,
        &GetDefaultFont
    };
    
    return &api;
}

#include "base_7x7_font.hpp"
#include "sources/base_7x7_ascii.h"
#include "sources/base_7x7_rus.h"

const GlyphFont Base_7x7_Font
(
    7, 
    LFT_V1_BASE_NORMAL, 
    GFP_BUILD_IN,
    __glyph_base_7x7_ascii__,
    __glyph_base_7x7_rus__
);

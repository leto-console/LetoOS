/**
 * @file UI_BottomBar.hpp
 * @date Dec 15, 2026
 * @author Rakhimov T.
 */

#pragma once

#include "LetoOSExport.h"

#include <LetoUI/Base/UI_Object.hpp>

#include <LetoOS/UI/UI_ButtonPrompt.hpp>

NEW_LETO_UI_BEGIN

class LETO_OS_EXPORT UI_BottomBar : public UI_Object
{
public:
    UI_BottomBar(UI_Object* parent, int height);

    UI_ButtonPrompt left;
    UI_ButtonPrompt right;
};

NEW_LETO_UI_END

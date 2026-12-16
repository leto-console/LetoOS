/**
 * @file TopBar.hpp
 * @date Dec 15, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <LetoUI/Base/UI_Object.hpp>
#include <LetoOS/Auth/Account.hpp>

NEW_LETO_UI_BEGIN

class UI_TopBar : public UI_Object
{
public:
    UI_TopBar(UI_Object* parent);

protected:
    Account account{};
    const LetoBitmap_V1* avatar{};
    LetoBitmap_V1* outline{};

    void ObjectDraw(LetoScreen_V1 *screen) override;
};

NEW_LETO_UI_END

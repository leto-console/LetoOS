/**
 * @file UI_RoundedButton.hpp
 * @date Dec 15, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <LetoUI/Base/UI_Object.hpp>
#include <LetoUI/Geometry/UI_Circle.hpp>
#include <LetoUI/Text/UI_Label.hpp>

NEW_LETO_UI_BEGIN

class UI_RoundedButton : public UI_Object
{
public:
    UI_RoundedButton(Point2_i size = {}, UI_Object* parent = nullptr);

    void SetText(StaticTextView text);

    void SetPressed(bool pressed);

protected:
    int theme{1};
    bool pressed{};
    UI_Circle circle;
    UI_Label label;

    void UpdatePressed();

    bool ObjectOnEvent(const AppEvent& event) override;
};

NEW_LETO_UI_END

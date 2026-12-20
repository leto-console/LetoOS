/**
 * @file UI_ButtonPrompt.hpp
 * @date Dec 15, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <Data/StaticList.hpp>
#include <Data/StaticTextView.hpp>
#include <LetoUI/Base/UI_Object.hpp>
#include <LetoUI/Layout/UI_Container.hpp>
#include <LetoUI/Text/UI_Label.hpp>

#include <LetoOS/UI/UI_RoundedButton.hpp>

NEW_LETO_UI_BEGIN

class UI_ButtonPrompt : public UI_Container
{
public:
    UI_ButtonPrompt(Point2_i size = {}, UI_Object* parent = nullptr, bool text_right_side = true);

    void SetInput(uint8_t input_id);
    uint8_t GetInput() const { return input_id; }
    
    void SetText(StaticTextView text);
    StaticTextView GetText() const { return text; }

protected:
    UI_RoundedButton button{};
    UI_Label text_label{};

    uint8_t input_id{};
    StaticTextView text{};

    void ObjectDraw(LetoScreen_V1* screen) override;
    bool ObjectOnEvent(const AppEvent& event) override;
};

NEW_LETO_UI_END

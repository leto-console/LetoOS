#include "UI_ButtonPrompt.hpp"

#include <Input/ButtonEvent.hpp>
#include <LetoFunctions/Font.hpp>

NEW_LETO_UI_USING

UI_ButtonPrompt::UI_ButtonPrompt(Point2_i size, UI_Object *parent, bool text_right_side)
    : UI_Container{ size, parent, UI_OrientationType::Horizontal },
    button{ {13, 13}, this },
    text_label{ {}, this }
{
    SetAlign(text_right_side ? UI_XAlign::LEFT : UI_XAlign::RIGHT, UI_YAlign::CENTER);

    text_label.SetAlign(UI_XAlign::CENTER, UI_YAlign::CENTER);
    text_label.Setup(
        nullptr,
        leto::font::FindFont(6, LFT_V1_BASE_NORMAL),
        BlackColor,
        TransparentColor,
        {2,2});

    if (text_right_side) AddLayer(&button);
    AddLayer(&text_label);
    if (!text_right_side) AddLayer(&button);

    Hide();
}

void UI_ButtonPrompt::SetInput(uint8_t input_id)
{
    if (this->input_id != input_id)
    {
        const char* symbol;
        switch (input_id)
        {
        case SYSTEM_BTN_ENTER:
            symbol = "A";
            break;
        case SYSTEM_BTN_ALT:
            symbol = "B";
            break;
        default:
            return;
        }
        this->input_id = input_id;
        button.SetText(symbol);
        Invalidate();
    }
}

void UI_ButtonPrompt::SetText(StaticTextView text)
{
    if (this->text != text)
    {
        this->text = text;
        text_label.SetText(text);
        text_label.Shrink();
        Invalidate();
    }
}

void UI_ButtonPrompt::ObjectDraw(LetoScreen_V1 *screen)
{
    UI_Container::ObjectDraw(screen);
}

bool UI_ButtonPrompt::ObjectOnEvent(const AppEvent &event)
{
    if (ButtonEvent::IsButtonEvent(event) && event.id == input_id)
    {
        if (ButtonEvent::IsPressed(event))
        {
            button.SetPressed(true);
        }
        else if (ButtonEvent::IsReleased(event))
        {
            button.SetPressed(false);
        }
    }
    return UI_Container::ObjectOnEvent(event);
}

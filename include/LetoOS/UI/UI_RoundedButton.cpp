#include "UI_RoundedButton.hpp"

#include <LetoFunctions/Font.hpp>

NEW_LETO_UI_USING

UI_RoundedButton::UI_RoundedButton(Point2_i size, UI_Object *parent)
    : UI_Object{ size, parent },
    circle{ size, this },
    label{ size, this }
{
    AddChild(&circle);
    AddChild(&label);

    label.SetAlign(UI_XAlign::CENTER, UI_YAlign::CENTER);
    label.Setup(
        {},
        leto::font::FindFont(7, LFT_V1_MONO_NORMAL),
        WhiteColor,
        TransparentColor,
        {});

    UpdatePressed();
}

void UI_RoundedButton::SetText(StaticTextView text)
{
    label.SetText(text);
}

void UI_RoundedButton::SetPressed(bool pressed)
{
    if (this->pressed != pressed)
    {
        Invalidate();
        this->pressed = pressed;
        UpdatePressed();
        Invalidate();
    }
}

void UI_RoundedButton::UpdatePressed()
{
    switch (theme)
    {
    case 1:
        if (pressed)
        {
            circle.SetOutline(1);
            circle.SetMainColor(BlackColor);
            label.SetTextColor(BlackColor);
        }
        else
        {
            circle.SetOutline(0);
            circle.SetMainColor(BlackColor);
            label.SetTextColor(WhiteColor);
        }
        break;

    default:
    case 0:
        if (pressed)
        {
            circle.SetMainColor(GrayColor);
        }
        else
        {
            circle.SetMainColor(BlackColor);
        }
        break;
    }
}

bool UI_RoundedButton::ObjectOnEvent(const AppEvent &event)
{
    if (IsUIEvent(event, UIE_ON_MOVE))
    {
        Point2_i pos = GetPosition();
        Point2_i size = GetSize();
        circle.SetPosition(pos + size / 2);
        label.SetPosition(pos);
    }
    return false;
}

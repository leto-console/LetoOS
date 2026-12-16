#include "UI_BottomBar.hpp"

NEW_LETO_UI_USING

#include <LetoOS/UI/UI_DottedLine.hpp>
#include <LetoOS/UI/UI_ButtonPrompt.hpp>

UI_BottomBar::UI_BottomBar(UI_Object *parent, int height)
    : UI_Object{{}, parent}, 
    left{ {160-4, height}, this, true},
    right{ {160-4, height}, this, false}
{
    AddChild(leto_new UI_DottedLine{this, 128-height, 3});

    left.SetPosition({2, 128-height+1});
    right.SetPosition({2, 128-height+1});

    AddChild(&left, true);
    AddChild(&right, true);

    Show();
    Enable();
}

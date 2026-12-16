#include "TestLanding1.hpp"

#include <Input/SystemInputID.hpp>

#include <LetoUI/Text/UI_Label.hpp>
#include <LetoUI/Input/ButtonCatcher.hpp>

NEW_LETO_UI_USING

#include <LetoOS/UI/UI_TopBar.hpp>

#include <LetoUI/Base/UI_Container.hpp>
#include <LetoUI/Geometry/UI_Circle.hpp>


TestLanding1::TestLanding1(ISceneManager *manager, UI_Object *parent)
    : UI_Scene{ {}, parent, manager }, bottom_bar{ this, 16 }
{
    AddChild(leto_new UI_TopBar(this));
    AddChild(&bottom_bar);

    bottom_bar.left.SetInput(SYSTEM_BTN_ENTER);
    bottom_bar.right.SetInput(SYSTEM_BTN_ALT);

    IButtonCatcher* catcher_return = leto_new ButtonCatcher<ISceneManager>(manager, &ISceneManager::Return);
    catcher_return->Catch(SYSTEM_BTN_LEFT, BCM_SINGLE_PRESS);
    AddChild(catcher_return, true);
}

TestLanding1::~TestLanding1()
{
}

void TestLanding1::ObjectDraw(LetoScreen_V1 *screen)
{
}

bool TestLanding1::ObjectOnEvent(const AppEvent &event)
{
    if (IsSystemRightEvent(event) || IsSystemRightEvent(event, false))
    {
        bottom_bar.right.Hide();
    }
    else if (IsSystemEnterEvent(event) || IsSystemEnterEvent(event, false))
    {
        bottom_bar.right.SetText("BACK");
        bottom_bar.right.Show();
    }
    else if (IsSystemAltEvent(event) || IsSystemAltEvent(event, false))
    {
        bottom_bar.right.SetText("BACK");
        bottom_bar.right.Show();
    }
    else if (IsSystemUpEvent(event) || IsSystemUpEvent(event, false))
    {
        bottom_bar.left.SetText("OPEN");
        bottom_bar.left.Show();
    }
    else if (IsSystemDownEvent(event) || IsSystemDownEvent(event, false))
    {
        bottom_bar.left.SetText("PLAY");
        bottom_bar.left.Show();
    }

    return false;
}

void TestLanding1::ObjectLoop()
{
}

void TestLanding1::Draw(IScreen &screen)
{
    //static Timer timer;
    //static bool once = true;
    //if (once)
    //{
    //    timer.Start(1000);
    //    once = false;
    //}
    RGBColor color = WhiteColor;
    //color.R *= timer.GetProgress();
    //color.G *= timer.GetProgress();
    //color.B *= timer.GetProgress();
    screen.FillScreen(color);
}

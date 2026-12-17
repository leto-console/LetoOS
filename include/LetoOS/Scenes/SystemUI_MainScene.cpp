#include "SystemUI_MainScene.hpp"

#include <Input/SystemInputID.hpp>

#include <LetoUI/Text/UI_Label.hpp>
#include <LetoUI/Input/UI_ButtonCatcher.hpp>

NEW_LETO_UI_USING

#include <LetoOS/UI/UI_TopBar.hpp>

#include <LetoUI/Geometry/UI_Circle.hpp>

#include <LetoFunctions/Font.hpp>

SystemUI_MainScene::SystemUI_MainScene(ISceneManager *manager, UI_Object *parent)
    : UI_Scene{ {}, parent, manager }, button_info{ parent->GetAllocator() }, bottom_bar{ this, 16 }
{
    AddChild(leto_new UI_TopBar(this));
    AddChild(&bottom_bar);

    main_menu = leto_new UI_Container({140, 128-45}, this, UI_ContainerType::Vertical );
    main_menu->InitBaseCatchers();
    main_menu->EncoderCatch(SYSTEM_ENC_MAIN);
    main_menu->SetAlign(UI_XAlign::CENTER, UI_YAlign::TOP);
    main_menu->SetPosition({10, 30});
    main_menu->SetMargin(4);
    main_menu->Select();
    AddChild(main_menu, true);

    //AddButton("ИГРОВОЙ ЦЕНТР", "ИГРАТЬ");
    //AddButton("АККАУНТ");
    //AddButton("НАСТРОЙКИ", "НАСТРОИТЬ");
    //AddButton("СИСТЕМА");
    //AddButton("ОТЛАДКА");
    //AddButton("ФАЙЛЫ");
    //AddButton("ВЫЙТИ", "ВЫЙТИ");

    bottom_bar.left.SetInput(SYSTEM_BTN_ENTER);
    bottom_bar.right.SetInput(SYSTEM_BTN_ALT);

    bottom_bar.right.SetText("NOTHING");
    bottom_bar.right.Show();

    UI_ButtonCatcher_Base* catcher_return = leto_new UI_ButtonCatcher<ISceneManager>(manager, &ISceneManager::Return);
    catcher_return->Catch(SYSTEM_BTN_LEFT, BCM_SINGLE_PRESS);
    AddChild(catcher_return, true);
}

UI_LabelButton* SystemUI_MainScene::AddButton(StaticTextView text, StaticTextView press_text, ICaller* caller)
{
    if (!main_menu) return nullptr;
    UI_LabelButton* button = new(main_menu->GetAllocator()) UI_LabelButton{{140, 14}, main_menu, caller};

    button->InitBaseCatchers();
    button->ButtonCatchClick(SYSTEM_BTN_RIGHT);
    button->SetTextColor(BlackColor);
    button->SetBackroundColor(WhiteColor);
    button->SetFont(leto::font::FindFont(7, LFT_V1_BASE_NORMAL));
    button->SetStyle({2,2});
    button->SetText(text);
    button->SetAlign(UI_XAlign::CENTER, UI_YAlign::CENTER);
    button->Enable();

    main_menu->AddLayer(button);
    button_info.push_back({button, press_text});

    return button;
}

bool SystemUI_MainScene::ObjectOnEvent(const AppEvent &event)
{
    if (IsUIEvent(event, UIE_ON_HOVER, UID_TRUE | UID_FROM_CHILD))
    {
        bottom_bar.left.SetText("ACTION");
        bottom_bar.left.Show();

        for (const ButtonInfo& info : button_info)
        {
            if (event.payload == info.button_ptr && info.press_text)
            {
                bottom_bar.left.SetText(info.press_text);
                break;
            }
        }
    }

    return false;
}

void SystemUI_MainScene::Draw(IScreen &screen)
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

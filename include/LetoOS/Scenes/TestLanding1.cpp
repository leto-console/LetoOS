#include "TestLanding1.hpp"

#include <Input/SystemInputID.hpp>

#include <LetoUI/Text/UI_Label.hpp>
#include <LetoUI/Input/ButtonCatcher.hpp>

#include <LetoFunctions/Font.hpp>
#include <LetoFunctions/Draw.hpp>
#include <LetoFunctions/Globals.hpp>

#include <LetoOS/Bitmaps/Avatars.hpp>

#include <LetoOS/Bitmaps/Bitmaps.h>

#include <LetoOS/SDCard/SDCard_ExtDevice.hpp>
#include <LetoOS/Bitmaps/BM_SD_Card.h>
#include <LetoOS/NRF24L01/nRF24L01_ExtDevice.hpp>
#include <LetoOS/Bitmaps/BM_Radio.h>

NEW_LETO_UI_USING

class DottedLine : public UI_Object
{
public:
    DottedLine(UI_Object* parent, int y, int step) 
        : UI_Object{{}, parent}, line_y{ y }, step{ step }
    { }

    void SetY(int y)
    {
        line_y = y;
    }
    int GetY() const { return line_y; }

    void SetStep(int step)
    {
        this->step = step;
    }
    int GetStep() const { return step; }

protected:
    int line_y{};
    int step{};

    void ObjectDraw(LetoScreen_V1 *screen) override
    {
        for (int x = 0; x < 160; x += step)
            leto_api_v1->Graphics->DrawPixel(screen, x, line_y, BlackColor);
    }
};

class StatusIndicator : public UI_Object
{
public:
    struct StatusInfo
    {
        ExtDevice* device;
        const LetoBitmap_V1* bm_ready;
        const LetoBitmap_V1* bm_problems;
        const LetoBitmap_V1* bm_not_connected;

        bool* external_ready{};
    };

    StatusIndicator(UI_Object* parent, StatusInfo info) 
        : UI_Object{{}, parent}, info{ info }
    { }

protected:
    StatusInfo info{};

    void ObjectDraw(LetoScreen_V1 *screen) override
    {
        if (info.device)
        {
            LetoColor_V1 color = GrayColor;
            const LetoBitmap_V1* icon{};
            if (info.device->GetStatus() == ExtDeviceStatus::READY &&
                (!info.external_ready || *info.external_ready))
            {
                icon = info.bm_ready;
                color = BlackColor;
            }
            else if (info.device->GetStatus() == ExtDeviceStatus::DISCONNECTED)
            {
                icon = info.bm_not_connected;
            }
            else
            {
                icon = info.bm_problems;
            }
            
            Point2_i p = GetPosition();
            leto_api_v1->Graphics->DrawBitmap(screen, p.x, p.y, icon, color, false);
        }
    }
};

#include <LetoOS/FatFs/FatFsMnt.hpp>

class TopBar : public UI_Object
{
public:
    TopBar(UI_Object* parent) 
        : UI_Object{{}, parent}
    {
        UI_Label* label = leto_new UI_Label({160, 22}, this);
        label->SetPosition({27, 0});
        label->SetText("N/A");
        label->SetYAlign(UI_YAlign::CENTER);
        label->SetTextColor(BlackColor);
        label->SetBackroundColor(WhiteColor);
        label->SetFont(leto::font::FindFont(6, LFT_V1_BASE_NORMAL));
        label->SetStyle({2,2});
        AddChild(label, true);

        AddChild(leto_new DottedLine{this, 21, 3});

        int ind_x = 108;
        StatusIndicator::StatusInfo radio_info
        {
            nrf24l01_extdev,
            BitmapData::ToHandle(&BM_Radio_Default),
            BitmapData::ToHandle(&BM_Radio_Problems),
            BitmapData::ToHandle(&BM_Radio_NotConnected),
        };
        StatusIndicator* radio_ind = leto_new StatusIndicator(this, radio_info);
        radio_ind->SetPosition({ind_x, 2});
        AddChild(radio_ind);

        ind_x += 16;
        StatusIndicator::StatusInfo sd_info
        {
            sdcard_extdev,
            BitmapData::ToHandle(&BM_SD_Default),
            BitmapData::ToHandle(&BM_SD_Problems),
            BitmapData::ToHandle(&BM_SD_NotConnected),
            &fatfs_mounted
        };
        StatusIndicator* sd_ind = leto_new StatusIndicator(this, sd_info);
        sd_ind->SetPosition({ind_x, 2});
        AddChild(sd_ind);

        if (AuthHandler::Instance().GetCurrentAccount(account))
        {
            label->SetText(account.Name);
            avatar = leto_api_v1->User->GetAvatarByID(account.Avatar);
            outline = leto_api_v1->Bitmap->MakeOutlinedBitmap(avatar, GetAllocator(), 1);
        }

        Enable();
    }

protected:
    Account account{};
    const LetoBitmap_V1* avatar{};
    LetoBitmap_V1* outline{};

    void ObjectDraw(LetoScreen_V1 *screen) override
    {
        if (avatar)
        {
            leto_api_v1->Graphics->DrawBitmap(screen, 4, 1, BitmapData::ToHandle(&BM_Bound), BlackColor, true);
            //leto_api_v1->Graphics->DrawBitmap(screen, 4, 1, BitmapData::ToHandle(&BM_Bound), WhiteColor, false);
            leto_api_v1->Graphics->DrawBitmap(screen, 4, 1, outline, BlackColor, false);
            leto_api_v1->Graphics->DrawBitmap(screen, 4, 1, avatar, WhiteColor, false);
        }
    }
};

#include <LetoUI/Base/UI_Container.hpp>
#include <LetoUI/Geometry/UI_Circle.hpp>

class RoundedButton : public UI_Object
{
public:
    RoundedButton(Point2_i size = {}, UI_Object* parent = nullptr, StaticTextView button_txt = {})
        : UI_Object{ size, parent }
    {
        circle = leto_new UI_Circle{size, this};
        circle->SetColor(BlackColor);
        AddChild(circle);

        label = leto_new UI_Label{size, this};
        label->SetAlign(UI_XAlign::CENTER, UI_YAlign::CENTER);
        label->Setup(
            button_txt,
            leto::font::FindFont(7, LFT_V1_MONO_NORMAL),
            WhiteColor,
            TransparentColor,
            {});

        UpdatePressed();
        AddChild(label);
    }

    void SetPressed(bool pressed)
    {
        if (this->pressed != pressed)
        {
            Invalidate();
            this->pressed = pressed;
            UpdatePressed();
            Invalidate();
        }
    }

protected:
    int theme{1};
    bool pressed{};
    UI_Circle* circle{};
    UI_Label* label{};

    void UpdatePressed()
    {
        switch (theme)
        {
        case 1:
            if (pressed)
            {
                circle->SetOutline(1);
                circle->SetColor(BlackColor);
                label->SetTextColor(BlackColor);
            }
            else
            {
                circle->SetOutline(0);
                circle->SetColor(BlackColor);
                label->SetTextColor(WhiteColor);
            }
            break;

        default:
        case 0:
            if (pressed)
            {
                circle->SetColor(GrayColor);
            }
            else
            {
                circle->SetColor(BlackColor);
            }
            break;
        }
    }

    bool ObjectOnEvent(const AppEvent& event) override
    {
        if (IsUIEvent(event, UIE_ON_MOVE))
        {
            Point2_i pos = GetPosition();
            Point2_i size = GetSize();
            if (circle) circle->SetPosition(pos + size / 2);
            if (label) label->SetPosition(pos);
        }
        return false;
    }
};

class ButtonHelper : public UI_Container
{
public:
    ButtonHelper(UI_Object* parent, int bar_size, bool button_a) : UI_Container{{160-4, bar_size}, parent, UI_ContainerType::Horizontal}
    {
        SetPosition({2, 128-bar_size});

        const char* button_txt;
        if (button_a)
        {
            button_txt = "A";
            SetXAlign(UI_XAlign::LEFT);
        }
        else
        {
            button_txt = "B";
            SetXAlign(UI_XAlign::RIGHT);
        }
        
        SetYAlign(UI_YAlign::CENTER);

        button = leto_new RoundedButton{{13, 13}, this, button_txt};
        button->Hide();

        text_label = leto_new UI_Label{{40, bar_size}, this};
        text_label->SetAlign(UI_XAlign::CENTER, UI_YAlign::CENTER);
        text_label->Setup(
            nullptr,
            leto::font::FindFont(6, LFT_V1_MONO_NORMAL),
            BlackColor,
            TransparentColor,
            {});
        text_label->Hide();

        if (button_a) AddLayer(button);
        AddLayer(text_label);
        if (!button_a) AddLayer(button);
    }

    void SetPressed(bool pressed)
    {
        button->SetPressed(pressed);
    }
    
    void SetText(StaticTextView text)
    {
        text_label->SetText(text);
        text_label->Shrink();
        text_label->Show();
        button->Show();
        Show();
    }

protected:
    RoundedButton* button{};
    UI_Label* text_label{};

    void ObjectDraw(LetoScreen_V1* screen) override
    {
        UI_Container::ObjectDraw(screen);
    }
};

class BottomBar : public UI_Object
{
public:
    BottomBar(UI_Object* parent) 
        : UI_Object{{}, parent}
    {
        AddChild(leto_new DottedLine{this, 128-16, 3});

        AddChild(left = leto_new ButtonHelper{this, 15, true});
        AddChild(right = leto_new ButtonHelper{this, 15, false});

        Enable();
    }

    ButtonHelper* left{};
    ButtonHelper* right{};
};

static BottomBar* bottom_bar = nullptr;;

TestLanding1::TestLanding1(ISceneManager *manager, UI_Object *parent)
    : UI_Scene{ {}, parent, manager }
{
    IButtonCatcher* catcher = leto_new ButtonCatcher<ISceneManager>(manager, &ISceneManager::Return);
    catcher->Catch(SYSTEM_BTN_LEFT, BCM_SINGLE_PRESS);
    AddChild(catcher, true);

    AddChild(leto_new TopBar(this));
    AddChild(bottom_bar = leto_new BottomBar(this));
}

TestLanding1::~TestLanding1()
{
    bottom_bar = nullptr;
}

void TestLanding1::ObjectDraw(LetoScreen_V1 *screen)
{
}

#include <Input/ButtonEvent.hpp>

bool TestLanding1::ObjectOnEvent(const AppEvent &event)
{
    if (IsSystemRightEvent(event))
    {

    }
    else if (IsSystemEnterEvent(event) || IsSystemEnterEvent(event, false))
    {
        bottom_bar->right->SetPressed(ButtonEvent::IsPressed(event));
        bottom_bar->right->SetText("BACK");
    }
    else if (IsSystemAltEvent(event) || IsSystemAltEvent(event, false))
    {
        bottom_bar->right->SetPressed(ButtonEvent::IsPressed(event));
        if (ButtonEvent::IsPressed(event))
            bottom_bar->right->SetText("BACK");
        else
            bottom_bar->right->Hide();
    }
    else if (IsSystemUpEvent(event) || IsSystemUpEvent(event, false))
    {
        bottom_bar->left->SetPressed(ButtonEvent::IsPressed(event));
        bottom_bar->left->SetText("OPEN");
    }
    else if (IsSystemDownEvent(event) || IsSystemDownEvent(event, false))
    {
        bottom_bar->left->SetPressed(ButtonEvent::IsPressed(event));
        bottom_bar->left->SetText("PLAY");
    }

    return false;
}

void TestLanding1::ObjectLoop()
{
}

void TestLanding1::Draw(IScreen &screen)
{
    screen.FillScreen(WhiteColor);
}

#include "UI_TopBar.hpp"

#include <LetoUI/Text/UI_Label.hpp>
#include <LetoOS/ExtDevice/UI/UI_ExtDeviceStatusIcon.hpp>
#include <LetoOS/UI/UI_DottedLine.hpp>

#include <LetoFunctions/Font.hpp>

#include <LetoOS/Auth/AuthHandler.hpp>
#include <LetoOS/Bitmaps/Bitmaps.h>
#include <LetoOS/Bitmaps/BM_Radio.h>
#include <LetoOS/Bitmaps/BM_SD_Card.h>
#include <LetoOS/FatFs/FatFsMnt.hpp>
#include <LetoOS/SDCard/SDCard_ExtDevice.hpp>
#include <LetoOS/NRF24L01/nRF24L01_ExtDevice.hpp>

NEW_LETO_UI_USING

UI_TopBar::UI_TopBar(UI_Object* parent)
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

    AddChild(leto_new UI_DottedLine{this, 21, 3});

    int ind_x = 108;
    UI_ExtDeviceStatusIcon::StatusInfo radio_info
    {
        nrf24l01_extdev,
        BitmapData::ToHandle(&BM_Radio_Default),
        BitmapData::ToHandle(&BM_Radio_Problems),
        BitmapData::ToHandle(&BM_Radio_NotConnected),
    };
    UI_ExtDeviceStatusIcon* radio_ind = leto_new UI_ExtDeviceStatusIcon(this, radio_info);
    radio_ind->SetPosition({ind_x, 2});
    AddChild(radio_ind);

    ind_x += 16;
    UI_ExtDeviceStatusIcon::StatusInfo sd_info
    {
        sdcard_extdev,
        BitmapData::ToHandle(&BM_SD_Default),
        BitmapData::ToHandle(&BM_SD_Problems),
        BitmapData::ToHandle(&BM_SD_NotConnected),
        &fatfs_mounted
    };
    UI_ExtDeviceStatusIcon* sd_ind = leto_new UI_ExtDeviceStatusIcon(this, sd_info);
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

void UI_TopBar::ObjectDraw(LetoScreen_V1 *screen)
{
    if (avatar)
    {
        leto_api_v1->Graphics->DrawBitmap(screen, 4, 1, BitmapData::ToHandle(&BM_Bound), BlackColor, true);
        //leto_api_v1->Graphics->DrawBitmap(screen, 4, 1, BitmapData::ToHandle(&BM_Bound), WhiteColor, false);
        leto_api_v1->Graphics->DrawBitmap(screen, 4, 1, outline, BlackColor, false);
        leto_api_v1->Graphics->DrawBitmap(screen, 4, 1, avatar, WhiteColor, false);
    }
}


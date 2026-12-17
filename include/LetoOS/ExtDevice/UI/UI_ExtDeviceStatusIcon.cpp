#include "UI_ExtDeviceStatusIcon.hpp"

#include <Graphics/RGBColor.hpp>

NEW_LETO_UI_USING

UI_ExtDeviceStatusIcon::UI_ExtDeviceStatusIcon(UI_Object *parent, StatusInfo info)
    : UI_Object{{}, parent}, info{ info }
{ 
    if (info.bm_ready)
    {
        Point2_i size{};
        size.x = leto_api_v1->Bitmap->GetWidth(info.bm_ready);
        size.y = leto_api_v1->Bitmap->GetHeight(info.bm_ready);
        SetSize(size);
    }
}

void UI_ExtDeviceStatusIcon::ObjectDraw(LetoScreen_V1 *screen)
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


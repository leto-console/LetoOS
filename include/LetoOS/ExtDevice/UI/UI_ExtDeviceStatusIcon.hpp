/**
 * @file UI_ExtDeviceStatusIcon.hpp
 * @date Dec 14, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <LetoUI/Base/UI_Object.hpp>

#include <LetoOS/ExtDevice/ExtDevice.hpp>

NEW_LETO_UI_BEGIN

class UI_ExtDeviceStatusIcon : public UI_Object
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

    UI_ExtDeviceStatusIcon(UI_Object* parent, StatusInfo info);
    
protected:
    StatusInfo info{};

    void ObjectDraw(LetoScreen_V1 *screen) override;
};

NEW_LETO_UI_END

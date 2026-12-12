/**
 * @file IndigoScreen.hpp
 * @date Jul 11, 2026
 * @author Rakhimov T.
 */

#ifndef INC_SYSTEM_INDIGO_SCREEN_HPP__
#define INC_SYSTEM_INDIGO_SCREEN_HPP__

#include "LetoOSExport.h"

#include <Graphics/IDrawer.hpp>

#include <LetoFunctions/Draw.hpp>
#include <LetoFunctions/Font.hpp>

class LETO_OS_EXPORT IndigoScreenDrawer : public IDrawer
{
public:
    IndigoScreenDrawer()
    {
        restart[0] = "ПЕРЕЗАПУСТИТЕ";
        restart[1] = "КОНСОЛЬ";
    }

    void SetMessage(const StaticText32& set_message) { message = set_message; } 
    void SetData(const StaticText32& set_data) { data = set_data; }

    void Draw(IScreen& screen)
    {
        screen.FillScreen(IndigoColor);

        using namespace leto::graphics;
        DrawString(IScreen::ToHandle(&screen), { 30, 30 }, message, nullptr, WhiteColor, RedColor);
        DrawString(IScreen::ToHandle(&screen), { 30, 50 }, restart[0], nullptr, BlackColor, WhiteColor);
        DrawString(IScreen::ToHandle(&screen), { 30, 60 }, restart[1], nullptr, BlackColor, WhiteColor);
        DrawString(IScreen::ToHandle(&screen), { 30, 80 }, data, nullptr, WhiteColor, BlackColor);
    }

    void Loop() { }

protected:
    StaticText32 restart[2];
    StaticText32 message;
    StaticText32 data;
};

extern LETO_OS_EXPORT void CrashIndigoScreen(const StaticText32& message, const StaticText32& data = {});

#endif

/**
 * @file UI_DottedLine.hpp
 * @date Dec 15, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <LetoUI/Base/UI_Object.hpp>

NEW_LETO_UI_BEGIN

class UI_DottedLine : public UI_Object
{
public:
    UI_DottedLine(UI_Object* parent, int y, int step) 
        : UI_Object{{}, parent}, line_y{ y }, step{ step }
    { }

    void SetY(int y)
    {
        if (line_y != y)
        {
            line_y = y;
            Invalidate();
        }
    }
    int GetY() const { return line_y; }

    void SetStep(int step)
    {
        if (this->step != step)
        {
            this->step = step;
            Invalidate();
        }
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

NEW_LETO_UI_END

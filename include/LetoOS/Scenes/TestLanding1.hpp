/**
 * @file TestLanding1.hpp
 * @date Dec 13, 2026
 * @author Rakhimov T. 
 */

#pragma once

#include "LetoOSExport.h"

#include <LetoUI/EXPERIMENTS/UI_Scene.hpp>

#include <LetoOS/Auth/AuthHandler.hpp>
#include <LetoOS/UI/UI_BottomBar.hpp>

NEW_LETO_UI_BEGIN

class LETO_OS_EXPORT TestLanding1 : public UI_Scene
{
public:
    TestLanding1(ISceneManager* manager = nullptr, UI_Object* parent = nullptr);
    ~TestLanding1();

    SCENE_ONE_ARG_BUILDER(TestLanding1, UI_Object*)

protected:
    UI_BottomBar bottom_bar;

    void ObjectDraw(LetoScreen_V1* screen) override;
    bool ObjectOnEvent(const AppEvent& event) override;
    void ObjectLoop() override;

protected:
    void Draw(IScreen& screen) override; // IScene item
};

NEW_LETO_UI_END

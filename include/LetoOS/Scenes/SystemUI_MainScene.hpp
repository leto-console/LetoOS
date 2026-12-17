/**
 * @file TestLanding1.hpp
 * @date Dec 13, 2026
 * @author Rakhimov T. 
 */

#pragma once

#include "LetoOSExport.h"

#include <LetoUI/EXPERIMENTS/UI_Scene.hpp>

#include <LetoOS/UI/UI_BottomBar.hpp>

#include <LetoUI/Base/UI_Container.hpp>
#include <LetoUI/Input/UI_LabelButton.hpp>

NEW_LETO_UI_BEGIN

class LETO_OS_EXPORT SystemUI_MainScene : public UI_Scene
{
public:
    SystemUI_MainScene(ISceneManager* manager = nullptr, UI_Object* parent = nullptr);

    SCENE_ONE_ARG_BUILDER(SystemUI_MainScene, UI_Object*)

protected:
    struct ButtonInfo
    {
        UI_LabelButton* button_ptr;
        StaticTextView press_text;
    };
    List<ButtonInfo> button_info;

    UI_Container* main_menu;
    UI_BottomBar bottom_bar;

    UI_LabelButton* AddButton(StaticTextView text, StaticTextView press_text = {}, ICaller* caller = nullptr);

    bool ObjectOnEvent(const AppEvent& event) override;

protected:
    void Draw(IScreen& screen) override; // IScene item
};

NEW_LETO_UI_END

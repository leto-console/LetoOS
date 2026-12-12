/**
 * @file FileManager.hpp
 * @date Jul 25, 2026
 * @author Rakhimov T.
 */

#ifndef INC_FATFS_FILE_MANAGER_HPP
#define INC_FATFS_FILE_MANAGER_HPP

#include <SceneManager/ISceneBuilder.hpp>
#include <LetoOS/FatFs/FileManager_Menu.hpp>
#include <Input/SystemInputID.hpp>
#include <SceneManager/ISceneManager.hpp>
#include <LetoOS/SDCard/SDCard_ExtDevice.hpp>

#include <LetoFunctions/Font.hpp>
#include <LetoUI/Text/UI_Label.hpp>

#include <LetoAPI_V1/LetoAPI_V1.h>

NEW_LETO_UI_USING

class FileManager : public IScene
{
protected:
    UI_Label path;
	FileManager_Menu menu;

public:
	FileManager(ISceneManager* scene_manager) 
        : IScene{scene_manager}, menu{ Point2_i{ 0, 8 } }
	{
        path.SetPosition({80, 0});
        path.SetXAlign(UI_XAlign::CENTER);
        path.SetFont(leto::font::FindFont(7, LFT_V1_MONO_NORMAL));
        path.Enable();
        path.Show();
        //AddObject(&path);

        menu.InitDevice(sdcard_extdev);
        menu.InitBaseCatchers();
        menu.SetResetOnShow(false);
		menu.Enable();
		AddObject(&menu);
	}

    void OnShow() override
    {
        menu.Refresh();
        path.SetText(menu.GetCharPath());
    }

    void Draw(IScreen& screen) override
    {
        path.Draw(IScreen::ToHandle(&screen));
    }

    void Loop() override
    {
        if (sdcard_extdev && 
            sdcard_extdev->GetStatus() == ExtDeviceStatus::READY)
        {
            path.SetText(menu.GetCharPath());
            path.SetTextColor(WhiteColor);
            path.SetColorInverse(false);
        }
        else
        {
            path.SetText("ОШИБКА SD-КАРТЫ!");
            path.SetTextColor(DeepOrangeColor);
            path.SetColorInverse(true);
        }
        path.Loop();

        if (!menu.IsActive())
            scene_manager->Return();
    }
	
	SCENE_NO_ARGS_BUILDER(FileManager)
};

#endif /* INC_FATFS_FILE_MANAGER_HPP */

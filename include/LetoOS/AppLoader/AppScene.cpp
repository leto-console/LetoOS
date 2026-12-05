#include <LetoOS/AppLoader/AppLoader.hpp>
#include <LetoOS/AppLoader/AppScene.hpp>
#include <LetoOS/VirtualConsole/VirtualConsole.hpp>

#include <LetoAPI_V1/Application/LetoApplication_V1.h>

#include <Input/SystemInputID.hpp>
#include <SceneManager/ISceneManager.hpp>

#include <cstring>

// Путь до папки с игрой. Совпадает с AppInfo::path: путь длиннее 127 символов
// раньше обрезался молча.
static StaticText<260> AppPath;

void SetAppPath(const char* path)
{
    if (!path)
    {
        AppPath = "";
        return;
    }

    AppPath = path;

    // TextLength() упирается в Capacity() и на пути ровно по размеру, поэтому
    // усечение определяется по исходной строке
    if (strlen(path) > AppPath.Capacity())
        VC_Printf("путь обрезан: %u\r\n", YellowColor,
                static_cast<unsigned>(AppPath.Capacity()));
}

StaticTextView GetAppPath()
{
    return AppPath;
}

static uint8_t AppButtonIds[] = {
    SYSTEM_BTN_UP, SYSTEM_BTN_DOWN, SYSTEM_BTN_LEFT, SYSTEM_BTN_RIGHT, SYSTEM_BTN_ENTER, SYSTEM_BTN_ALT
};

bool AppScene::IsInputForApp(const AppEvent &event)
{
	if (event.source == AE_Button)
	{
		for (uint8_t id : AppButtonIds)
		{
			if (event.id == id) 
				return true;
		}
		return false;
	}
	else if (event.source == AE_Encoder)
	{
		return event.id == SYSTEM_ENC_MAIN;
	}

	return false;
}

AppScene::AppScene(ISceneManager* scene_manager)
    : IScene{ scene_manager }
{
}

void AppScene::OnShow()
{
    LoadApplication(AppPath);
}

void AppScene::OnHide()
{
    UnloadApplication();
}

void AppScene::Draw(IScreen& screen)
{
    if (!CurrentLoadedApp) 
        return;
    
    if (CurrentLoadedApp->api_version == 1)
        reinterpret_cast<LetoApplication_V1*>(CurrentLoadedApp)->Draw(IScreen::ToHandle(&screen));
}

void AppScene::Loop()
{
	if (!CurrentLoadedApp)
    {
        scene_manager->Return();
        return;
    }

    if (CurrentLoadedApp->api_version == 1)
    {
        LetoApplication_V1* app = reinterpret_cast<LetoApplication_V1*>(CurrentLoadedApp);
        app->Loop();
        if (app->GetStatus() != LETO_V1_WORK_STATUS)
        {
            // ... + некоторые действия при завершении приложения
            UnloadApplication();
            scene_manager->Return();
        }
    }
}

bool AppScene::ProcessInput(const AppEvent &event)
{
    if (!CurrentLoadedApp || !IsInputForApp(event))
        return true;

    // Think about switch-case
    if (CurrentLoadedApp->api_version == 1)
    {
        reinterpret_cast<LetoApplication_V1*>(CurrentLoadedApp)->ProcessEvent(event);
    }

    return true;
}
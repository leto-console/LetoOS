#include <LetoOS/Auth/AuthScene.hpp>

#include <Graphics/DefaultFont.hpp>
#include <Input/SystemInputID.hpp>
#include <LetoOS/System/SystemMode.hpp>
#include <LetoOS/System/DeviceID.hpp>

#include <LetoOS/Auth/AuthHandler.hpp>
#include <LetoOS/Bitmaps/Avatars.hpp>
#include <LetoOS/Bitmaps/Bitmaps.h>
#include <DrawFunctions/DrawBitmap.hpp>
#include <LetoFunctions/Font.hpp>

enum
{
	_ADMIN,
	_CREATE,
	_USER_START
};

AuthScene::AuthScene(ISceneManager *scene_manager, IDataCell<uint32_t>* SerialNumber) 
	: IScene{scene_manager}, menu{5, {40, 30}},
	create_scene{scene_manager, *this},
	device_id_scene{scene_manager, SerialNumber}
{
	menu.InitBaseCatchers();
	menu.EnableReadyLogic();
	menu.SetStyle(MenuStyle::STYLE_2, leto::font::FindFont(6, LFT_V1_MONO_NORMAL));
	menu.SetVerticalAlignment(MenuVerticalAlignment::CENTER);
	menu.Enable();
	AddObject(&menu);

	label_input.SetText("ВОЙТИ:");
	label_input.SetFont(leto::font::FindFont(6, LFT_V1_MONO_NORMAL));
	label_input.SetPosition({0, 5});
	label_input.SetSize({160, 20});
	label_input.SetXAlign(UI_XAlign::CENTER);
	label_input.Enable();
	label_input.Show();
	//AddObject(&label_input);
}

void AuthScene::ShowDeviceID_Scene()
{
	if (current_subscene)
		current_subscene->OnHide();
	current_subscene = &device_id_scene;
	menu.Disable();
	label_input.SetText("ВВЕДИТЕ DEVICE ID:");
	if (current_subscene)
		current_subscene->MainOnShow();
}

void AuthScene::ShowSelectScene()
{
	if (current_subscene)
		current_subscene->OnHide();
	current_subscene = nullptr;
	label_input.SetText("ВОЙТИ:");
	menu.Enable();
	if (current_subscene)
		current_subscene->MainOnShow();
}

void AuthScene::ShowCreateScene()
{
	if (current_subscene)
		current_subscene->OnHide();
	current_subscene = &create_scene;
	menu.Disable();
	if (current_subscene)
		current_subscene->MainOnShow();
}

void AuthScene::OnShow()
{
	menu.Clear();
	for (const Account& account : AuthHandler::Instance().GetAccounts())
	{
		menu.AppendMenuItem(account.Name, _USER_START + account.ID);
	}

	menu.AppendMenuItem("ADMIN", _ADMIN);

	if (AuthHandler::Instance().CanCreateAccount())
	{
		menu.AppendMenuItem("СОЗДАТЬ", _CREATE);
	}

	if (GetDeviceID() == 0)
		ShowDeviceID_Scene();
}

void AuthScene::Draw(IScreen& screen)
{
	using namespace DrawFunctions;

	if (current_subscene)
	{
		current_subscene->MainDraw(screen);
		return;
	}

	Point2_i icon_point{10, 24};

	label_input.Disable();

	if (menu.GetCurrentParam() > _USER_START)
	{
		label_input.Enable();
		label_input.Draw(IScreen::ToHandle(&screen));

		Account account;
		AuthHandler::Instance().GetAccount(menu.GetCurrentParam() - _USER_START, account);
		
		const BitmapData* data = GetAvatarByID(account.Avatar);
		if (data) DrawBitmap(screen, icon_point, *data, WhiteColor);
	}
	else if (menu.GetCurrentParam() == _ADMIN)
	{
		DrawBitmap(screen, icon_point, BM_Crown, WhiteColor);
	}
	else if (menu.GetCurrentParam() == _CREATE)
	{
		DrawBitmap(screen, icon_point, BM_Create, WhiteColor);
	}
}

bool AuthScene::ProcessInput(const AppEvent& event)
{
	if (current_subscene)
		return current_subscene->MainProcessInput(event);

	return false;
}

void AuthScene::Loop()
{
	if (current_subscene)
		current_subscene->MainLoop();
	
	int param;
	if (menu.IsResultParamReady(param))
	{
		if (param > _USER_START)
		{
			AuthHandler::Instance().Login(param - _USER_START);
			SetSystemMode(SystemMode::USER);
		}
		else if (param == _ADMIN)
		{
			SetSystemMode(SystemMode::ADMIN);
		}
		else if (param == _CREATE)
		{
			ShowCreateScene();
		}
		menu.SubmitReady();
	}
}

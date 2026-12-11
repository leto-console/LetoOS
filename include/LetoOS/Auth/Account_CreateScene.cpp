#include "Account_CreateScene.hpp"

#include <cstring>


#include "LetoUI/Settings/ISettingUI.hpp"
#include "LetoUI/Settings/BitmapSettingUI.hpp"
#include "LetoUI/Settings/ButtonSettingUI.hpp"
#include "LetoUI/Settings/TextSettingUI.hpp"

#include <LetoOS/Bitmaps/Avatars.hpp>
#include <LetoOS/Auth/AuthScene.hpp>
#include <LetoOS/Auth/AuthHandler.hpp>
#include <LetoOS/System/SystemMode.hpp>

#include <Graphics/DefaultFont.hpp>
#include "Account_EditScene.hpp"
#include <SceneManager/ISceneManager.hpp>

void Account_CreateScene::OnCreateAccount()
{
	uint32_t ID;
	if (!AuthHandler::Instance().CreateAccount(account.name.GetOrDefault(), account.avatar.GetOrDefault(), ID))
	{
		// Не удалось создать аккаунт
			// TODO: Обработка ошибок
		return;
	}
	AuthHandler::Instance().Login(ID);
	SetSystemMode(SystemMode::USER);
}

void Account_CreateScene::OnCancel()
{
	auth_scene.ShowSelectScene();
}

Account_CreateScene::Account_CreateScene(ISceneManager* scene_manager, AuthScene& auth_scene)
	: IScene{ scene_manager }, auth_scene{ auth_scene }, settings{ "", &scene_manager->GetCommonAllocator() }
{
	settings.AddSetting<BitmapEditableSettingUI<uint32_t>>("Аватар", Point2_i{16, 12}, &account.avatar, GetAvatars());
	settings.AddSetting<TextEditableSettingUI<10>>("Имя", Point2_i{16, 32}, &account.name, true);
	settings.AddSetting<ButtonCallInstanceSettingUI<Account_CreateScene>>("Создать", Point2_i{56, 57}, this, &Account_CreateScene::OnCreateAccount);
	settings.AddSetting<ButtonCallInstanceSettingUI<Account_CreateScene>>("Отменить", Point2_i{52, 66}, this, &Account_CreateScene::OnCancel);

	settings.SetFont(leto::font::FindFont(6, LFT_V1_MONO_NORMAL));

	settings.Enable();
	AddObject(&settings);
}

void Account_CreateScene::OnShow()
{
	account.avatar.Set(0);
	account.name.Set("");
}

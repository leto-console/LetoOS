#include "Account_EditScene.hpp"

#include <LetoOS/Auth/AuthHandler.hpp>
#include <SceneManager/ISceneManager.hpp>

void Account_EditScene::OnApply()
{
	// TODO: Обработка ошибок
	Account account;
	edit_account.avatar.Get(account.Avatar);
	edit_account.name.Get(account.Name);

	AuthHandler::Instance().SetCurrentAccount(account);
	scene_manager->Return();
}

void Account_EditScene::OnCancel()
{
	scene_manager->Return();
}

#include <LetoOS/Bitmaps/Avatars.hpp>
#include <LetoOS/Auth/AuthScene.hpp>

#include <LetoUI/Settings/BitmapSettingUI.hpp>
#include <LetoUI/Settings/ButtonSettingUI.hpp>
#include <LetoUI/Settings/TextSettingUI.hpp>

#include <Graphics/DefaultFont.hpp>


Account_EditScene::Account_EditScene(ISceneManager* scene_manager)
	: IScene{scene_manager}, settings{ "", &scene_manager->GetCommonAllocator() }
{
	settings.AddSetting<BitmapEditableSettingUI<uint32_t>>("Аватар", Point2_i{16, 12}, &edit_account.avatar, GetAvatars());
	settings.AddSetting<TextEditableSettingUI<10>>("Имя", Point2_i{16, 32}, &edit_account.name, true);
	settings.AddSetting<ButtonCallInstanceSettingUI<Account_EditScene>>("Сохранить", Point2_i{48, 57}, this, &Account_EditScene::OnApply);
	settings.AddSetting<ButtonCallInstanceSettingUI<Account_EditScene>>("Отменить", Point2_i{52, 66}, this, &Account_EditScene::OnCancel);
	settings.SetFont(leto::font::FindFont(6, LFT_V1_MONO_NORMAL));

	settings.Enable();
	AddObject(&settings);
}

bool Account_EditScene::ProcessInput(const AppEvent& event)
{
	if (IsSystemReturnEvent(event))
	{
		scene_manager->Return();
		return true;
	}

	return false;
}

void Account_EditScene::OnShow()
{
	Account account;
	if (AuthHandler::Instance().GetCurrentAccount(account))
	{
		edit_account.avatar.Set(account.Avatar);
		edit_account.name.Set(account.Name);
	}
	else
	{
		edit_account.avatar.Set(0);
		edit_account.name.Set("");
	}
}

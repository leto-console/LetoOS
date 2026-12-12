/*
 * Account_SettingScene.hpp
 *
 *  Created on: Mar 01, 2026
 *      Author: Timur
 */

#ifndef INC_AUTH_ACCOUNT_SETTING_SCENE_HPP_
#define INC_AUTH_ACCOUNT_SETTING_SCENE_HPP_

#include "LetoOSExport.h"

#include <LetoOS/Auth/Account.hpp>
#include <LetoOS/Auth/AccountSettingsCells.hpp>
#include <SceneManager/IScene.hpp>
#include <SceneManager/ISceneBuilder.hpp>
#include <LetoUI/Settings/TextSettingUI.hpp>

#include <Data/DataCell.hpp>
#include <Data/StaticText.hpp>
#include <UI/Menu/ParamMenu.hpp>

#include <LetoAPI_V1/LetoAPI_V1.h>

class LETO_OS_EXPORT Account_SettingScene : public IScene
{
protected:
	AccountSettingsCells cur_account;

	ParamMenu<uint32_t, 4> menu;

	// ID сцены с редактированием аккаунта
	uint32_t editID;

	// ID сцены с удалением аккаунта
	uint32_t deleteID;

	const LetoFont_V1* font{};

public:
	Account_SettingScene(ISceneManager* scene_manager, uint32_t editID, uint32_t deleteID);

	void Draw(IScreen& screen) override;
	bool ProcessInput(const AppEvent& event) override;
	void OnShow() override;
	void Loop() override;

	SCENE_TWO_ARGS_BUILDER(Account_SettingScene, uint32_t, uint32_t)
};

#endif

/*
 * Account_CreateScene.hpp
 *
 *  Created on: Feb 26, 2026
 *      Author: Timur
 */

#ifndef INC_AUTH_ACCOUNT_CREATE_SCENE_HPP_
#define INC_AUTH_ACCOUNT_CREATE_SCENE_HPP_

#include "LetoOSExport.h"

#include <LetoOS/Auth/Account.hpp>
#include <LetoOS/Auth/AccountSettingsCells.hpp>
#include <SceneManager/IScene.hpp>
#include <LetoUI/Settings/TextSettingUI.hpp>
#include <LetoUI/Settings/SettingsContainer.hpp>
#include <SceneManager/IScene.hpp>
#include <SceneManager/ISceneBuilder.hpp>

class AuthScene;

class LETO_OS_EXPORT Account_CreateScene : public IScene
{
protected:
	AccountSettingsCells account;
	AuthScene& auth_scene;
	SettingsContainer settings;

	void OnCreateAccount();
	void OnCancel();

public:
	Account_CreateScene(ISceneManager* scene_manager, AuthScene& auth_scene);

	void OnShow() override;
};

#endif

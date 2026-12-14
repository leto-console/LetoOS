/**
 * @file SceneID.hpp
 * @date Dec 13, 2026
 * @author Rakhimov T.
 */

#pragma once

enum class SystemSceneID
{
	__START__,

	LOGOUT,				// Сцена выхода из текущего аккаунта/режима
	WELCOME,			// Сцена приветствия
	EYES,				// Мини-сцена с глазками
	MAIN,				// Главное меню

	__END__ = 32,
};

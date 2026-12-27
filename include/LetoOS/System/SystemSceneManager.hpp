/*
 * SystemSceneManager.hpp
 *
 *  Created on: Oct 19, 2025
 *      Author: Timur
 */

#ifndef INC_SCENE_MANAGER_SYSTEM_SCENE_MANAGER_HPP_
#define INC_SCENE_MANAGER_SYSTEM_SCENE_MANAGER_HPP_

#include "LetoOSExport.h"

#include <SceneManager/IScene.hpp>
#include <SceneManager/ISceneBuilder.hpp>
#include <LetoOS/System/EternalAllocator.hpp>
#include <LetoABI/AppEvent.h>
#include <Time/Timer.hpp>
#include <Input/Catchers/ButtonCatcher.hpp>

#include <type_traits>
#include <utility>

#include <Data/RingFIFO_Static.hpp>
#include <Data/StaticText.hpp>

#include <Graphics/IDrawer.hpp>
#include <Graphics/DirtyRegion.hpp>
#include <Graphics/ClippedScreen.hpp>
#include <LetoOS/GamesSupport/GameCenter.hpp>
#include <LetoOS/TaskHandler/PriorityTaskSheduler.hpp>

#include <SceneManager/SceneManager.hpp>

#include <LetoUI/Data/CapacityIndicatorUI.hpp>

class LETO_OS_EXPORT SystemSceneManager : public SceneManager<32, 1024, 18 * 1024>
{
protected:

	// ======================================== Singleton ========================================

	SystemSceneManager();
	~SystemSceneManager() = default;
	SystemSceneManager(const SystemSceneManager&) = delete;
	void operator=(const SystemSceneManager&) = delete;

	// ===========================================================================================

	// ======================================== FPS part ========================================

	Timer fps_timer{};
	RingFIFO_Static<short, 10> average_fps;
	short frames_count = 0;
	bool enable_fps{};
	StaticText32 fps_overlay_text{};		///< Последний показанный текст FPS-оверлея
	bool fps_overlay_shown{};			///< FPS-оверлей уже нарисован
	float fps_capacity_prev[4]{};			///< Прошлые заполнения индикаторов ёмкости
	ButtonCatcher<SystemSceneManager> menu_hold_catcher;			/// Обработчик зажатия системной клавиши Меню
	ButtonCatcher<SystemSceneManager> menu_double_click_catcher;	/// Обработчик двойного нажатия системной клавиши Меню

	// ======================================== Dirty rectangles ========================================

	DirtyRegion dirty;             ///< Области, требующие перерисовки к следующему кадру
	DirtyRegion frame_region;      ///< Области, отрисовываемые в текущем кадре
	bool full_redraw{ true };      ///< Требуется полная перерисовка кадра
	bool frame_active{};           ///< Кадр уже начат (между тайлами одного Render)
	bool frame_full{};             ///< Текущий кадр рисуется целиком

	int last_width{};
	int last_height{};

	// ===============================================================================================

	//===========================================================================================
	void OnMenuHolded();
	void OnMenuDoubleClick();

public:
	static inline SystemSceneManager& Instance()
	{
		static SystemSceneManager instance;
		return instance;
	}

	void EnableFPS(bool enable = true);

	/// @brief Добавить область к перерисовке следующего кадра
	void InvalidateRect(const Rect_i& rect);

	/// @brief Запросить полную перерисовку следующего кадра
	void InvalidateAll();

	/// @brief Кадр отправлен на экран: сбросить dirty-состояние
	void OnFrameRendered();

	/// @brief Есть ли что перерисовывать (проверяется перед проходом по тайлам)
	bool HasPendingDirty() const;

	void OnSceneChanged() override;

	/// @brief Опрос FPS-метра: при изменении текста инвалидирует только область оверлея
	void UpdateFPSOverlay();

	/// @brief Отрисовать FPS-оверлей в экран/окно (Canvas-FPS)
	void DrawFPSOverlay(IScreen& screen);

	/// @brief Прямоугольник FPS-оверлея (нижняя полоса экрана)
	static Rect_i FPSOverlayRect(int width, int height);

	void Loop() override;
	void Draw(IScreen& screen) override;
	bool ProcessEvent(const AppEvent& event) override;
};

#endif

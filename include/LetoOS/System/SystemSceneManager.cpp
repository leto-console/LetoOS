#include <LetoOS/System/SystemSceneManager.hpp>
#include <Graphics/Invalidation.hpp>
#include <LetoOS/Time/TimeUtils.hpp>

#include <cstdio>
#include <cstring>

#include <Input/ButtonEvent.hpp>
#include <LetoOS/System/SystemSceneSettings.hpp>
#include <LetoOS/VirtualConsole/VirtualConsole.hpp>
#include <Input/SystemInputID.hpp>
#include <LetoOS/System/DebugMode.hpp>

/* EnableFPS перенесён ниже (рядом с dirty-логикой) */

SystemSceneManager::SystemSceneManager() :
	menu_hold_catcher{ this, &SystemSceneManager::OnMenuHolded },
	menu_double_click_catcher{ this, &SystemSceneManager::OnMenuDoubleClick }
{
	menu_hold_catcher.Catch(SYSTEM_BTN_MENU, _BCM_HOLD);
	menu_hold_catcher.SetHoldTime(200);
	menu_hold_catcher.Enable();

	menu_double_click_catcher.Catch(SYSTEM_BTN_MENU, _BCM_DOUBLE_CLICK);
	menu_double_click_catcher.Enable();

	VirtualConsole::Instance().Disable();
	VirtualConsole::Instance().ResetViewed();

	leto::graphics::SetInvalidationHandler([](const Rect_i& rect)
	{
		SystemSceneManager::Instance().InvalidateRect(rect);
	});
}

void SystemSceneManager::OnMenuHolded()
{
	VirtualConsole::Instance().Enable();
}

#include <LetoOS/AppLoader/AppLoader.hpp>

void SystemSceneManager::OnMenuDoubleClick()
{
	UnloadApplication();
}

void SystemSceneManager::Loop()
{
	menu_hold_catcher.MainLoop();
	menu_double_click_catcher.MainLoop();
	SceneManager::Loop();
}

#include <LetoFunctions/Draw.hpp>
#include <DrawFunctions/DrawRectangle.hpp>


bool SystemSceneManager::ProcessEvent(const AppEvent& event)
{
	menu_hold_catcher.MainProcessInput(event);
	menu_double_click_catcher.MainProcessInput(event);
	
	// Обработка системного меню
	if (IsSystemMenuEvent(event))
	{
		EnableFPS_Setting.Set(!enable_fps);
		if (!enable_fps)
		{
			VirtualConsole::Instance().Disable();
			VirtualConsole::Instance().ResetViewed();
		}
		return true;
	}

	if (VirtualConsole::Instance().MainProcessInput(event))
		return true;

	return SceneManager::ProcessEvent(event);
}

void SystemSceneManager::OnSceneChanged()
{
        InvalidateAll();
}

void SystemSceneManager::EnableFPS(bool enable)
{
        enable_fps = enable;
        fps_timer.Start(100);
        SetDebugMode(enable);
        InvalidateAll();
}

void SystemSceneManager::InvalidateRect(const Rect_i& rect)
{
        if (full_redraw)
                return;
        dirty.Add(rect);
        if (dirty.Overflow())
                full_redraw = true;
}

void SystemSceneManager::InvalidateAll()
{
        full_redraw = true;
        dirty.Clear();
}

void SystemSceneManager::OnFrameRendered()
{
        frame_active = false;
        frame_full = false;
        frame_region.Clear();
}

bool SystemSceneManager::HasPendingDirty() const
{
        return full_redraw || dirty.Overflow() || !dirty.IsEmpty();
}

static bool IntersectRect(const Rect_i& a, const Rect_i& b, Rect_i& out)
{
        const int x1 = a.pos.x > b.pos.x ? a.pos.x : b.pos.x;
        const int y1 = a.pos.y > b.pos.y ? a.pos.y : b.pos.y;
        const int a2x = a.pos.x + a.size.x;
        const int b2x = b.pos.x + b.size.x;
        const int a2y = a.pos.y + a.size.y;
        const int b2y = b.pos.y + b.size.y;
        const int x2 = a2x < b2x ? a2x : b2x;
        const int y2 = a2y < b2y ? a2y : b2y;
        if (x2 <= x1 || y2 <= y1)
                return false;
        out = Rect_i(Point2_i(x1, y1), Point2_i(x2 - x1, y2 - y1));
        return true;
}

void SystemSceneManager::Draw(IScreen& screen)
{
        const Rect_i viewport = screen.Viewport();
        const int width = screen.Width();
        const int height = screen.Height();

        // Смена разрешения экрана — полная перерисовка
        if (last_width && (width != last_width || height != last_height))
                InvalidateAll();

        last_width = width;
        last_height = height;

        const Rect_i screen_rect = Rect_i(Point2_i(0, 0), Point2_i(width, height));

        // Оверлеи (FPS, виртуальная консоль) и запущенная игра требуют полного кадра
        if (enable_fps || VirtualConsole::Instance().IsActive() || CurrentLoadedApp)
                InvalidateAll();

        // Кадр уже начат (проход по тайлам одного Render): повторяем ту же область
        if (!frame_active)
        {
                const bool need_full = full_redraw || dirty.Overflow();

                if (!need_full && dirty.IsEmpty())
                        return;

                frame_region.Clear();
                frame_full = need_full;
                if (need_full)
                {
                        frame_region.Add(screen_rect);
                }
                else
                {
                        // Области кадра хранятся без привязки к экрану: при проходе по тайлам
                        // каждый тайл отрисует своё пересечение с viewport
                        for (const Rect_i& r : dirty.Rects())
                                frame_region.Add(r);
                }

                // Захваченные области уходят в кадр; новые инвалидации останутся на следующий
                dirty.Clear();
                full_redraw = false;
                frame_active = true;
        }

        if (frame_full)
        {
                DrawFull(screen);
        }
        else
        {
                Rect_i clipped;
                for (const Rect_i& r : frame_region.Rects())
                        if (IntersectRect(r, viewport, clipped))
                                DrawClipped(screen, clipped);
        }

        VirtualConsole::Instance().MainDraw(screen);

        if (!enable_fps)
                return;

        frames_count++;
        if (fps_timer.Expired())
        {
                average_fps.Push(frames_count);
                frames_count = 0;
                fps_timer.Start();
        }

        // TODO:: support for SSD1306
        Point2_i p = { 0, 128-8 };

        static StaticText32 text{};
        snprintf(text.CharPtr(), text.Capacity(), "%d", average_fps.Sum());
        leto::graphics::DrawString(IScreen::ToHandle(&screen), p, text, nullptr);

        p.x += 24;

        Point2_i offsets[4]
        {
                {0,0},
                {30,0},
                {60,0},
                {90,0},
        };

        {
                static CapacityIndicatorUI capacity{p + offsets[0], {20, 5}, &SystemAllocator, "S"};
                capacity.Draw(screen);
        }
        {
                static CapacityIndicatorUI capacity{p + offsets[1], {20, 5}, &common_allocator, "C"};
                capacity.Draw(screen);
        }
        {
                static CapacityIndicatorUI capacity{p + offsets[2], {20, 5}, &EternalAllocator, "E"};
                capacity.Draw(screen);
        }
        {
                static CapacityIndicatorUI capacity{p + offsets[3], {20, 5}, &builder_allocator, "B"};
                capacity.Draw(screen);
        }
}

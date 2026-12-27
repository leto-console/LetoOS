#include <gtest/gtest.h>

#include <LetoOS/System/SystemSceneManager.hpp>
#include <LetoOS/LetoAPI_V1_System/Make.hpp>
#include <LetoOS/Time/TimeUtils.hpp>

#include <SceneManager/IScene.hpp>

namespace
{

constexpr int ScreenWidth = 160;
constexpr int ScreenHeight = 128;

class FpsScreen : public IScreen
{
public:
        int Width() const override { return ScreenWidth; }
        int Height() const override { return ScreenHeight; }

        void PixelSet(int x, int y, RGBColor color) override
        {
                if (x < 0 || y < 0 || x >= ScreenWidth || y >= ScreenHeight)
                        return;
                pixels[y * ScreenWidth + x] = color;
                setCount++;
        }

        RGBColor PixelGet(int x, int y) override
        {
                if (x < 0 || y < 0 || x >= ScreenWidth || y >= ScreenHeight)
                        return BlackColor;
                return pixels[y * ScreenWidth + x];
        }

        void FillScreen(RGBColor color) override
        {
                for (int i = 0; i < ScreenWidth * ScreenHeight; ++i)
                        pixels[i] = color;
                fillCount++;
        }

        RGBColor At(int x, int y) const { return pixels[y * ScreenWidth + x]; }
        int FillCount() const { return fillCount; }
        int SetCount() const { return setCount; }
        void ResetCounts() { fillCount = 0; setCount = 0; }

private:
        RGBColor pixels[ScreenWidth * ScreenHeight]{};
        int fillCount{};
        int setCount{};
};

class FpsScene : public IScene
{
public:
        FpsScene(ISceneManager* scene_manager) : IScene{ scene_manager } { }

        void Draw(IScreen&) override { }

        SCENE_NO_ARGS_BUILDER(FpsScene)
};

}

class TestSystemSceneManagerFpsOverlay : public ::testing::Test
{
protected:
        static constexpr uint32_t SceneA = 20;

        SystemSceneManager& manager = SystemSceneManager::Instance();
        FpsScreen screen;

        void SetUp() override
        {
                Make_LetoAPI_V1();
                manager.ClearScenes();
                manager.AddSceneBuilder<FpsScene>(SceneA);
                manager.SwitchScene(SceneA);
                manager.EnableFPS(true);
                manager.Loop();
                manager.Draw(screen);
                manager.OnFrameRendered();
                screen.ResetCounts();
        }

        void TearDown() override
        {
                manager.EnableFPS(false);
                manager.ClearScenes();
                manager.InvalidateAll();
                manager.OnFrameRendered();
        }
};

TEST_F(TestSystemSceneManagerFpsOverlay, OverlayRectIsBottomStrip)
{
        const Rect_i rect = SystemSceneManager::FPSOverlayRect(ScreenWidth, ScreenHeight);

        EXPECT_EQ(rect.pos.x, 0);
        EXPECT_EQ(rect.pos.y, 112);
        EXPECT_EQ(rect.size.x, 144);
        EXPECT_EQ(rect.size.y, 16);
}

TEST_F(TestSystemSceneManagerFpsOverlay, UnchangedFpsDoesNotInvalidateFrame)
{
        EXPECT_FALSE(manager.HasPendingDirty());
        manager.Loop();

        EXPECT_FALSE(manager.HasPendingDirty());
}

TEST_F(TestSystemSceneManagerFpsOverlay, ChangedFpsInvalidatesOnlyOverlay)
{
        // Накопить кадры и дождаться обновления FPS
        for (int i = 0; i < 3; ++i)
        {
                manager.Draw(screen);
                manager.OnFrameRendered();
        }
        TimeUtils::SleepMs(120);
        manager.Loop();

        ASSERT_TRUE(manager.HasPendingDirty());

        screen.ResetCounts();
        manager.Draw(screen);

        // Полного кадра нет: FillScreen не вызывается, рисуется только полоса оверлея
        EXPECT_EQ(screen.FillCount(), 0);
        EXPECT_GT(screen.SetCount(), 0);
}

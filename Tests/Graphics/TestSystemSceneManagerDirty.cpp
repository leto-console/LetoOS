#include <gtest/gtest.h>

#include <LetoOS/System/SystemSceneManager.hpp>

#include <SceneManager/IScene.hpp>

namespace
{

constexpr int ScreenWidth = 160;
constexpr int ScreenHeight = 128;

Rect_i MakeRect(int x, int y, int w, int h)
{
        return Rect_i(Point2_i(x, y), Point2_i(w, h));
}

class CountingScreen : public IScreen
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

class CountingScene : public IScene
{
public:
        CountingScene(ISceneManager* scene_manager) : IScene{ scene_manager } { }

        void Draw(IScreen& screen) override
        {
                drawCount++;
                screen.FillScreen(BlueColor);
        }

        int drawCount{};

        SCENE_NO_ARGS_BUILDER(CountingScene)
};

class OtherScene : public CountingScene
{
public:
        OtherScene(ISceneManager* scene_manager) : CountingScene{ scene_manager } { }

        SCENE_NO_ARGS_BUILDER(OtherScene)
};

}

class TestSystemSceneManagerDirty : public ::testing::Test
{
protected:
        static constexpr uint32_t SceneA = 10;
        static constexpr uint32_t SceneB = 11;

        SystemSceneManager& manager = SystemSceneManager::Instance();
        CountingScreen screen;

        void SetUp() override
        {
                manager.ClearScenes();
                manager.InvalidateAll();
                manager.AddSceneBuilder<CountingScene>(SceneA);
                manager.AddSceneBuilder<OtherScene>(SceneB);
                manager.SwitchScene(SceneA);
                manager.Loop();
        }

        void TearDown() override
        {
                manager.ClearScenes();
                manager.InvalidateAll();
                manager.OnFrameRendered();
        }
};

TEST_F(TestSystemSceneManagerDirty, FirstFrameIsFullRedraw)
{
        manager.Draw(screen);

        // фон менеджера + фон сцены
        EXPECT_EQ(screen.FillCount(), 2);
        EXPECT_EQ(screen.At(0, 0), BlueColor);
        EXPECT_EQ(screen.At(ScreenWidth - 1, ScreenHeight - 1), BlueColor);

        manager.OnFrameRendered();
}

TEST_F(TestSystemSceneManagerDirty, EmptyDirtyDrawsNothing)
{
        manager.Draw(screen);
        manager.OnFrameRendered();
        screen.ResetCounts();

        manager.Draw(screen);

        EXPECT_EQ(screen.FillCount(), 0);
        EXPECT_EQ(screen.SetCount(), 0);
}

TEST_F(TestSystemSceneManagerDirty, InvalidateRectDrawsOnlyThatRect)
{
        manager.Draw(screen);
        manager.OnFrameRendered();
        screen.FillScreen(RedColor);
        screen.ResetCounts();

        manager.InvalidateRect(MakeRect(10, 20, 30, 40));
        manager.Draw(screen);

        EXPECT_EQ(screen.FillCount(), 0);
        EXPECT_EQ(screen.At(10, 20), BlueColor);
        EXPECT_EQ(screen.At(39, 59), BlueColor);
        EXPECT_EQ(screen.At(9, 20), RedColor);
        EXPECT_EQ(screen.At(40, 59), RedColor);

        manager.OnFrameRendered();
}

TEST_F(TestSystemSceneManagerDirty, InvalidateAllForcesFullRedraw)
{
        manager.Draw(screen);
        manager.OnFrameRendered();
        screen.ResetCounts();

        manager.InvalidateAll();
        manager.Draw(screen);

        // фон менеджера + фон сцены
        EXPECT_EQ(screen.FillCount(), 2);
        EXPECT_EQ(screen.At(0, 0), BlueColor);

        manager.OnFrameRendered();
}

TEST_F(TestSystemSceneManagerDirty, SwitchSceneForcesFullRedraw)
{
        manager.Draw(screen);
        manager.OnFrameRendered();
        screen.ResetCounts();

        manager.SwitchScene(SceneB);
        manager.Loop();
        manager.Draw(screen);

        // фон менеджера + фон сцены
        EXPECT_EQ(screen.FillCount(), 2);
        EXPECT_EQ(screen.At(0, 0), BlueColor);

        manager.OnFrameRendered();
}

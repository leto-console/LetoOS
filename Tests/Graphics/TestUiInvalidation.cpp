#include <gtest/gtest.h>

#include <Graphics/Invalidation.hpp>
#include <LetoUI/Base/UI_Object.hpp>

namespace
{

Rect_i last_rect{};
int call_count = 0;

void TestHandler(const Rect_i& rect)
{
        last_rect = rect;
        call_count++;
}

class TestUIObject : public LetoNewUI::UI_Object
{
public:
        using UI_Object::UI_Object;
};

}

class TestUiInvalidation : public ::testing::Test
{
protected:
        void SetUp() override
        {
                call_count = 0;
                last_rect = Rect_i{};
                leto::graphics::SetInvalidationHandler(&TestHandler);
        }

        void TearDown() override
        {
                leto::graphics::SetInvalidationHandler(nullptr);
        }
};

TEST_F(TestUiInvalidation, SetPositionInvalidatesRect)
{
        TestUIObject object{ {20, 10} };
        call_count = 0;

        object.SetPosition({5, 7});

        ASSERT_EQ(call_count, 1);
        EXPECT_EQ(last_rect.pos.x, 5);
        EXPECT_EQ(last_rect.pos.y, 7);
        EXPECT_EQ(last_rect.size.x, 20);
        EXPECT_EQ(last_rect.size.y, 10);
}

TEST_F(TestUiInvalidation, SelectAndHideInvalidateRect)
{
        TestUIObject object{ {20, 10} };
        object.SetPosition({5, 7});
        call_count = 0;

        object.Select(true);
        EXPECT_EQ(call_count, 1);
        EXPECT_EQ(last_rect.pos.x, 5);
        EXPECT_EQ(last_rect.pos.y, 7);

        object.Select(false);
        EXPECT_EQ(call_count, 2);

        object.Hide();
        EXPECT_EQ(call_count, 3);
}

TEST_F(TestUiInvalidation, UnchangedStateDoesNotInvalidate)
{
        TestUIObject object{ {20, 10} };
        object.SetPosition({5, 7});
        call_count = 0;

        object.SetPosition({5, 7});
        object.Show(true);
        object.Select(false);

        EXPECT_EQ(call_count, 0);
}

TEST_F(TestUiInvalidation, ChildInvalidationReachesHandler)
{
        TestUIObject parent{ {100, 100} };
        TestUIObject child{ {20, 10}, &parent };
        call_count = 0;

        child.SetPosition({30, 40});

        ASSERT_GE(call_count, 1);
        EXPECT_EQ(last_rect.pos.x, 30);
        EXPECT_EQ(last_rect.pos.y, 40);
}

#include <gtest/gtest.h>

#include "UI/ScrollView.hpp"

class ScrollViewTests : public ::testing::Test
{
protected:
    void SetUp() override
    {
        scrollView = std::make_unique<ScrollView>(0, 0, 200, 300);
    }

    std::unique_ptr<ScrollView> scrollView;
};

TEST_F(ScrollViewTests, Constructor_WithDimensions_SetsViewportSize)
{
    // Arrange - from SetUp

    // Act
    int width = scrollView->getViewportWidth();
    int height = scrollView->getViewportHeight();

    // Assert
    EXPECT_EQ(200, width);
    EXPECT_EQ(300, height);
}

TEST_F(ScrollViewTests, Constructor_WithDimensions_SetsScrollOffsetToZero)
{
    // Arrange - from SetUp

    // Act
    float offset = scrollView->getScrollOffset();

    // Assert
    EXPECT_FLOAT_EQ(0.0f, offset);
}

TEST_F(ScrollViewTests, Constructor_WithDimensions_SetsContentHeightToViewportHeight)
{
    // Arrange - from SetUp

    // Act
    int contentHeight = scrollView->getContentHeight();

    // Assert
    EXPECT_EQ(300, contentHeight);
}

TEST_F(ScrollViewTests, SetContentHeight_WithValue_UpdatesContentHeight)
{
    // Arrange - from SetUp

    // Act
    scrollView->setContentHeight(500);
    int contentHeight = scrollView->getContentHeight();

    // Assert
    EXPECT_EQ(500, contentHeight);
}

TEST_F(ScrollViewTests, GetMaxScrollOffset_WhenContentFits_ReturnsZero)
{
    // Arrange
    scrollView->setContentHeight(200);

    // Act
    float maxOffset = scrollView->getMaxScrollOffset();

    // Assert
    EXPECT_FLOAT_EQ(0.0f, maxOffset);
}

TEST_F(ScrollViewTests, GetMaxScrollOffset_WhenContentOverflows_ReturnsOverflow)
{
    // Arrange
    scrollView->setContentHeight(500);

    // Act
    float maxOffset = scrollView->getMaxScrollOffset();

    // Assert
    EXPECT_FLOAT_EQ(200.0f, maxOffset);
}

TEST_F(ScrollViewTests, CanScroll_WhenContentFits_ReturnsFalse)
{
    // Arrange
    scrollView->setContentHeight(250);

    // Act
    bool canScroll = scrollView->canScroll();

    // Assert
    EXPECT_FALSE(canScroll);
}

TEST_F(ScrollViewTests, CanScroll_WhenContentOverflows_ReturnsTrue)
{
    // Arrange
    scrollView->setContentHeight(500);

    // Act
    bool canScroll = scrollView->canScroll();

    // Assert
    EXPECT_TRUE(canScroll);
}

TEST_F(ScrollViewTests, SetScrollOffset_WithValidValue_SetsOffset)
{
    // Arrange
    scrollView->setContentHeight(500);

    // Act
    scrollView->setScrollOffset(100.0f);
    float offset = scrollView->getScrollOffset();

    // Assert
    EXPECT_FLOAT_EQ(100.0f, offset);
}

TEST_F(ScrollViewTests, SetScrollOffset_WithNegativeValue_ClampsToZero)
{
    // Arrange
    scrollView->setContentHeight(500);

    // Act
    scrollView->setScrollOffset(-50.0f);
    float offset = scrollView->getScrollOffset();

    // Assert
    EXPECT_FLOAT_EQ(0.0f, offset);
}

TEST_F(ScrollViewTests, SetScrollOffset_WithExcessiveValue_ClampsToMax)
{
    // Arrange
    scrollView->setContentHeight(500);

    // Act
    scrollView->setScrollOffset(300.0f);
    float offset = scrollView->getScrollOffset();

    // Assert
    EXPECT_FLOAT_EQ(200.0f, offset);
}

TEST_F(ScrollViewTests, ScrollToTop_AfterScrolling_SetsOffsetToZero)
{
    // Arrange
    scrollView->setContentHeight(500);
    scrollView->setScrollOffset(150.0f);

    // Act
    scrollView->scrollToTop();
    float offset = scrollView->getScrollOffset();

    // Assert
    EXPECT_FLOAT_EQ(0.0f, offset);
}

TEST_F(ScrollViewTests, ScrollToBottom_WithOverflow_SetsOffsetToMax)
{
    // Arrange
    scrollView->setContentHeight(500);

    // Act
    scrollView->scrollToBottom();
    float offset = scrollView->getScrollOffset();

    // Assert
    EXPECT_FLOAT_EQ(200.0f, offset);
}

TEST_F(ScrollViewTests, GetChildOffsetY_WhenNotScrolled_ReturnsZero)
{
    // Arrange - from SetUp

    // Act
    int childOffset = scrollView->getChildOffsetY();

    // Assert
    EXPECT_EQ(0, childOffset);
}

TEST_F(ScrollViewTests, GetChildOffsetY_WhenScrolled_ReturnsNegativeOffset)
{
    // Arrange
    scrollView->setContentHeight(500);
    scrollView->setScrollOffset(75.0f);

    // Act
    int childOffset = scrollView->getChildOffsetY();

    // Assert
    EXPECT_EQ(-75, childOffset);
}

TEST_F(ScrollViewTests, SetContentHeight_WhenScrolledPastNewMax_ClampsOffset)
{
    // Arrange
    scrollView->setContentHeight(600);
    scrollView->setScrollOffset(250.0f);

    // Act
    scrollView->setContentHeight(400);
    float offset = scrollView->getScrollOffset();

    // Assert
    EXPECT_FLOAT_EQ(100.0f, offset);
}

#include <gtest/gtest.h>

#include "ColorUtils.hpp"

namespace
{
    bool colorsEqual(Color a, Color b)
    {
        return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
    }
}

class ColorUtilsTests : public ::testing::Test
{
};

TEST_F(ColorUtilsTests, GetColorForLevelDifference_SixOrMoreAbove_ReturnsPurple)
{
    Color expected = PURPLE;

    Color color = ColorUtils::getColorForLevelDifference(6);

    EXPECT_TRUE(colorsEqual(expected, color));
}

TEST_F(ColorUtilsTests, GetColorForLevelDifference_TenAbove_ReturnsPurple)
{
    Color expected = PURPLE;

    Color color = ColorUtils::getColorForLevelDifference(10);

    EXPECT_TRUE(colorsEqual(expected, color));
}

TEST_F(ColorUtilsTests, GetColorForLevelDifference_FourAbove_ReturnsRed)
{
    Color expected = RED;

    Color color = ColorUtils::getColorForLevelDifference(4);

    EXPECT_TRUE(colorsEqual(expected, color));
}

TEST_F(ColorUtilsTests, GetColorForLevelDifference_FiveAbove_ReturnsRed)
{
    Color expected = RED;

    Color color = ColorUtils::getColorForLevelDifference(5);

    EXPECT_TRUE(colorsEqual(expected, color));
}

TEST_F(ColorUtilsTests, GetColorForLevelDifference_TwoAbove_ReturnsDarkOrange)
{
    Color expected{255, 140, 0, 255};

    Color color = ColorUtils::getColorForLevelDifference(2);

    EXPECT_TRUE(colorsEqual(expected, color));
}

TEST_F(ColorUtilsTests, GetColorForLevelDifference_ThreeAbove_ReturnsDarkOrange)
{
    Color expected{255, 140, 0, 255};

    Color color = ColorUtils::getColorForLevelDifference(3);

    EXPECT_TRUE(colorsEqual(expected, color));
}

TEST_F(ColorUtilsTests, GetColorForLevelDifference_ZeroOrOneAbove_ReturnsYellow)
{
    Color expected = YELLOW;

    Color color0 = ColorUtils::getColorForLevelDifference(0);
    Color color1 = ColorUtils::getColorForLevelDifference(1);

    EXPECT_TRUE(colorsEqual(expected, color0));
    EXPECT_TRUE(colorsEqual(expected, color1));
}

TEST_F(ColorUtilsTests, GetColorForLevelDifference_OneOrTwoBelow_ReturnsBlue)
{
    Color expected = BLUE;

    Color colorMinus1 = ColorUtils::getColorForLevelDifference(-1);
    Color colorMinus2 = ColorUtils::getColorForLevelDifference(-2);

    EXPECT_TRUE(colorsEqual(expected, colorMinus1));
    EXPECT_TRUE(colorsEqual(expected, colorMinus2));
}

TEST_F(ColorUtilsTests, GetColorForLevelDifference_ThreeToFiveBelow_ReturnsGreen)
{
    Color expected = GREEN;

    Color colorMinus3 = ColorUtils::getColorForLevelDifference(-3);
    Color colorMinus4 = ColorUtils::getColorForLevelDifference(-4);
    Color colorMinus5 = ColorUtils::getColorForLevelDifference(-5);

    EXPECT_TRUE(colorsEqual(expected, colorMinus3));
    EXPECT_TRUE(colorsEqual(expected, colorMinus4));
    EXPECT_TRUE(colorsEqual(expected, colorMinus5));
}

TEST_F(ColorUtilsTests, GetColorForLevelDifference_SixOrMoreBelow_ReturnsGray)
{
    Color expected = GRAY;

    Color colorMinus6 = ColorUtils::getColorForLevelDifference(-6);
    Color colorMinus10 = ColorUtils::getColorForLevelDifference(-10);

    EXPECT_TRUE(colorsEqual(expected, colorMinus6));
    EXPECT_TRUE(colorsEqual(expected, colorMinus10));
}

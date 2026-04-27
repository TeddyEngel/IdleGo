#include "ColorUtils.hpp"

namespace ColorUtils
{

Color getColorForLevelDifference(int resourceLevelMinusPlayerLevel)
{
    if (resourceLevelMinusPlayerLevel >= 6)
        return PURPLE;
    if (resourceLevelMinusPlayerLevel >= 4)
        return RED;
    if (resourceLevelMinusPlayerLevel >= 2)
        return Color{255, 140, 0, 255};
    if (resourceLevelMinusPlayerLevel >= 0)
        return YELLOW;
    if (resourceLevelMinusPlayerLevel >= -2)
        return BLUE;
    if (resourceLevelMinusPlayerLevel >= -5)
        return GREEN;
    return GRAY;
}

}

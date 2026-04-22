#ifndef MATH_UTILS_HPP
#define MATH_UTILS_HPP

#include "models/ScalingCurve.hpp"

namespace MathUtils
{

float applyScalingCurve(ScalingCurve curve, float value, float base);

}

#endif

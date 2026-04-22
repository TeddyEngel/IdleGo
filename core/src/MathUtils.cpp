#include "MathUtils.hpp"

#include <cmath>

namespace MathUtils
{

float applyScalingCurve(ScalingCurve curve, float value, float base)
{
    switch (curve)
    {
        case ScalingCurve::None:
            return 1.0f;
        case ScalingCurve::Linear:
            return value;
        case ScalingCurve::Sqrt:
            return std::sqrt(value);
        case ScalingCurve::Log:
            return std::log(value + 1.0f);
        case ScalingCurve::Exponential:
            return std::pow(base, value - 1.0f);
    }
    return 1.0f;
}

}

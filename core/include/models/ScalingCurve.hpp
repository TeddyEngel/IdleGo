#ifndef SCALING_CURVE_HPP
#define SCALING_CURVE_HPP

enum class ScalingCurve
{
    None,        // Always 1 (no scaling)
    Linear,      // x
    Sqrt,        // sqrt(x)
    Log,         // log(x + 1)
    Exponential  // pow(base, x - 1)
};

#endif

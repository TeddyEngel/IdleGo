#include "BigNumber.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <sstream>

namespace
{
    const char* kSuffixes[] = {
        "", "K", "M", "B", "T", "Qa", "Qi", "Sx", "Sp", "Oc", "No", "Dc",
        "UDc", "DDc", "TDc", "QaDc", "QiDc", "SxDc", "SpDc", "OcDc", "NoDc", "Vg",
        "UVg", "DVg", "TVg", "QaVg", "QiVg", "SxVg", "SpVg", "OcVg", "NoVg", "Tg",
        "UTg", "DTg", "TTg", "QaTg", "QiTg", "SxTg", "SpTg", "OcTg", "NoTg", "Qag",
        "UQag", "DQag", "TQag", "QaQag", "QiQag", "SxQag", "SpQag", "OcQag", "NoQag", "Qig",
        "UQig", "DQig", "TQig", "QaQig", "QiQig", "SxQig", "SpQig", "OcQig", "NoQig", "Sxg",
        "USxg", "DSxg", "TSxg", "QaSxg", "QiSxg", "SxSxg", "SpSxg", "OcSxg", "NoSxg", "Spg",
        "USpg", "DSpg", "TSpg", "QaSpg", "QiSpg", "SxSpg", "SpSpg", "OcSpg", "NoSpg", "Ocg",
        "UOcg", "DOcg", "TOcg", "QaOcg", "QiOcg", "SxOcg", "SpOcg", "OcOcg", "NoOcg", "Nog",
        "UNog", "DNog", "TNog", "QaNog", "QiNog", "SxNog", "SpNog", "OcNog", "NoNog", "Ct"
    };
    constexpr int kSuffixCount = sizeof(kSuffixes) / sizeof(kSuffixes[0]);

    int64_t scaleFromDouble(double value)
    {
        return static_cast<int64_t>(std::round(value * BigNumber::kMantissaScale));
    }
}

const BigNumber BigNumber::Zero(0, 0, true);
const BigNumber BigNumber::One(kMantissaScale, 0, true);

BigNumber::BigNumber()
    : _mantissa(0)
    , _exponent(0)
{
}

BigNumber::BigNumber(double value)
    : _mantissa(0)
    , _exponent(0)
{
    if (!std::isfinite(value) || value == 0.0)
    {
        _mantissa = 0;
        _exponent = 0;
        return;
    }

    bool negative = value < 0;
    double absValue = std::abs(value);

    while (absValue >= static_cast<double>(kBase))
    {
        absValue /= static_cast<double>(kBase);
        _exponent++;
    }

    _mantissa = scaleFromDouble(absValue);
    if (negative)
        _mantissa = -_mantissa;

    normalize();
}

BigNumber::BigNumber(int value)
    : _mantissa(static_cast<int64_t>(value) * kMantissaScale)
    , _exponent(0)
{
    normalize();
}

BigNumber::BigNumber(int64_t value)
    : _mantissa(value * kMantissaScale)
    , _exponent(0)
{
    normalize();
}

BigNumber::BigNumber(double mantissa, int64_t exponent)
    : _mantissa(scaleFromDouble(mantissa))
    , _exponent(exponent)
{
    normalize();
}

BigNumber::BigNumber(int64_t mantissa, int64_t exponent, bool alreadyScaled)
    : _mantissa(alreadyScaled ? mantissa : mantissa * kMantissaScale)
    , _exponent(exponent)
{
    normalize();
}

void BigNumber::normalize()
{
    if (_mantissa == 0)
    {
        _exponent = 0;
        return;
    }

    bool negative = _mantissa < 0;
    if (negative)
        _mantissa = -_mantissa;

    while (_mantissa >= kMantissaMax)
    {
        _mantissa /= kBase;
        _exponent++;
    }

    while (_mantissa < kMantissaMin && _exponent > 0)
    {
        _mantissa *= kBase;
        _exponent--;
    }

    if (_exponent < 0)
    {
        while (_exponent < 0 && _mantissa > 0)
        {
            _mantissa /= kBase;
            _exponent++;
        }
        if (_mantissa == 0)
            _exponent = 0;
    }

    if (negative)
        _mantissa = -_mantissa;
}

BigNumber BigNumber::operator+(const BigNumber& other) const
{
    if (isZero())
        return other;
    if (other.isZero())
        return *this;

    int64_t expDiff = _exponent - other._exponent;

    if (expDiff > 6)
        return *this;
    if (expDiff < -6)
        return other;

    int64_t thisMantissa = _mantissa;
    int64_t otherMantissa = other._mantissa;
    int64_t resultExp = std::max(_exponent, other._exponent);

    while (expDiff > 0)
    {
        otherMantissa /= kBase;
        expDiff--;
    }
    while (expDiff < 0)
    {
        thisMantissa /= kBase;
        expDiff++;
    }

    BigNumber result;
    result._mantissa = thisMantissa + otherMantissa;
    result._exponent = resultExp;
    result.normalize();
    return result;
}

BigNumber BigNumber::operator-(const BigNumber& other) const
{
    return *this + (-other);
}

BigNumber BigNumber::operator*(const BigNumber& other) const
{
    __int128 product = static_cast<__int128>(_mantissa) * other._mantissa;
    int64_t resultMantissa = static_cast<int64_t>(product / kMantissaScale);
    
    BigNumber result;
    result._mantissa = resultMantissa;
    result._exponent = _exponent + other._exponent;
    result.normalize();
    return result;
}

BigNumber BigNumber::operator/(const BigNumber& other) const
{
    if (other.isZero())
        return Zero;

    __int128 scaled = static_cast<__int128>(_mantissa) * kMantissaScale;
    int64_t resultMantissa = static_cast<int64_t>(scaled / other._mantissa);
    
    BigNumber result;
    result._mantissa = resultMantissa;
    result._exponent = _exponent - other._exponent;
    result.normalize();
    return result;
}

BigNumber& BigNumber::operator+=(const BigNumber& other)
{
    *this = *this + other;
    return *this;
}

BigNumber& BigNumber::operator-=(const BigNumber& other)
{
    *this = *this - other;
    return *this;
}

BigNumber& BigNumber::operator*=(const BigNumber& other)
{
    *this = *this * other;
    return *this;
}

BigNumber& BigNumber::operator/=(const BigNumber& other)
{
    *this = *this / other;
    return *this;
}

BigNumber BigNumber::operator-() const
{
    BigNumber result = *this;
    result._mantissa = -result._mantissa;
    return result;
}

bool BigNumber::operator==(const BigNumber& other) const
{
    if (isZero() && other.isZero())
        return true;
    return _exponent == other._exponent && _mantissa == other._mantissa;
}

bool BigNumber::operator!=(const BigNumber& other) const
{
    return !(*this == other);
}

bool BigNumber::operator<(const BigNumber& other) const
{
    if (isNegative() != other.isNegative())
        return isNegative();

    bool bothNegative = isNegative();

    if (_exponent != other._exponent)
        return bothNegative ? (_exponent > other._exponent) : (_exponent < other._exponent);

    return bothNegative ? (_mantissa > other._mantissa) : (_mantissa < other._mantissa);
}

bool BigNumber::operator<=(const BigNumber& other) const
{
    return *this < other || *this == other;
}

bool BigNumber::operator>(const BigNumber& other) const
{
    return other < *this;
}

bool BigNumber::operator>=(const BigNumber& other) const
{
    return other <= *this;
}

bool BigNumber::operator==(int other) const
{
    return *this == BigNumber(other);
}

bool BigNumber::operator!=(int other) const
{
    return *this != BigNumber(other);
}

bool BigNumber::operator<(int other) const
{
    return *this < BigNumber(other);
}

bool BigNumber::operator<=(int other) const
{
    return *this <= BigNumber(other);
}

bool BigNumber::operator>(int other) const
{
    return *this > BigNumber(other);
}

bool BigNumber::operator>=(int other) const
{
    return *this >= BigNumber(other);
}

BigNumber BigNumber::pow(const BigNumber& base, double exponent)
{
    if (base.isZero())
        return Zero;
    if (exponent == 0.0)
        return One;

    double mantissaDouble = static_cast<double>(std::abs(base._mantissa)) / kMantissaScale;
    double log10Value = std::log10(mantissaDouble) + base._exponent * 3.0;
    double newLog10 = log10Value * exponent;

    int64_t newExp = static_cast<int64_t>(std::floor(newLog10 / 3.0));
    double remainder = newLog10 - newExp * 3.0;
    double newMantissa = std::pow(10.0, remainder);

    if (base.isNegative() && std::fmod(exponent, 2.0) != 0.0)
        newMantissa = -newMantissa;

    return BigNumber(scaleFromDouble(newMantissa), newExp, true);
}

BigNumber BigNumber::sqrt(const BigNumber& value)
{
    return pow(value, 0.5);
}

BigNumber BigNumber::floor(const BigNumber& value)
{
    if (value._exponent < 0)
        return Zero;
    if (value._exponent >= 5)
        return value;

    double fullValue = (static_cast<double>(value._mantissa) / kMantissaScale) * std::pow(static_cast<double>(kBase), value._exponent);
    return BigNumber(std::floor(fullValue));
}

BigNumber BigNumber::ceil(const BigNumber& value)
{
    if (value._exponent < 0)
        return value.isPositive() ? One : Zero;
    if (value._exponent >= 5)
        return value;

    double fullValue = (static_cast<double>(value._mantissa) / kMantissaScale) * std::pow(static_cast<double>(kBase), value._exponent);
    return BigNumber(std::ceil(fullValue));
}

BigNumber BigNumber::abs(const BigNumber& value)
{
    BigNumber result = value;
    if (result._mantissa < 0)
        result._mantissa = -result._mantissa;
    return result;
}

BigNumber BigNumber::max(const BigNumber& a, const BigNumber& b)
{
    return a > b ? a : b;
}

BigNumber BigNumber::min(const BigNumber& a, const BigNumber& b)
{
    return a < b ? a : b;
}

double BigNumber::toDouble() const
{
    if (_exponent > 102)
        return std::numeric_limits<double>::infinity();
    return (static_cast<double>(_mantissa) / kMantissaScale) * std::pow(static_cast<double>(kBase), _exponent);
}

int BigNumber::toInt() const
{
    double value = toDouble();
    if (value > std::numeric_limits<int>::max())
        return std::numeric_limits<int>::max();
    if (value < std::numeric_limits<int>::min())
        return std::numeric_limits<int>::min();
    return static_cast<int>(value);
}

int64_t BigNumber::toInt64() const
{
    double value = toDouble();
    if (value > static_cast<double>(std::numeric_limits<int64_t>::max()))
        return std::numeric_limits<int64_t>::max();
    if (value < static_cast<double>(std::numeric_limits<int64_t>::min()))
        return std::numeric_limits<int64_t>::min();
    return static_cast<int64_t>(value);
}

bool BigNumber::isZero() const
{
    return _mantissa == 0;
}

bool BigNumber::isNegative() const
{
    return _mantissa < 0;
}

bool BigNumber::isPositive() const
{
    return _mantissa > 0;
}

bool BigNumber::isFinite() const
{
    return _exponent <= 102;
}

double BigNumber::getMantissa() const
{
    return static_cast<double>(_mantissa) / kMantissaScale;
}

std::string BigNumber::toString() const
{
    if (isZero())
        return "0";

    if (_exponent == 0 || (_exponent == 1 && std::abs(_mantissa) < 10 * kMantissaScale))
    {
        double value = toDouble();
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << value;
        std::string result = oss.str();
        size_t dotPos = result.find('.');
        if (dotPos != std::string::npos)
        {
            size_t lastNonZero = result.find_last_not_of('0');
            if (lastNonZero == dotPos)
                result = result.substr(0, dotPos);
            else if (lastNonZero != std::string::npos)
                result = result.substr(0, lastNonZero + 1);
        }
        return result;
    }

    return toStringWithSuffix();
}

std::string BigNumber::toStringWithSuffix() const
{
    if (isZero())
        return "0";

    bool negative = isNegative();
    double absMantissa = static_cast<double>(std::abs(_mantissa)) / kMantissaScale;
    int64_t exp = _exponent;

    if (exp < 0 || exp >= kSuffixCount)
        return toScientificNotation();

    std::ostringstream oss;
    if (negative)
        oss << "-";

    if (absMantissa >= 100.0)
        oss << std::fixed << std::setprecision(0) << absMantissa;
    else if (absMantissa >= 10.0)
        oss << std::fixed << std::setprecision(1) << absMantissa;
    else
        oss << std::fixed << std::setprecision(2) << absMantissa;

    std::string numStr = oss.str();
    size_t dotPos = numStr.find('.');
    if (dotPos != std::string::npos)
    {
        size_t lastNonZero = numStr.find_last_not_of('0');
        if (lastNonZero == dotPos)
            numStr = numStr.substr(0, dotPos);
        else if (lastNonZero != std::string::npos)
            numStr = numStr.substr(0, lastNonZero + 1);
    }

    return numStr + kSuffixes[exp];
}

std::string BigNumber::toScientificNotation() const
{
    if (isZero())
        return "0";

    double mantissaDouble = static_cast<double>(std::abs(_mantissa)) / kMantissaScale;
    double log10Val = std::log10(mantissaDouble) + _exponent * 3.0;
    int64_t exp10 = static_cast<int64_t>(std::floor(log10Val));
    double mantissa = mantissaDouble * std::pow(10.0, _exponent * 3.0 - exp10);

    std::ostringstream oss;
    if (isNegative())
        oss << "-";
    oss << std::fixed << std::setprecision(2) << mantissa << "e" << exp10;

    return oss.str();
}

BigNumber BigNumber::fromComponents(double mantissa, int64_t exponent)
{
    return BigNumber(scaleFromDouble(mantissa), exponent, true);
}

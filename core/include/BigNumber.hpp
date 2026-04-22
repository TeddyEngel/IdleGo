#ifndef BIG_NUMBER_HPP
#define BIG_NUMBER_HPP

#include <string>
#include <cstdint>

class BigNumber
{
public:
    BigNumber();
    explicit BigNumber(double value);
    explicit BigNumber(int value);
    explicit BigNumber(int64_t value);
    BigNumber(double mantissa, int64_t exponent);
    BigNumber(int64_t mantissa, int64_t exponent, bool alreadyScaled);

    BigNumber operator+(const BigNumber& other) const;
    BigNumber operator-(const BigNumber& other) const;
    BigNumber operator*(const BigNumber& other) const;
    BigNumber operator/(const BigNumber& other) const;

    BigNumber& operator+=(const BigNumber& other);
    BigNumber& operator-=(const BigNumber& other);
    BigNumber& operator*=(const BigNumber& other);
    BigNumber& operator/=(const BigNumber& other);

    BigNumber operator-() const;

    bool operator==(const BigNumber& other) const;
    bool operator!=(const BigNumber& other) const;
    bool operator<(const BigNumber& other) const;
    bool operator<=(const BigNumber& other) const;
    bool operator>(const BigNumber& other) const;
    bool operator>=(const BigNumber& other) const;

    bool operator==(int other) const;
    bool operator!=(int other) const;
    bool operator<(int other) const;
    bool operator<=(int other) const;
    bool operator>(int other) const;
    bool operator>=(int other) const;

    static BigNumber pow(const BigNumber& base, double exponent);
    static BigNumber sqrt(const BigNumber& value);
    static BigNumber floor(const BigNumber& value);
    static BigNumber ceil(const BigNumber& value);
    static BigNumber abs(const BigNumber& value);
    static BigNumber max(const BigNumber& a, const BigNumber& b);
    static BigNumber min(const BigNumber& a, const BigNumber& b);

    double toDouble() const;
    int toInt() const;
    int64_t toInt64() const;
    bool isZero() const;
    bool isNegative() const;
    bool isPositive() const;
    bool isFinite() const;

    std::string toString() const;
    std::string toStringWithSuffix() const;
    std::string toScientificNotation() const;

    double getMantissa() const;
    int64_t getExponent() const { return _exponent; }

    static BigNumber fromComponents(double mantissa, int64_t exponent);

    static const BigNumber Zero;
    static const BigNumber One;

    static constexpr int64_t kMantissaScale = 1000000;
    static constexpr int64_t kBase = 1000;
    static constexpr int64_t kMantissaMin = kMantissaScale;
    static constexpr int64_t kMantissaMax = kMantissaScale * kBase;

private:
    void normalize();

    int64_t _mantissa;
    int64_t _exponent;
};

inline BigNumber operator+(int lhs, const BigNumber& rhs) { return BigNumber(lhs) + rhs; }
inline BigNumber operator-(int lhs, const BigNumber& rhs) { return BigNumber(lhs) - rhs; }
inline BigNumber operator*(int lhs, const BigNumber& rhs) { return BigNumber(lhs) * rhs; }
inline BigNumber operator/(int lhs, const BigNumber& rhs) { return BigNumber(lhs) / rhs; }

inline bool operator==(int lhs, const BigNumber& rhs) { return BigNumber(lhs) == rhs; }
inline bool operator!=(int lhs, const BigNumber& rhs) { return BigNumber(lhs) != rhs; }
inline bool operator<(int lhs, const BigNumber& rhs) { return BigNumber(lhs) < rhs; }
inline bool operator<=(int lhs, const BigNumber& rhs) { return BigNumber(lhs) <= rhs; }
inline bool operator>(int lhs, const BigNumber& rhs) { return BigNumber(lhs) > rhs; }
inline bool operator>=(int lhs, const BigNumber& rhs) { return BigNumber(lhs) >= rhs; }

#endif

#ifndef HARD_CURRENCY_MANAGER_HPP
#define HARD_CURRENCY_MANAGER_HPP

#include "Signal.hpp"

#include <cstdint>

class HardCurrencyManager
{
public:
    int64_t getBalance() const;
    void setBalance(int64_t balance);
    void addCurrency(int64_t amount);
    bool spendCurrency(int64_t amount);
    bool canAfford(int64_t amount) const;

    void reset();

    Signal<int64_t> balanceChanged;

private:
    int64_t _balance = 0;
};

#endif

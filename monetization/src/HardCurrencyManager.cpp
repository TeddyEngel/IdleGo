#include "HardCurrencyManager.hpp"

int64_t HardCurrencyManager::getBalance() const
{
    return _balance;
}

void HardCurrencyManager::setBalance(int64_t balance)
{
    if (_balance == balance)
        return;

    _balance = balance;
    balanceChanged.emit(_balance);
}

void HardCurrencyManager::addCurrency(int64_t amount)
{
    if (amount <= 0)
        return;

    _balance += amount;
    balanceChanged.emit(_balance);
}

bool HardCurrencyManager::spendCurrency(int64_t amount)
{
    if (!canAfford(amount))
        return false;

    _balance -= amount;
    balanceChanged.emit(_balance);
    return true;
}

bool HardCurrencyManager::canAfford(int64_t amount) const
{
    return _balance >= amount;
}

void HardCurrencyManager::reset()
{
    setBalance(0);
}

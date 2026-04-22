#ifndef PURCHASE_SUCCEEDED_EVENT_HPP
#define PURCHASE_SUCCEEDED_EVENT_HPP

#include <string>

struct PurchaseSucceededEvent
{
    std::string productId;
    std::string transactionId;
};

#endif

#ifndef PURCHASE_FAILED_EVENT_HPP
#define PURCHASE_FAILED_EVENT_HPP

#include <string>

struct PurchaseFailedEvent
{
    std::string productId;
    std::string reason;
};

#endif

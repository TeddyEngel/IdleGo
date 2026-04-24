#ifndef URL_UTILS_HPP
#define URL_UTILS_HPP

#include <string>
#include <cctype>
#include <iomanip>
#include <sstream>

namespace UrlUtils
{

inline std::string encodeQueryParameter(const std::string& value)
{
    std::ostringstream escaped;
    escaped.fill('0');
    escaped << std::hex;

    for (char c : value)
    {
        if (std::isalnum(static_cast<unsigned char>(c)) || c == '-' || c == '_' || c == '.' || c == '~')
            escaped << c;
        else
            escaped << '%' << std::setw(2) << static_cast<int>(static_cast<unsigned char>(c));
    }

    return escaped.str();
}

inline bool isValidStripeUrl(const std::string& url)
{
    static const std::string kStripeCheckoutPrefix = "https://checkout.stripe.com/";
    static const std::string kStripeBillingPrefix = "https://billing.stripe.com/";
    
    return url.rfind(kStripeCheckoutPrefix, 0) == 0 || 
           url.rfind(kStripeBillingPrefix, 0) == 0;
}

} // namespace UrlUtils

#endif

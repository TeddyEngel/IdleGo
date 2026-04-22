#ifndef I_USER_IDENTITY_PROVIDER_HPP
#define I_USER_IDENTITY_PROVIDER_HPP

#include <string>

class IUserIdentityProvider
{
public:
    virtual ~IUserIdentityProvider() = default;

    virtual const std::string& getId() const = 0;
};

#endif

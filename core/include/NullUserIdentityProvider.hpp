#ifndef NULL_USER_IDENTITY_PROVIDER_HPP
#define NULL_USER_IDENTITY_PROVIDER_HPP

#include "interfaces/IUserIdentityProvider.hpp"

#include <string>

class NullUserIdentityProvider : public IUserIdentityProvider
{
public:
    NullUserIdentityProvider() : _id("test-user-id") {}
    explicit NullUserIdentityProvider(const std::string& id) : _id(id) {}

    const std::string& getId() const override { return _id; }

private:
    std::string _id;
};

#endif

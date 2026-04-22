#ifndef NULL_WINDOW_PROVIDER_HPP
#define NULL_WINDOW_PROVIDER_HPP

#include "interfaces/IWindowProvider.hpp"

class NullWindowProvider : public IWindowProvider
{
public:
    int getWidth() const override { return 800; }
    int getHeight() const override { return 600; }
};

#endif

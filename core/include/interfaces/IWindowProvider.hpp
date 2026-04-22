#ifndef I_WINDOW_PROVIDER_HPP
#define I_WINDOW_PROVIDER_HPP

class IWindowProvider
{
public:
    virtual ~IWindowProvider() = default;

    virtual int getWidth() const = 0;
    virtual int getHeight() const = 0;
};

#endif

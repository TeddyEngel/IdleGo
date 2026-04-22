#ifndef I_FONT_MANAGER_HPP
#define I_FONT_MANAGER_HPP

#include "FontResource.hpp"

class IFontManager
{
public:
    virtual ~IFontManager() = default;

    virtual bool init() = 0;
    virtual void deinit() = 0;
    virtual FontHandle getMechaFont() const = 0;
};

#endif

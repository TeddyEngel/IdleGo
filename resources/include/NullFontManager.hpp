#ifndef NULL_FONT_MANAGER_HPP
#define NULL_FONT_MANAGER_HPP

#include "interfaces/IFontManager.hpp"

class NullFontManager : public IFontManager
{
public:
    bool init() override
    {
        _nullFont = std::make_shared<FontResource>(Font{});
        return true;
    }
    void deinit() override { _nullFont.reset(); }
    FontHandle getMechaFont() const override { return _nullFont; }

private:
    FontHandle _nullFont;
};

#endif

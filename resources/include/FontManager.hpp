#ifndef FONT_MANAGER_HPP
#define FONT_MANAGER_HPP

#include "interfaces/IFontManager.hpp"

class FontManager : public IFontManager
{
public:
    bool init() override;
    void deinit() override;

    FontHandle getMechaFont() const override { return _mechaFont; }

private:
    FontHandle _mechaFont;
};

#endif

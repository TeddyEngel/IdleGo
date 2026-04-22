#include "FontManager.hpp"

#include "FontResource.hpp"
#include "Log.hpp"

#include <memory>

bool FontManager::init()
{
    _mechaFont = std::make_shared<FontResource>("assets/fonts/mecha.png");

    if (!_mechaFont->isValid())
    {
        LOG_ERROR("Failed to load font: assets/fonts/mecha.png");
        return false;
    }

    return true;
}

void FontManager::deinit()
{
    _mechaFont.reset();
}

#ifndef TEXTURE_DEBUG_INFO_HPP
#define TEXTURE_DEBUG_INFO_HPP

#include <string>
#include <utility>
#include <vector>

struct TextureDebugInfo
{
    size_t cachedCount;
    size_t activeCount;
    std::vector<std::pair<std::string, int>> textures;
};

#endif

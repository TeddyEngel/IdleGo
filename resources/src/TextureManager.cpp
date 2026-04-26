#include "TextureManager.hpp"

bool TextureManager::init()
{
    // preload({
    //     "assets/sprites/ressources/Dirt.png"
        // "assets/sprites/ressources/Cracks25.png",
        // "assets/sprites/ressources/Cracks50.png",
        // "assets/sprites/ressources/Cracks75.png"
    // });
    return true;
}

void TextureManager::deinit()
{
    _preloadedTextures.clear();
    _cache.clear();
}

TextureHandle TextureManager::getTexture(const std::string& path)
{
    auto it = _cache.find(path);
    if (it != _cache.end())
    {
        if (auto handle = it->second.lock())
            return handle;
        _cache.erase(it);
    }

    auto resource = std::make_shared<TextureResource>(path);
    _cache[path] = resource;
    return resource;
}

void TextureManager::preload(const std::vector<std::string>& paths)
{
    for (const auto& path : paths)
    {
        auto handle = getTexture(path);
        if (handle && handle->isValid())
            _preloadedTextures.push_back(handle);
    }
}

TextureDebugInfo TextureManager::getDebugInfo() const
{
    TextureDebugInfo info;
    info.cachedCount = _cache.size();
    info.activeCount = 0;

    for (const auto& [path, weakPtr] : _cache)
    {
        if (auto handle = weakPtr.lock())
        {
            info.activeCount++;
            info.textures.emplace_back(path, static_cast<int>(handle.use_count()));
        }
    }

    return info;
}

void TextureManager::cleanupExpired()
{
    for (auto it = _cache.begin(); it != _cache.end();)
    {
        if (it->second.expired())
            it = _cache.erase(it);
        else
            ++it;
    }
}

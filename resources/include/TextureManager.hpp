#ifndef TEXTURE_MANAGER_HPP
#define TEXTURE_MANAGER_HPP

#include "interfaces/ITextureManager.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

class TextureManager : public ITextureManager
{
public:
    bool init() override;
    void deinit() override;

    TextureHandle getTexture(const std::string& path) override;
    void preload(const std::vector<std::string>& paths) override;

    TextureDebugInfo getDebugInfo() const override;

private:
    void cleanupExpired();

    std::unordered_map<std::string, std::weak_ptr<TextureResource>> _cache;
    
    // Holds shared_ptr handles to keep preloaded textures alive.
    // Without this, preloaded textures would be immediately released
    // since _cache only stores weak_ptr.
    std::vector<TextureHandle> _preloadedTextures;
};

#endif

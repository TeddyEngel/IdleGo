#ifndef NULL_TEXTURE_MANAGER_HPP
#define NULL_TEXTURE_MANAGER_HPP

#include "interfaces/ITextureManager.hpp"

class NullTextureManager : public ITextureManager
{
public:
    bool init() override { return true; }
    void deinit() override {}

    TextureHandle getTexture(const std::string& path) override
    {
        (void)path;
        return nullptr;
    }

    void preload(const std::vector<std::string>& paths) override
    {
        (void)paths;
    }

    TextureDebugInfo getDebugInfo() const override
    {
        return TextureDebugInfo{0, 0, {}};
    }
};

#endif

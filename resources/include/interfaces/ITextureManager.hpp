#ifndef I_TEXTURE_MANAGER_HPP
#define I_TEXTURE_MANAGER_HPP

#include "TextureDebugInfo.hpp"
#include "TextureResource.hpp"

#include <string>
#include <vector>

class ITextureManager
{
public:
    virtual ~ITextureManager() = default;

    virtual bool init() = 0;
    virtual void deinit() = 0;

    virtual TextureHandle getTexture(const std::string& path) = 0;
    virtual void preload(const std::vector<std::string>& paths) = 0;

    virtual TextureDebugInfo getDebugInfo() const = 0;
};

#endif

#ifndef TEXTURE_UTILS_HPP
#define TEXTURE_UTILS_HPP

#include "TextureResource.hpp"

inline bool isTextureHandleValid(const TextureHandle& handle)
{
    return handle && handle->isValid();
}

inline const Texture2D& getTextureFromHandle(const TextureHandle& handle)
{
    return handle->get();
}

#endif

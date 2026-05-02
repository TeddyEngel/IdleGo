#ifndef IMAGE_POOL_HPP
#define IMAGE_POOL_HPP

#include <raylib.h>

#include <cstring>
#include <unordered_map>

class ImagePool
{
public:
    ~ImagePool()
    {
        clear();
    }
    
    ImagePool() = default;
    ImagePool(const ImagePool&) = delete;
    ImagePool& operator=(const ImagePool&) = delete;
    
    Image& acquire(int width, int height)
    {
        uint64_t key = makeKey(width, height);
        
        auto iterator = _images.find(key);
        if (iterator != _images.end())
        {
            clearImage(iterator->second);
            return iterator->second;
        }
        
        Image image = GenImageColor(width, height, BLANK);
        auto result = _images.emplace(key, image);
        return result.first->second;
    }
    
    void clear()
    {
        for (auto& pair : _images)
        {
            if (pair.second.data != nullptr)
                UnloadImage(pair.second);
        }
        _images.clear();
    }

private:
    static uint64_t makeKey(int width, int height)
    {
        return (static_cast<uint64_t>(width) << 32) | static_cast<uint64_t>(height);
    }
    
    static void clearImage(Image& image)
    {
        if (image.data == nullptr)
            return;
        
        int byteCount = GetPixelDataSize(image.width, image.height, image.format);
        std::memset(image.data, 0, byteCount);
    }
    
    std::unordered_map<uint64_t, Image> _images;
};

#endif

#ifndef CACHE_SYSTEM_HPP
#define CACHE_SYSTEM_HPP

#include "interfaces/ILifecycle.hpp"
#include "interfaces/IRandomManager.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

template<typename T>
class CacheSystem : public ILifecycle
{
public:
    static CacheSystem& instance()
    {
        static CacheSystem instance;
        return instance;
    }

    bool init() override { return true; }
    void deinit() override { clear(); }
    void update(float deltaTime) override { (void)deltaTime; }

    bool hasEntries(const std::string& key) const
    {
        return _cache.find(key) != _cache.end();
    }
    
    void store(const std::string& key, std::vector<std::unique_ptr<T>> entries)
    {
        if (!entries.empty())
            _cache[key] = std::move(entries);
    }
    
    T* getRandom(const std::string& key, IRandomManager& randomManager)
    {
        auto it = _cache.find(key);
        if (it == _cache.end() || it->second.empty())
            return nullptr;
        
        int index = randomManager.getRandomValue(0, static_cast<int>(it->second.size()) - 1);
        return it->second[index].get();
    }
    
    const std::vector<std::unique_ptr<T>>* getAll(const std::string& key) const
    {
        auto it = _cache.find(key);
        return it != _cache.end() ? &it->second : nullptr;
    }
    
    void clear()
    {
        _cache.clear();
    }

private:
    CacheSystem() = default;
    CacheSystem(const CacheSystem&) = delete;
    CacheSystem& operator=(const CacheSystem&) = delete;

    std::unordered_map<std::string, std::vector<std::unique_ptr<T>>> _cache;
};

#endif

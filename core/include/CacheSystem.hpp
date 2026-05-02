#ifndef CACHE_SYSTEM_HPP
#define CACHE_SYSTEM_HPP

#include "interfaces/ILifecycle.hpp"
#include "interfaces/IRandomManager.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

template<typename T>
class CacheSystem : public ILifecycle
{
public:
    static constexpr size_t kMaxEntries = 10;
    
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
        if (entries.empty())
            return;
        
        while (_cache.size() >= kMaxEntries && _cache.find(key) == _cache.end())
            evictOldest();
        
        _cache[key] = std::move(entries);
        _accessOrder[key] = ++_accessCounter;
    }
    
    T* getRandom(const std::string& key, IRandomManager& randomManager)
    {
        auto it = _cache.find(key);
        if (it == _cache.end() || it->second.empty())
            return nullptr;
        
        _accessOrder[key] = ++_accessCounter;
        
        int index = randomManager.getRandomValue(0, static_cast<int>(it->second.size()) - 1);
        return it->second[index].get();
    }
    
    const std::vector<std::unique_ptr<T>>* getAll(const std::string& key) const
    {
        auto it = _cache.find(key);
        if (it == _cache.end())
            return nullptr;
        
        _accessOrder[key] = ++_accessCounter;
        return &it->second;
    }
    
    void clear()
    {
        _cache.clear();
        _accessOrder.clear();
        _accessCounter = 0;
    }

private:
    CacheSystem() = default;
    CacheSystem(const CacheSystem&) = delete;
    CacheSystem& operator=(const CacheSystem&) = delete;
    
    void evictOldest()
    {
        if (_accessOrder.empty())
            return;
        
        auto oldest = std::min_element(
            _accessOrder.begin(),
            _accessOrder.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; }
        );
        
        _cache.erase(oldest->first);
        _accessOrder.erase(oldest);
    }

    std::unordered_map<std::string, std::vector<std::unique_ptr<T>>> _cache;
    mutable std::unordered_map<std::string, uint64_t> _accessOrder;
    mutable uint64_t _accessCounter = 0;
};

#endif

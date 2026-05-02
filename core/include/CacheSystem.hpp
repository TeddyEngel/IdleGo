#ifndef CACHE_SYSTEM_HPP
#define CACHE_SYSTEM_HPP

#include "interfaces/ILifecycle.hpp"
#include "interfaces/IRandomManager.hpp"

#include <algorithm>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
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
        {
            if (!evictOldest())
                break;
        }
        
        _cache[key] = std::move(entries);
        _accessOrder[key] = ++_accessCounter;
    }
    
    T* getRandom(const std::string& key, IRandomManager& randomManager)
    {
        auto iterator = _cache.find(key);
        if (iterator == _cache.end() || iterator->second.empty())
            return nullptr;
        
        _accessOrder[key] = ++_accessCounter;
        
        int index = randomManager.getRandomValue(0, static_cast<int>(iterator->second.size()) - 1);
        return iterator->second[index].get();
    }
    
    std::vector<std::unique_ptr<T>>* getAll(const std::string& key)
    {
        auto iterator = _cache.find(key);
        if (iterator == _cache.end())
            return nullptr;
        
        _accessOrder[key] = ++_accessCounter;
        return &iterator->second;
    }
    
    const std::vector<std::unique_ptr<T>>* getAll(const std::string& key) const
    {
        auto iterator = _cache.find(key);
        return iterator != _cache.end() ? &iterator->second : nullptr;
    }
    
    void pin(const std::string& key)
    {
        if (_cache.find(key) != _cache.end())
            _pinnedKeys.insert(key);
    }
    
    void unpin(const std::string& key)
    {
        _pinnedKeys.erase(key);
    }
    
    bool isPinned(const std::string& key) const
    {
        return _pinnedKeys.find(key) != _pinnedKeys.end();
    }
    
    void clear()
    {
        _cache.clear();
        _accessOrder.clear();
        _pinnedKeys.clear();
        _accessCounter = 0;
    }

private:
    CacheSystem() = default;
    CacheSystem(const CacheSystem&) = delete;
    CacheSystem& operator=(const CacheSystem&) = delete;
    
    bool evictOldest()
    {
        if (_accessOrder.empty())
            return false;
        
        auto oldest = std::min_element(
            _accessOrder.begin(),
            _accessOrder.end(),
            [this](const auto& a, const auto& b) {
                bool aPinned = _pinnedKeys.find(a.first) != _pinnedKeys.end();
                bool bPinned = _pinnedKeys.find(b.first) != _pinnedKeys.end();
                if (aPinned != bPinned)
                    return bPinned;
                return a.second < b.second;
            }
        );
        
        if (_pinnedKeys.find(oldest->first) != _pinnedKeys.end())
            return false;
        
        _cache.erase(oldest->first);
        _accessOrder.erase(oldest);
        return true;
    }

    std::unordered_map<std::string, std::vector<std::unique_ptr<T>>> _cache;
    std::unordered_map<std::string, uint64_t> _accessOrder;
    std::unordered_set<std::string> _pinnedKeys;
    uint64_t _accessCounter = 0;
};

#endif

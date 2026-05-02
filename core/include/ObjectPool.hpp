#ifndef OBJECT_POOL_HPP
#define OBJECT_POOL_HPP

#include <functional>
#include <vector>

template<typename T>
class ObjectPool
{
public:
    using CreateFunction = std::function<T()>;
    using ResetFunction = std::function<void(T&)>;
    using DestroyFunction = std::function<void(T&)>;
    
    ObjectPool(
        CreateFunction createFunction,
        ResetFunction resetFunction,
        DestroyFunction destroyFunction)
        : _createFunction(std::move(createFunction))
        , _resetFunction(std::move(resetFunction))
        , _destroyFunction(std::move(destroyFunction))
    {
    }
    
    ~ObjectPool()
    {
        clear();
    }
    
    ObjectPool(const ObjectPool&) = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;
    
    ObjectPool(ObjectPool&& other) noexcept
        : _available(std::move(other._available))
        , _createFunction(std::move(other._createFunction))
        , _resetFunction(std::move(other._resetFunction))
        , _destroyFunction(std::move(other._destroyFunction))
    {
    }
    
    ObjectPool& operator=(ObjectPool&& other) noexcept
    {
        if (this != &other)
        {
            clear();
            _available = std::move(other._available);
            _createFunction = std::move(other._createFunction);
            _resetFunction = std::move(other._resetFunction);
            _destroyFunction = std::move(other._destroyFunction);
        }
        return *this;
    }
    
    T acquire()
    {
        if (_available.empty())
            return _createFunction();
        
        T object = std::move(_available.back());
        _available.pop_back();
        _resetFunction(object);
        return object;
    }
    
    void release(T object)
    {
        _available.push_back(std::move(object));
    }
    
    void preallocate(size_t count)
    {
        _available.reserve(_available.size() + count);
        for (size_t i = 0; i < count; ++i)
            _available.push_back(_createFunction());
    }
    
    size_t availableCount() const
    {
        return _available.size();
    }
    
    void clear()
    {
        for (T& object : _available)
            _destroyFunction(object);
        _available.clear();
    }

private:
    std::vector<T> _available;
    CreateFunction _createFunction;
    ResetFunction _resetFunction;
    DestroyFunction _destroyFunction;
};

#endif

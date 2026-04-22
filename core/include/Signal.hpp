#ifndef SIGNAL_HPP
#define SIGNAL_HPP

#include <cstddef>
#include <functional>
#include <limits>
#include <unordered_map>
#include <vector>

template<typename... Args>
class Signal
{
public:
    using Callback = std::function<void(Args...)>;
    using Handle = std::size_t;

    static constexpr Handle kInvalidHandle = std::numeric_limits<Handle>::max();

    Handle subscribe(Callback callback)
    {
        if (_nextHandle == kInvalidHandle)
            _nextHandle = 0;
        Handle handle = _nextHandle++;
        _callbacks[handle] = std::move(callback);
        return handle;
    }

    void unsubscribe(Handle handle)
    {
        _callbacks.erase(handle);
    }

    void emit(Args... args) const
    {
        std::vector<Handle> handles;
        handles.reserve(_callbacks.size());
        for (const auto& [handle, _] : _callbacks)
            handles.push_back(handle);

        for (Handle h : handles)
        {
            auto it = _callbacks.find(h);
            if (it != _callbacks.end())
                it->second(args...);
        }
    }

    std::size_t subscriberCount() const { return _callbacks.size(); }

private:
    std::unordered_map<Handle, Callback> _callbacks;
    Handle _nextHandle = 0;
};

#endif

#ifndef EVENT_BUS_HPP
#define EVENT_BUS_HPP

#include "Log.hpp"
#include "Signal.hpp"

#include <cassert>
#include <memory>
#include <typeindex>
#include <unordered_map>

class EventBus
{
public:
    static constexpr int kMaxEventDepth = 10;

    template<typename T>
    Signal<const T&>& sink()
    {
        return getOrCreateHolder<T>().signal;
    }

    template<typename T>
    void emit(const T& event)
    {
        if (_eventDepth >= kMaxEventDepth)
        {
            LOG_ERROR("EventBus: Max event depth ({}) exceeded while emitting {}. Possible event loop detected.",
                      kMaxEventDepth, typeid(T).name());
            assert(false && "EventBus max depth exceeded - possible infinite event loop");
            return;
        }

        ++_eventDepth;

        std::type_index typeIndex(typeid(T));
        auto it = _signals.find(typeIndex);
        if (it != _signals.end())
            static_cast<SignalHolder<T>*>(it->second.get())->signal.emit(event);

        --_eventDepth;
    }

    template<typename T, typename... Args>
    void emitWith(Args&&... args)
    {
        emit(T{std::forward<Args>(args)...});
    }

    int getEventDepth() const { return _eventDepth; }

private:
    struct SignalBase
    {
        virtual ~SignalBase() = default;
    };

    template<typename T>
    struct SignalHolder : SignalBase
    {
        Signal<const T&> signal;
    };

    template<typename T>
    SignalHolder<T>& getOrCreateHolder()
    {
        std::type_index typeIndex(typeid(T));
        auto it = _signals.find(typeIndex);
        if (it == _signals.end())
        {
            auto holder = std::make_unique<SignalHolder<T>>();
            auto* ptr = holder.get();
            _signals[typeIndex] = std::move(holder);
            return *ptr;
        }
        return *static_cast<SignalHolder<T>*>(it->second.get());
    }

    std::unordered_map<std::type_index, std::unique_ptr<SignalBase>> _signals;
    int _eventDepth = 0;
};

#endif

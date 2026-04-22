#ifndef STATE_MACHINE_HPP
#define STATE_MACHINE_HPP

#include <functional>
#include <unordered_map>

template<typename TState>
class StateMachine
{
public:
    using StateCallback = std::function<void()>;
    using UpdateCallback = std::function<void(float)>;

    explicit StateMachine(TState initialState)
        : _currentState(initialState)
        , _previousState(initialState)
    {
    }

    void setState(TState newState)
    {
        if (newState == _currentState)
            return;

        auto exitIt = _exitCallbacks.find(_currentState);
        if (exitIt != _exitCallbacks.end())
            exitIt->second();

        _previousState = _currentState;
        _currentState = newState;

        auto enterIt = _enterCallbacks.find(_currentState);
        if (enterIt != _enterCallbacks.end())
            enterIt->second();
    }

    void update(float deltaTime)
    {
        auto it = _updateCallbacks.find(_currentState);
        if (it != _updateCallbacks.end())
            it->second(deltaTime);
    }

    TState getState() const { return _currentState; }
    TState getPreviousState() const { return _previousState; }

    bool isInState(TState state) const { return _currentState == state; }

    void onEnter(TState state, StateCallback callback)
    {
        _enterCallbacks[state] = std::move(callback);
    }

    void onExit(TState state, StateCallback callback)
    {
        _exitCallbacks[state] = std::move(callback);
    }

    void onUpdate(TState state, UpdateCallback callback)
    {
        _updateCallbacks[state] = std::move(callback);
    }

private:
    TState _currentState;
    TState _previousState;

    std::unordered_map<TState, StateCallback> _enterCallbacks;
    std::unordered_map<TState, StateCallback> _exitCallbacks;
    std::unordered_map<TState, UpdateCallback> _updateCallbacks;
};

#endif

#ifndef TWEEN_SYSTEM_HPP
#define TWEEN_SYSTEM_HPP

#include "interfaces/ILifecycle.hpp"
#include "Tween.hpp"

#include <memory>
#include <unordered_map>
#include <vector>

class TweenSystem : public ILifecycle
{
public:
    static TweenSystem& instance();

    bool init() override;
    void deinit() override;
    void update(float deltaTime) override;

    TweenId create(float startValue, float endValue, float duration,
                   EasingType easing = EasingType::Linear);

    TweenId create(float startValue, float endValue, float duration,
                   Tween::UpdateCallback onUpdate,
                   Tween::CompleteCallback onComplete = nullptr,
                   EasingType easing = EasingType::Linear);

    void setOnUpdate(TweenId id, Tween::UpdateCallback callback);
    void setOnComplete(TweenId id, Tween::CompleteCallback callback);

    void cancel(TweenId id);
    void cancelAll();
    bool isActive(TweenId id) const;

    Tween* get(TweenId id);

private:
    TweenSystem() = default;
    TweenSystem(const TweenSystem&) = delete;
    TweenSystem& operator=(const TweenSystem&) = delete;

    std::unordered_map<TweenId, std::unique_ptr<Tween>> _tweens;
    std::vector<TweenId> _toRemove;
    TweenId _nextId = 1;
};

#endif

#ifndef TOAST_MANAGER_HPP
#define TOAST_MANAGER_HPP

#include "interfaces/ILifecycle.hpp"
#include "interfaces/IRenderable.hpp"
#include "Toast.hpp"
#include "Tween.hpp"

#include <queue>
#include <optional>

class IFontManager;
class IWindowProvider;

class ToastManager : public ILifecycle, public IRenderable
{
public:
    ToastManager(IFontManager& fontManager, const IWindowProvider& windowProvider);

    bool init() override;
    void deinit() override;
    void update(float deltaTime) override;
    void render() const override;

    void show(const std::string& message, ToastType type = ToastType::Info, float duration = 3.0f);
    void showInfo(const std::string& message, float duration = 3.0f);
    void showSuccess(const std::string& message, float duration = 3.0f);
    void showWarning(const std::string& message, float duration = 3.0f);
    void showError(const std::string& message, float duration = 3.0f);

    void clearAll();
    bool hasActiveToast() const { return _currentToast.has_value(); }

private:
    void advanceToNextToast();
    void startFadeIn();
    void startVisible();
    void startFadeOut();

    IFontManager& _fontManager;
    const IWindowProvider& _windowProvider;
    std::queue<Toast> _pendingToasts;
    std::optional<Toast> _currentToast;
    TweenId _tweenId = 0;
    float _visibleTimer = 0.0f;
    float _alpha = 0.0f;
    bool _isVisible = false;

    static constexpr float kFadeInDuration = 0.2f;
    static constexpr float kFadeOutDuration = 0.3f;
    static constexpr int kToastHeight = 78;
    static constexpr int kToastMinWidth = 260;
    static constexpr int kToastPadding = 26;
    static constexpr int kLeftMargin = 10;
    static constexpr int kBottomMargin = 95;
};

#endif

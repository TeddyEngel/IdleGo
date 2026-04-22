#include "ToastManager.hpp"

#include "interfaces/IFontManager.hpp"
#include "interfaces/IWindowProvider.hpp"
#include "TweenSystem.hpp"

#include <raylib.h>

ToastManager::ToastManager(IFontManager& fontManager, const IWindowProvider& windowProvider)
    : _fontManager(fontManager)
    , _windowProvider(windowProvider)
{
}

bool ToastManager::init()
{
    return true;
}

void ToastManager::deinit()
{
    clearAll();
}

void ToastManager::update(float deltaTime)
{
    if (!_currentToast.has_value())
    {
        advanceToNextToast();
        return;
    }

    if (_isVisible)
    {
        _visibleTimer += deltaTime;
        if (_visibleTimer >= _currentToast->duration)
            startFadeOut();
    }
}

void ToastManager::render() const
{
    if (!_currentToast.has_value())
        return;

    const Toast& toast = _currentToast.value();
    Font font = _fontManager.getMechaFont()->get();
    int fontSize = 26;

    Vector2 textSize = MeasureTextEx(font, toast.message.c_str(), static_cast<float>(fontSize), 2.0f);
    int toastWidth = std::max(kToastMinWidth, static_cast<int>(textSize.x) + kToastPadding * 2);
    int toastX = kLeftMargin;
    int toastY = _windowProvider.getHeight() - kBottomMargin - kToastHeight;

    unsigned char bgAlpha = static_cast<unsigned char>(230 * _alpha);
    unsigned char borderAlpha = static_cast<unsigned char>(255 * _alpha);
    Color bgColor = {200, 200, 200, bgAlpha};
    Color borderColor = {80, 80, 80, borderAlpha};

    DrawRectangleRounded({static_cast<float>(toastX), static_cast<float>(toastY),
                          static_cast<float>(toastWidth), static_cast<float>(kToastHeight)},
                         0.2f, 8, bgColor);
    DrawRectangleRoundedLinesEx({static_cast<float>(toastX), static_cast<float>(toastY),
                          static_cast<float>(toastWidth), static_cast<float>(kToastHeight)},
                         0.2f, 8, 2.0f, borderColor);

    Color textColor = {128, 0, 0, static_cast<unsigned char>(255 * _alpha)};
    int textX = toastX + kToastPadding;
    int textY = toastY + (kToastHeight - static_cast<int>(textSize.y)) / 2;
    DrawTextEx(font, toast.message.c_str(), {static_cast<float>(textX), static_cast<float>(textY)},
               static_cast<float>(fontSize), 2.0f, textColor);
}

void ToastManager::show(const std::string& message, ToastType type, float duration)
{
    Toast toast{message, type, duration};
    _pendingToasts.push(toast);

    if (!_currentToast.has_value())
        advanceToNextToast();
}

void ToastManager::showInfo(const std::string& message, float duration)
{
    show(message, ToastType::Info, duration);
}

void ToastManager::showSuccess(const std::string& message, float duration)
{
    show(message, ToastType::Success, duration);
}

void ToastManager::showWarning(const std::string& message, float duration)
{
    show(message, ToastType::Warning, duration);
}

void ToastManager::showError(const std::string& message, float duration)
{
    show(message, ToastType::Error, duration);
}

void ToastManager::clearAll()
{
    while (!_pendingToasts.empty())
        _pendingToasts.pop();

    if (_tweenId != 0)
    {
        TweenSystem::instance().cancel(_tweenId);
        _tweenId = 0;
    }

    _currentToast = std::nullopt;
    _visibleTimer = 0.0f;
    _alpha = 0.0f;
    _isVisible = false;
}

void ToastManager::advanceToNextToast()
{
    if (_pendingToasts.empty())
        return;

    _currentToast = _pendingToasts.front();
    _pendingToasts.pop();
    startFadeIn();
}

void ToastManager::startFadeIn()
{
    _isVisible = false;
    _visibleTimer = 0.0f;

    _tweenId = TweenSystem::instance().create(
        0.0f, 1.0f, kFadeInDuration,
        [this](float value) { _alpha = value; },
        [this]() { startVisible(); },
        EasingType::EaseOutQuad
    );
}

void ToastManager::startVisible()
{
    _tweenId = 0;
    _isVisible = true;
    _visibleTimer = 0.0f;
    _alpha = 1.0f;
}

void ToastManager::startFadeOut()
{
    _isVisible = false;

    _tweenId = TweenSystem::instance().create(
        1.0f, 0.0f, kFadeOutDuration,
        [this](float value) { _alpha = value; },
        [this]()
        {
            _tweenId = 0;
            _alpha = 0.0f;
            _currentToast = std::nullopt;
            advanceToNextToast();
        },
        EasingType::EaseInQuad
    );
}

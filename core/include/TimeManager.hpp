#ifndef TIME_MANAGER_HPP
#define TIME_MANAGER_HPP

class TimeManager
{
public:
    static TimeManager& instance();

    void setTimeScale(float scale);
    float getTimeScale() const;

    float getScaledDeltaTime(float deltaTime) const;
    float getUnscaledDeltaTime(float deltaTime) const;

    bool isPaused() const;
    void pause();
    void resume();

private:
    TimeManager() = default;
    TimeManager(const TimeManager&) = delete;
    TimeManager& operator=(const TimeManager&) = delete;

    float _timeScale = 1.0f;
    float _previousTimeScale = 1.0f;
};

#endif

#ifndef TIMER_HPP
#define TIMER_HPP

class Timer
{
public:
    Timer() = default;
    Timer(float totalSeconds);

    void init(float totalSeconds);
    void reset();
    void update(float deltaTime);

    float getSecondsRemaining() const;
    float getProgress() const;
    float getElapsed() const;
    void setElapsed(float elapsed);
    bool isComplete() const;

private:
    float _secondsRemaining = 0.0f;
    float _totalSeconds = 0.0f;
};

#endif

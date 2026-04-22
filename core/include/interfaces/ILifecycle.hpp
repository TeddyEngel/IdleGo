#ifndef I_LIFECYCLE_HPP
#define I_LIFECYCLE_HPP

class ILifecycle
{
public:
    virtual ~ILifecycle() = default;

    virtual bool init() = 0;
    virtual void deinit() = 0;
    virtual void update(float deltaTime) = 0;
};

#endif

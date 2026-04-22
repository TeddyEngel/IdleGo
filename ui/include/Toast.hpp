#ifndef TOAST_HPP
#define TOAST_HPP

#include "ToastType.hpp"

#include <string>

struct Toast
{
    std::string message;
    ToastType type = ToastType::Info;
    float duration = 3.0f;
};

#endif

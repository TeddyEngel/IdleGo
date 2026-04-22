#ifndef SCISSOR_STACK_HPP
#define SCISSOR_STACK_HPP

#include "raylib.h"

#include <vector>

class ScissorStack
{
public:
    static void push(Rectangle rect);
    static void pop();
    static bool isEmpty();

private:
    static Rectangle intersect(const Rectangle& a, const Rectangle& b);

    static std::vector<Rectangle> _stack;
};

#endif

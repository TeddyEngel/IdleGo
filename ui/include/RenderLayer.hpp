#ifndef RENDER_LAYER_HPP
#define RENDER_LAYER_HPP

enum class RenderLayer : int
{
    Background = 0,
    SceneUI = 100,
    HUD = 200,
    Popups = 300,
    Effects = 400,
    Overlay = 500
};

#endif

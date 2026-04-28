#ifndef I_SHADER_MANAGER_HPP
#define I_SHADER_MANAGER_HPP

#include "raylib.h"
#include <string>

class IShaderManager
{
public:
    virtual ~IShaderManager() = default;

    virtual bool init() = 0;
    virtual void deinit() = 0;

    virtual bool loadShader(const std::string& name, const char* vertexPath, const char* fragmentPath) = 0;
    virtual Shader getShader(const std::string& name) const = 0;
    virtual bool hasShader(const std::string& name) const = 0;
};

#endif

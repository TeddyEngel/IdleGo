#include "ShaderManager.hpp"

bool ShaderManager::init()
{
    return true;
}

void ShaderManager::deinit()
{
    for (auto& pair : _shaders)
    {
        if (pair.second.id > 0)
            UnloadShader(pair.second);
    }
    _shaders.clear();
}

bool ShaderManager::loadShader(const std::string& name, const char* vertexPath, const char* fragmentPath)
{
    Shader shader = LoadShader(vertexPath, fragmentPath);
    if (shader.id == 0)
        return false;

    _shaders[name] = shader;
    return true;
}

Shader ShaderManager::getShader(const std::string& name) const
{
    auto it = _shaders.find(name);
    if (it != _shaders.end())
        return it->second;
    return {0};
}

bool ShaderManager::hasShader(const std::string& name) const
{
    return _shaders.find(name) != _shaders.end();
}

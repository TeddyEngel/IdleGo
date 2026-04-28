#ifndef SHADER_MANAGER_HPP
#define SHADER_MANAGER_HPP

#include "interfaces/IShaderManager.hpp"

#include <string>
#include <unordered_map>

class ShaderManager : public IShaderManager
{
public:
    bool init() override;
    void deinit() override;

    bool loadShader(const std::string& name, const char* vertexPath, const char* fragmentPath) override;
    Shader getShader(const std::string& name) const override;
    bool hasShader(const std::string& name) const override;

private:
    std::unordered_map<std::string, Shader> _shaders;
};

#endif

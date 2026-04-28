#ifndef NULL_SHADER_MANAGER_HPP
#define NULL_SHADER_MANAGER_HPP

#include "interfaces/IShaderManager.hpp"

class NullShaderManager : public IShaderManager
{
public:
    bool init() override { return true; }
    void deinit() override {}

    bool loadShader(const std::string& name, const char* vertexPath, const char* fragmentPath) override
    {
        (void)name;
        (void)vertexPath;
        (void)fragmentPath;
        return true;
    }

    Shader getShader(const std::string& name) const override
    {
        (void)name;
        return Shader{0, nullptr};
    }

    bool hasShader(const std::string& name) const override
    {
        (void)name;
        return false;
    }
};

#endif

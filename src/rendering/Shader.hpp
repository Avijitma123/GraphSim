#pragma once

#include <string>
#include <glm/glm.hpp>

class Shader
{
public:
    Shader(const char* vertexSrc, const char* fragmentSrc);
    ~Shader();

    void bind() const;
    void unbind() const;

    void setVec3(const std::string& name, const glm::vec3& value) const;

private:
    unsigned int programID;
    unsigned int compile(unsigned int type, const char* source);
};

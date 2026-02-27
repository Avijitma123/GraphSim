#include "Shader.hpp"
#include <glad/glad.h>
#include <iostream>

Shader::Shader(const char* vertexSrc, const char* fragmentSrc)
{
    unsigned int vs = compile(GL_VERTEX_SHADER, vertexSrc);
    unsigned int fs = compile(GL_FRAGMENT_SHADER, fragmentSrc);

    programID = glCreateProgram();
    glAttachShader(programID, vs);
    glAttachShader(programID, fs);
    glLinkProgram(programID);

    glDeleteShader(vs);
    glDeleteShader(fs);
}

Shader::~Shader()
{
    glDeleteProgram(programID);
}

unsigned int Shader::compile(unsigned int type, const char* source)
{
    unsigned int id = glCreateShader(type);
    glShaderSource(id, 1, &source, nullptr);
    glCompileShader(id);

    int success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);

    if(!success)
    {
        char info[512];
        glGetShaderInfoLog(id, 512, nullptr, info);
        std::cout << "Shader compile error:\n" << info << std::endl;
    }

    return id;
}

void Shader::bind() const
{
    glUseProgram(programID);
}

void Shader::unbind() const
{
    glUseProgram(0);
}

void Shader::setVec3(const std::string& name, const glm::vec3& value) const
{
    int loc = glGetUniformLocation(programID, name.c_str());
    glUniform3f(loc, value.x, value.y, value.z);
}

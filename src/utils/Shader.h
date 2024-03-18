#ifndef __SHADER_H__
#define __SHADER_H__

class Shader {
public: 
    enum class Type { VERTEX, FRAGMENT };

    Shader(Type type, const char* shaderPath);
    ~Shader();

    bool compile();
    unsigned int get() const { return mID; };

private:
    unsigned int mID;
    const char*  mSourceCode;
    Shader::Type mType;
};

#endif

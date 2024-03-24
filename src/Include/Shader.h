#ifndef __SHADER_H__
#define __SHADER_H__

class Shader {
public:
  enum class Type { VERTEX, FRAGMENT };

  Shader(const Type type, const char *sourceCode);
  ~Shader();

  unsigned int get() const { return mID; };

private:
  unsigned int       mID;
  const Shader::Type mType;

  void init();
  void compile(const char *sourceCode);
};

#endif

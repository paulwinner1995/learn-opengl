#ifndef __SHADER_H__
#define __SHADER_H__

#include <string>

class Shader {
public:
  enum class Type { VERT, FRAG };

  Shader(const Type type, const std::string &sourcePath);
  Shader(const Shader &src) = delete;
  ~Shader();

  unsigned int get() const { return mID; };

private:
  unsigned int       mID;
  const Shader::Type mType;
  std::string        mSourceCode;

  void init();
  void load(const std::string &sourcePath);
  void compile();
};

#endif

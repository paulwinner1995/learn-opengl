#pragma once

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

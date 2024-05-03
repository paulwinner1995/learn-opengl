#pragma once

#include <string>

namespace sge {

  class Shader {
  public:
    enum class Type { VERT, FRAG };

  private:
    unsigned int id;
    const Type   type;
    std::string  sourceCode;

    bool initialized = false;
    bool compiled    = false;

  public:
    Shader(const Type type, const std::string &sourcePath);
    Shader(const Shader &src) = delete;
    ~Shader();

    unsigned int get() const { return id; };
    void         init();
    void         compile();

  private:
    void load(const std::string &sourcePath);
  };
} // namespace sge

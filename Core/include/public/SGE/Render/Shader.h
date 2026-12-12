#pragma once

#include <string>

namespace sge {

  class Shader {
  public:
    enum class Type { VERT, FRAG };

  private:
    unsigned int id = 0;
    Type         type;
    std::string  sourcePath;

  public:
    Shader(Type type, const std::string &sourcePath);
    Shader(const Shader &src)         = delete;
    Shader &operator=(const Shader &) = delete;
    Shader(Shader &&src) noexcept;
    Shader &operator=(Shader &&src) noexcept;
    ~Shader();

    unsigned int getId() const { return id; }
    void         compile();
  };
} // namespace sge

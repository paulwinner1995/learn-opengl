#include "SGE/Texture/UVEntry.h"

#include <iostream>

namespace sge {

  UVEntry::UVEntry(float u, float v) : u {u}, v {v} {
    std::cout << "UVEntry::constructor (" << u << ":" << v << ")" << std::endl;
  }

  UVEntry::UVEntry(const UVEntry &source) : u {source.u}, v {source.v} {
    std::cout << "UVEntry::constructor::copy (" << u << ":" << v << ")"
              << std::endl;
  }

  UVEntry::UVEntry(UVEntry &&source) noexcept : u {source.u}, v {source.v} {
    std::cout << "UVEntry::constructor::move (" << u << ":" << v << ")"
              << std::endl;
  }
} // namespace sge

#pragma once

#include <cstdint>

namespace rv64hook {

class InstructionRelocator {
 public:
  static size_t Relocate(const void* address, int size, void** relocated);
};

}  // namespace rv64hook

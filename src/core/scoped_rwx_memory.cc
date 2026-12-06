#include <sys/mman.h>
#include <unistd.h>

#include "arch/common/trampoline.h"
#include "rv64hook.h"

namespace rv64hook {

[[gnu::visibility("default"), maybe_unused]] ScopedRWXMemory::ScopedRWXMemory(void* address,
                                                                              int original_prot)
    : prot_(original_prot) {
  if (!address) {
    address_ = nullptr;
    return;
  }
  auto page_size = getpagesize();
  address_ = __builtin_align_down(address, page_size);
  size_ = __builtin_align_up(reinterpret_cast<uintptr_t>(address) + kMaxFirstTrampolineSize,
                             page_size) -
          reinterpret_cast<uintptr_t>(address_);
  if (mprotect(address_, size_, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
    address_ = nullptr;
  }
}

[[gnu::visibility("default"), maybe_unused]] ScopedRWXMemory::~ScopedRWXMemory() {
  if (address_) mprotect(address_, size_, prot_);
}

}  // namespace rv64hook

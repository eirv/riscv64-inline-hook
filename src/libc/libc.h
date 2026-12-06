#pragma once

#include <sys/mman.h>

#include <cstdint>

#include "config.h"

namespace rv64hook {

#ifdef RV64HOOK_USE_SYSTEM_LIBC

static inline void libc_memcpy(void* dest, const void* src, size_t count) {
  memcpy(dest, src, count);
}

static inline void libc_mprotect(const void* addr, size_t size, int prot) {
  mprotect(addr, size, prot);
}

#else

extern "C" {
void __rv64hook_libc_memcpy_vext(void* dest, const void* src, size_t count);
}

void __rv64hook_libc_memcpy_gc(void* dest, const void* src, size_t count);

static inline void libc_memcpy(void* dest, const void* src, size_t count) {
#if defined(__riscv) && USE_VECTOR_EXTENSION
  __rv64hook_libc_memcpy_vext(dest, src, count);
#else
  __rv64hook_libc_memcpy_gc(dest, src, count);
#endif
}

void libc_mprotect(const void* addr, size_t size, int prot);

#endif

}  // namespace rv64hook

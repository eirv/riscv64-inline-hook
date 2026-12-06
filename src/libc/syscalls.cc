#include <sys/mman.h>
#include <syscall.h>

#include "libc.h"

namespace rv64hook {

#if defined(__riscv)

void libc_mprotect(const void* addr, size_t size, int prot) {
  register int nr asm("a7") = __NR_mprotect;
  register auto arg0 asm("a0") = addr;
  register auto arg1 asm("a1") = size;
  register auto arg2 asm("a2") = prot;
  asm volatile("ecall" : "=r"(arg0) : "r"(nr), "r"(arg0), "r"(arg1), "r"(arg2));
}

#elif defined(__aarch64__)

void libc_mprotect(const void* addr, size_t size, int prot) {
  register int nr asm("w8") = __NR_mprotect;
  register auto arg0 asm("x0") = addr;
  register auto arg1 asm("x1") = size;
  register auto arg2 asm("x2") = prot;
  asm volatile("svc #0" : "=r"(arg0) : "r"(nr), "r"(arg0), "r"(arg1), "r"(arg2));
}

#else

void libc_mprotect(const void* addr, size_t size, int prot) {
  mprotect(const_cast<void*>(addr), size, prot);
}

#endif

}  // namespace rv64hook

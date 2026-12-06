#ifndef __RV64HOOK_ARCH_COMMON_ASM_H__
#define __RV64HOOK_ARCH_COMMON_ASM_H__

#include "../../config.h"
#include "handle_offset.h"

#ifdef RV64HOOK_BUILD_TRAMPOLINE
#define ASM_LABEL(name) __rv64hook_##name
#else
#define ASM_LABEL(name) name
#endif

#define ASM_DEF(t, name)     \
  .global ASM_LABEL(name);   \
  .type ASM_LABEL(name), @t; \
  ASM_LABEL(name) :

#define ASM_FUNCTION(name) ASM_DEF(function, name)
#define ASM_FUNCTION_HIDDEN(name) \
  .hidden ASM_LABEL(name);        \
  ASM_FUNCTION(name)

#define ASM_OBJECT(name) ASM_DEF(object, name)
#define ASM_OBJECT_HIDDEN(name) \
  .hidden ASM_LABEL(name);      \
  ASM_OBJECT(name)

#define ASM_END(name) .size ASM_LABEL(name), .- ASM_LABEL(name)

#endif

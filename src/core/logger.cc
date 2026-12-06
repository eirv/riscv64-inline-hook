#include "logger.h"

#include <cstdio>

#ifdef __ANDROID__
#include <android/log.h>
#endif

namespace rv64hook {

static char error_buf[128];
static bool has_error = false;

void ClearError() {
  has_error = false;
}

void SetError(const char* tag, const char* fmt, ...) {
  va_list va;
  va_start(va, fmt);
  char tmp[sizeof(error_buf)];
  snprintf(tmp, sizeof(tmp), "[%s] %s", tag, fmt);
  vsnprintf(error_buf, sizeof(error_buf), tmp, va);
  has_error = true;
  va_end(va);
}

[[gnu::visibility("default"), maybe_unused]] const char* GetLastError() {
  if (has_error) {
    has_error = false;
    return error_buf;
  }
  return nullptr;
}

}  // namespace rv64hook

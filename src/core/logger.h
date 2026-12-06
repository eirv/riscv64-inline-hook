#pragma once

#include <cstdio>

#define SET_ERROR(...) ::rv64hook::SetError(kTag, __VA_ARGS__)

namespace rv64hook {

void ClearError();

void SetError(const char* tag, const char* fmt, ...);

}  // namespace rv64hook

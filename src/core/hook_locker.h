#pragma once

#include <pthread.h>

namespace rv64hook {

class HookLocker {
 public:
  HookLocker();

  ~HookLocker();

 private:
  static pthread_mutex_t mutex_;
};

}  // namespace rv64hook

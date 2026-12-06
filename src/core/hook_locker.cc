#include "hook_locker.h"

namespace rv64hook {

pthread_mutex_t HookLocker::mutex_ = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;

HookLocker::HookLocker() {
  pthread_mutex_lock(&mutex_);
}

HookLocker::~HookLocker() {
  pthread_mutex_unlock(&mutex_);
}

}  // namespace rv64hook

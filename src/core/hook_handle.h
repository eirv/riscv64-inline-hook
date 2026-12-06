#pragma once

#include <map>

#include "arch/common/handle_offset.h"
#include "arch/common/trampoline.h"
#include "rv64hook_internal.h"

namespace rv64hook {

class HookHandleExt;

class HookInfo {
 public:
  func_t address;
  HookHandleExt* root_handle;
  void* trampoline;
  decltype(TrampolineAllocator::custom_free) custom_free;
  void* custom_data;
  void* relocated;
  uint16_t handle_count;
  uint8_t function_backup_size;
  uint8_t function_backup[kMaxFirstTrampolineSize];

  static HookInfo* Lookup(func_t func);

  static HookInfo* Create(func_t address,
                          void* trampoline,
                          bool is_user_alloc,
                          void* relocated,
                          uint8_t function_backup_size);

  HookHandleExt* NewHookHandle(func_t hook,
                               RegisterHandler pre_handler,
                               RegisterHandler post_handler,
                               void* data,
                               func_t* user_backup_addr);

  [[nodiscard]] TrampolineData* GetTrampolineData() const;

  void Unhook(bool initialized = true);

 private:
  static std::map<func_t, HookInfo*> hooks_;
};

class HookHandleExt : public HookHandle {
 public:
  HookHandleExt(HookInfo* info,
                func_t address,
                func_t hook,
                RegisterHandler pre_handler,
                RegisterHandler post_handler,
                void* data,
                func_t* user_backup_addr);

  bool SetEnabledExt(bool enabled);

  bool SetEnabledAllExt(bool enabled);

  void UpdateBackup(func_t new_backup);

  bool UnhookExt();

  bool UnhookAllExt();

 private:
  HookInfo* info_;
  HookHandleExt* previous_;
  [[maybe_unused]] HookHandleExt* next_;
  func_t hook_;
  [[maybe_unused]] RegisterHandler pre_handler_;
  [[maybe_unused]] RegisterHandler post_handler_;
  [[maybe_unused]] void* data_;
  func_t* user_backup_addr_;
  bool enabled_;

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
  [[maybe_unused]] static void CheckOffsets() {
    static_assert(offsetof(HookHandleExt, next_) == HookHandle_next);
    static_assert(offsetof(HookHandleExt, pre_handler_) == HookHandle_pre_handler);
    static_assert(offsetof(HookHandleExt, post_handler_) == HookHandle_post_handler);
    static_assert(offsetof(HookHandleExt, data_) == HookHandle_data);
    static_assert(offsetof(HookHandleExt, enabled_) == HookHandle_enabled);
  }
#pragma clang diagnostic pop

  friend class HookInfo;
};

}  // namespace rv64hook

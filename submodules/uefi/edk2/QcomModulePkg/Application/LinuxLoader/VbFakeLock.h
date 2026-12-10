#ifndef __VB_FAKE_LOCK_H__
#define __VB_FAKE_LOCK_H__

#include <Uefi.h>

/**
  Install the mode-1 VerifiedBoot overlay.

  READ_CONFIG  : original result, then clear is_unlocked / is_unlock_critical
  WRITE_CONFIG : return EFI_SUCCESS without calling the original
  other ops    : passthrough
**/
EFI_STATUS
InstallVbFakeLock (VOID);

#endif

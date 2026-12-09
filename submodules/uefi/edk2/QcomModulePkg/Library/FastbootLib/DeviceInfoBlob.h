/** @file
  Minimal DeviceInfo layout used by the hawi Fastboot unlock handler.

  The layout matches AndroidToolsPkg/Include/AtDevInfo.h (the r32 tree and
  the on-disk persist blob). Keep this in sync; only the two unlock flags are
  changed by the handler.
**/
#ifndef __HAWI_DEVICE_INFO_BLOB_H__
#define __HAWI_DEVICE_INFO_BLOB_H__

#include <Uefi.h>

#define HAVI_DEVICE_MAGIC       "ANDROID-BOOT!"
#define HAVI_DEVICE_MAGIC_SIZE  13
#define HAVI_MAX_VERSION_LEN    64
#define HAVI_MAX_VB_PARTITIONS  32
#define HAVI_MAX_USER_KEY_SIZE  2048
#define HAVI_MAX_NAME_SIZE      56
#define HAVI_MAX_VALUE_SIZE     32
#define HAVI_MAX_ENTRY_SIZE     8
#define HAVI_MAX_AUDIO_FW_LENGTH 16
#define HAVI_DICE_KM_FRS_SIZE   32
#define HAVI_DICE_HIDDEN_SIZE   64

typedef struct {
  UINT16  in_use;
  UINT16  name_size;
  UINT16  value_size;
  UINT8   name[HAVI_MAX_NAME_SIZE];
  UINT8   value[HAVI_MAX_VALUE_SIZE];
} HAVI_PERSISTENT_VALUE;

typedef struct {
  CHAR8   magic[HAVI_DEVICE_MAGIC_SIZE];
  BOOLEAN is_unlocked;
  BOOLEAN is_unlock_critical;
  BOOLEAN is_charger_screen_enabled;
  CHAR8   bootloader_version[HAVI_MAX_VERSION_LEN];
  CHAR8   radio_version[HAVI_MAX_VERSION_LEN];
  BOOLEAN verity_mode;
  UINT32  user_public_key_length;
  CHAR8   user_public_key[HAVI_MAX_USER_KEY_SIZE];
  UINT64  rollback_index[HAVI_MAX_VB_PARTITIONS];
  HAVI_PERSISTENT_VALUE persistent_value[HAVI_MAX_ENTRY_SIZE];
  UINTN   GoldenSnapshot;
  CHAR8   AudioFramework[HAVI_MAX_AUDIO_FW_LENGTH];
  UINT8   FdrFlag;
  UINT32  Km_frs_sec_len;
  UINT8   Km_frs_sec[HAVI_DICE_KM_FRS_SIZE];
  UINT32  Dice_frs_len;
  UINT8   Dice_frs[HAVI_DICE_HIDDEN_SIZE];
} HAVI_DEVICE_INFO;

#endif
